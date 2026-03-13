#include "windowsmediacontroller.h"
#include "../logger.h"

WindowsMediaController::WindowsMediaController(QObject *parent) : QObject(parent) {}
WindowsMediaController::~WindowsMediaController() {}

bool WindowsMediaController::initialize() { return true; }
QString WindowsMediaController::getDefaultSink() { return "windows-default-sink"; }
int WindowsMediaController::getSinkVolume(const QString &sinkName) { Q_UNUSED(sinkName); return 50; }
bool WindowsMediaController::setSinkVolume(const QString &sinkName, int volumePercent) { Q_UNUSED(sinkName); Q_UNUSED(volumePercent); return true; }
bool WindowsMediaController::setCardProfile(const QString &cardName, const QString &profileName) { Q_UNUSED(cardName); Q_UNUSED(profileName); return true; }
QString WindowsMediaController::getCardNameForDevice(const QString &macAddress) { Q_UNUSED(macAddress); return "windows-airpods-device"; }
bool WindowsMediaController::isProfileAvailable(const QString &cardName, const QString &profileName) { Q_UNUSED(cardName); Q_UNUSED(profileName); return true; }
