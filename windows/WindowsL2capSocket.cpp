#include "WindowsL2capSocket.h"
#include <QDebug>
#include <QCoreApplication>

WindowsL2capSocket::WindowsL2capSocket(QObject *parent)
    : QIODevice(parent), m_socket(INVALID_SOCKET), m_connected(false), m_receiveThread(nullptr)
{
    // Initialize Winsock
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        qWarning() << "WSAStartup failed with error:" << result;
    }
}

WindowsL2capSocket::~WindowsL2capSocket()
{
    disconnectDevice();
    WSACleanup();
}

bool WindowsL2capSocket::isSequential() const
{
    return true;
}

bool WindowsL2capSocket::isOpen() const
{
    return m_connected && QIODevice::isOpen();
}

qint64 WindowsL2capSocket::bytesAvailable() const
{
    QMutexLocker locker(&m_readMutex);
    return m_readBuffer.size() + QIODevice::bytesAvailable();
}

void WindowsL2capSocket::close()
{
    disconnectDevice();
    QIODevice::close();
}

qint64 WindowsL2capSocket::readData(char *data, qint64 maxlen)
{
    QMutexLocker locker(&m_readMutex);
    qint64 readSize = qMin(static_cast<qint64>(m_readBuffer.size()), maxlen);
    if (readSize > 0) {
        memcpy(data, m_readBuffer.constData(), readSize);
        m_readBuffer.remove(0, readSize);
    }
    return readSize;
}

qint64 WindowsL2capSocket::writeData(const char *data, qint64 len)
{
    if (!m_connected || m_socket == INVALID_SOCKET) {
        return -1;
    }

    int result = ::send(m_socket, data, static_cast<int>(len), 0);
    if (result == SOCKET_ERROR) {
        qWarning() << "send failed with error:" << WSAGetLastError();
        return -1;
    }
    return result;
}

void WindowsL2capSocket::connectToDevice(const QString &macAddress, ushort psm)
{
    if (m_connected) {
        return;
    }

    m_macAddress = macAddress;

    m_socket = ::socket(AF_BTH, SOCK_STREAM, BTHPROTO_L2CAP);
    if (m_socket == INVALID_SOCKET) {
        QString err = QString("socket failed with error: %1").arg(WSAGetLastError());
        qWarning() << err;
        emit errorOccurred(err);
        return;
    }


    SOCKADDR_BTH sab;
    memset(&sab, 0, sizeof(sab));
    sab.addressFamily = AF_BTH;
    
    // Convert MAC address string to numeric
    QString cleanMac = macAddress;
    cleanMac.remove(':').remove('-');
    sab.btAddr = cleanMac.toULongLong(nullptr, 16);
    
    // Instead of hardcoding PSM to 0x1001, we use the specific AirPods Magic Cloud service UUID
    // 74ec2172-0bad-4d01-8f77-997b2be0722a
    GUID uuid = { 0x74ec2172, 0x0bad, 0x4d01, { 0x8f, 0x77, 0x99, 0x7b, 0x2b, 0xe0, 0x72, 0x2a } };
    sab.serviceClassId = uuid;
    sab.port = 0; // Let Windows look up the PSM via SDP using the serviceClassId

    qDebug() << "Connecting to L2CAP on" << macAddress << "PSM:" << psm;

    int result = ::connect(m_socket, reinterpret_cast<SOCKADDR *>(&sab), sizeof(sab));
    if (result == SOCKET_ERROR) {
        QString err = QString("connect failed with error: %1").arg(WSAGetLastError());
        qWarning() << err;
        ::closesocket(m_socket);
        m_socket = INVALID_SOCKET;
        emit errorOccurred(err);
        return;
    }

    m_connected = true;
    open(QIODevice::ReadWrite | QIODevice::Unbuffered);
    emit connected();

    // Start receive thread
    m_receiveThread = QThread::create([this]() { receiveLoop(); });
    m_receiveThread->start();
}

void WindowsL2capSocket::disconnectDevice()
{
    if (!m_connected) {
        return;
    }

    m_connected = false;
    
    if (m_socket != INVALID_SOCKET) {
        ::closesocket(m_socket);
        m_socket = INVALID_SOCKET;
    }

    if (m_receiveThread) {
        m_receiveThread->quit();
        m_receiveThread->wait(1000);
        if (m_receiveThread->isRunning()) {
            m_receiveThread->terminate();
            m_receiveThread->wait();
        }
        delete m_receiveThread;
        m_receiveThread = nullptr;
    }

    emit disconnected();
}

bool WindowsL2capSocket::isConnected() const
{
    return m_connected;
}

QBluetoothAddress WindowsL2capSocket::peerAddress() const
{
    return QBluetoothAddress(m_macAddress);
}

void WindowsL2capSocket::receiveLoop()
{
    char recvbuf[4096];
    while (m_connected && m_socket != INVALID_SOCKET) {
        int bytesReceived = ::recv(m_socket, recvbuf, sizeof(recvbuf), 0);
        
        if (bytesReceived > 0) {
            {
                QMutexLocker locker(&m_readMutex);
                m_readBuffer.append(recvbuf, bytesReceived);
            }
            QMetaObject::invokeMethod(this, [this]() {
                emit readyRead();
            }, Qt::QueuedConnection);
        } else if (bytesReceived == 0) {
            // Connection closed gracefully
            qDebug() << "Connection closed by peer";
            break;
        } else {
            int err = WSAGetLastError();
            // WSAEWOULDBLOCK can be ignored if we were non-blocking, but we are blocking socket
            if (err != WSAEINTR && m_connected) {
                qWarning() << "recv failed with error:" << err;
                QMetaObject::invokeMethod(this, [this, err]() {
                    emit errorOccurred(QString("recv failed: %1").arg(err));
                    disconnectDevice();
                }, Qt::QueuedConnection);
            }
            break;
        }
    }
    
    if (m_connected) {
        QMetaObject::invokeMethod(this, [this]() {
            disconnectDevice();
        }, Qt::QueuedConnection);
    }
}
