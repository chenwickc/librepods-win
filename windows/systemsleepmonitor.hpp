#ifndef SYSTEMSLEEPMONITOR_HPP
#define SYSTEMSLEEPMONITOR_HPP

#include <QObject>
#include <QDebug>

class SystemSleepMonitor : public QObject {
    Q_OBJECT

public:
    explicit SystemSleepMonitor(QObject *parent = nullptr) : QObject(parent) {
        // Windows sleep monitoring stub
    }

    ~SystemSleepMonitor() override = default;

signals:
    void systemGoingToSleep();
    void systemWakingUp();
};

#endif // SYSTEMSLEEPMONITOR_HPP