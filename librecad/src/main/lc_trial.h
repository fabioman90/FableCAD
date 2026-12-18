/*
 * This file is part of FableCAD, based on LibreCAD.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 */

#ifndef LC_TRIAL_H
#define LC_TRIAL_H

#include <QDate>

class QSettings;

namespace LC_Trial {

/** Days of use left on a trial that started on firstUse, counted on today. 0 means expired. */
int daysLeft(const QDate& firstUse, const QDate& today, int trialDays);

/**
 * Records the first day of use and returns the days left of a trial build.
 * A clock set back before the last recorded day counts from the last recorded day.
 */
int updateAndGetDaysLeft(QSettings& settings, const QDate& today, int trialDays);

/**
 * In a trial build, tells the user how many days are left and offers to buy.
 * Returns false when the trial has ended and the application must quit.
 * In a full build it does nothing and returns true.
 */
bool checkOnStartup();

}

#endif
