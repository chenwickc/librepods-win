#pragma once

#include <QObject>

class PlayerStatusWatcher : public QObject {
    Q_OBJECT
public:
    explicit PlayerStatusWatcher(const QString &playerService, QObject *parent = nullptr);
    static QString getCurrentPlaybackStatus(const QString &playerService);

signals:
    void playbackStatusChanged(const QString &status);

private slots:
private:
    void updateStatus();
    QString m_playerService;
};