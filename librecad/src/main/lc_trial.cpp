/*
 * This file is part of FableCAD, based on LibreCAD.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 */

#include "lc_trial.h"

#include <algorithm>

#include <QDesktopServices>
#include <QMessageBox>
#include <QPushButton>
#include <QSettings>
#include <QUrl>

namespace LC_Trial {

namespace {
const char* const firstUseKey = "Trial/FirstUse";
const char* const lastUseKey = "Trial/LastUse";
}

int daysLeft(const QDate& firstUse, const QDate& today, const int trialDays) {
    if (!firstUse.isValid() || !today.isValid())
        return 0;
    // The first day counts as day 1, so a 30-day trial ends after 30 calendar days.
    const qint64 used = firstUse.daysTo(today) + 1;
    return static_cast<int>(std::clamp<qint64>(trialDays - used + 1, 0, trialDays));
}

int updateAndGetDaysLeft(QSettings& settings, const QDate& today, const int trialDays) {
    QDate firstUse = QDate::fromString(settings.value(firstUseKey).toString(), Qt::ISODate);
    QDate lastUse = QDate::fromString(settings.value(lastUseKey).toString(), Qt::ISODate);
    if (!firstUse.isValid()) {
        firstUse = today;
        settings.setValue(firstUseKey, firstUse.toString(Qt::ISODate));
    }
    const QDate effective = lastUse.isValid() && lastUse > today ? lastUse : today;
    if (!lastUse.isValid() || effective > lastUse)
        settings.setValue(lastUseKey, effective.toString(Qt::ISODate));
    settings.sync();
    return daysLeft(firstUse, effective, trialDays);
}

bool checkOnStartup() {
#ifndef FABLECAD_TRIAL_DAYS
    return true;
#else
    constexpr int trialDays = FABLECAD_TRIAL_DAYS;
    QSettings settings;
    const int left = updateAndGetDaysLeft(settings, QDate::currentDate(), trialDays);
    const QUrl pricing(QStringLiteral("https://www.fablecad.com/pricing"));

    QMessageBox box;
    box.setWindowTitle(QObject::tr("FableCAD trial"));
    box.setIcon(left > 0 ? QMessageBox::Information : QMessageBox::Warning);
    QPushButton* buy = box.addButton(QObject::tr("Buy FableCAD"), QMessageBox::AcceptRole);
    QPushButton* other = nullptr;
    if (left > 0) {
        box.setText(left == 1 ? QObject::tr("This is the last day of your free trial.")
                              : QObject::tr("%1 days left in your free trial.").arg(left));
        box.setInformativeText(QObject::tr("All features are available during the trial. "
            "Buy FableCAD once to keep using it, with 12 months of updates."));
        other = box.addButton(QObject::tr("Continue trial"), QMessageBox::RejectRole);
    } else {
        box.setText(QObject::tr("Your %1-day free trial has ended.").arg(trialDays));
        box.setInformativeText(QObject::tr("Buy FableCAD to keep using it. "
            "Your drawings are unchanged and open in the full version."));
        other = box.addButton(QObject::tr("Quit"), QMessageBox::RejectRole);
    }
    box.setDefaultButton(left > 0 ? other : buy);
    box.exec();
    if (box.clickedButton() == buy)
        QDesktopServices::openUrl(pricing);
    return left > 0;
#endif
}

}
