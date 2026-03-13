#ifndef WINDOWSMEDIACONTROLLER_H
#define WINDOWSMEDIACONTROLLER_H

#include <QString>
#include <QObject>

class WindowsMediaController : public QObject
{
    Q_OBJECT

public:
    explicit WindowsMediaController(QObject *parent = nullptr);
    ~WindowsMediaController();

    bool initialize();
    QString getDefaultSink();
    int getSinkVolume(const QString &sinkName);
    bool setSinkVolume(const QString &sinkName, int volumePercent);
    bool setCardProfile(const QString &cardName, const QString &profileName);
    QString getCardNameForDevice(const QString &macAddress);
    bool isProfileAvailable(const QString &cardName, const QString &profileName);
};

#endif // WINDOWSMEDIACONTROLLER_H
