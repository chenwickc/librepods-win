#include "BluetoothMonitor.h"
#include "logger.h"

#include <QDebug>
#include <QBluetoothDeviceInfo>

BluetoothMonitor::BluetoothMonitor(QObject *parent)
    : QObject(parent), m_localDevice(new QBluetoothLocalDevice(this))
{
    if (m_localDevice->isValid()) {
        connect(m_localDevice, &QBluetoothLocalDevice::deviceConnected, this, &BluetoothMonitor::onDeviceConnected);
        connect(m_localDevice, &QBluetoothLocalDevice::deviceDisconnected, this, &BluetoothMonitor::onDeviceDisconnected);
    } else {
        LOG_WARN("No valid local Bluetooth device found");
    }
}

BluetoothMonitor::~BluetoothMonitor()
{
}

bool BluetoothMonitor::isAirPodsDevice(const QBluetoothDeviceInfo &device)
{
    // Check if it's an AirPods device via UUIDs
    return device.serviceUuids().contains(QBluetoothUuid(QStringLiteral("74ec2172-0bad-4d01-8f77-997b2be0722a")));
}

bool BluetoothMonitor::checkAlreadyConnectedDevices()
{
    if (!m_localDevice->isValid()) return false;

    bool deviceFound = false;
    const QList<QBluetoothAddress> connectedDevices = m_localDevice->connectedDevices();
    for (const QBluetoothAddress &address : connectedDevices) {
        QBluetoothDeviceInfo device(address, "", 0);
        // Emit for all devices; main.cpp will filter by AirPods UUID/MAC
        emit deviceConnected(address.toString(), device.name());
        LOG_DEBUG("Found already connected device:" << address.toString());
        deviceFound = true;
    }
    
    return deviceFound;
}

void BluetoothMonitor::onDeviceConnected(const QBluetoothAddress &address)
{
    // Emit for all devices; main.cpp will filter by AirPods UUID/MAC
    QBluetoothDeviceInfo device(address, "", 0);
    emit deviceConnected(address.toString(), device.name());
    LOG_DEBUG("Device connected:" << address.toString());
}

void BluetoothMonitor::onDeviceDisconnected(const QBluetoothAddress &address)
{
    // Always emit disconnected to allow cleanup
    emit deviceDisconnected(address.toString(), "");
    LOG_DEBUG("AirPods device disconnected:" << address.toString());
}