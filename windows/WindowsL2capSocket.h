#ifndef WINDOWSL2CAPSOCKET_H
#define WINDOWSL2CAPSOCKET_H

#include <QIODevice>
#include <QString>
#include <QThread>
#include <QMutex>
#include <QWaitCondition>
#include <atomic>

#include <winsock2.h>
#include <ws2bth.h>

#include <QBluetoothAddress>

class WindowsL2capSocket : public QIODevice
{
    Q_OBJECT

public:
    explicit WindowsL2capSocket(QObject *parent = nullptr);
    ~WindowsL2capSocket() override;

    void connectToDevice(const QString &macAddress, ushort psm = 0x1001);
    void disconnectDevice();

    bool isConnected() const;
    QBluetoothAddress peerAddress() const;

    // QIODevice interface
    bool isOpen() const;
    bool isSequential() const override;
    qint64 bytesAvailable() const override;
    void close() override;

protected:
    qint64 readData(char *data, qint64 maxlen) override;
    qint64 writeData(const char *data, qint64 len) override;

signals:
    void connected();
    void disconnected();
    void errorOccurred(const QString &errorString);

private:
    void receiveLoop();

    SOCKET m_socket;
    std::atomic<bool> m_connected;
    QThread *m_receiveThread;
    
    QByteArray m_readBuffer;
    mutable QMutex m_readMutex;
    QString m_macAddress;
};

#endif // WINDOWSL2CAPSOCKET_H
