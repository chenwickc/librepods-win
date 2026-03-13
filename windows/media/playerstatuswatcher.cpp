#include "playerstatuswatcher.h"

PlayerStatusWatcher::PlayerStatusWatcher(const QString &playerService, QObject *parent)
    : QObject(parent), m_playerService(playerService)
{
}

QString PlayerStatusWatcher::getCurrentPlaybackStatus(const QString &playerService)
{
    Q_UNUSED(playerService);
    // Stub implementation for Windows
    return "Playing"; // Or "Paused" depending on global state, but for now just stub it out.
}

void PlayerStatusWatcher::updateStatus()
{
}