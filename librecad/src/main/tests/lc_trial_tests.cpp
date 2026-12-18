/*
 * This file is part of FableCAD, based on LibreCAD.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 */

#include <catch2/catch_test_macros.hpp>

#include <QSettings>
#include <QTemporaryDir>

#include "lc_trial.h"

TEST_CASE("Trial days are counted from the first day of use", "[trial]") {
    const QDate start(2026, 12, 18);
    CHECK(LC_Trial::daysLeft(start, start, 30) == 30);
    CHECK(LC_Trial::daysLeft(start, start.addDays(28), 30) == 2);
    CHECK(LC_Trial::daysLeft(start, start.addDays(29), 30) == 1);
    CHECK(LC_Trial::daysLeft(start, start.addDays(30), 30) == 0);
    CHECK(LC_Trial::daysLeft(start, start.addDays(400), 30) == 0);
    CHECK(LC_Trial::daysLeft(start, start.addDays(-5), 30) == 30);
    CHECK(LC_Trial::daysLeft(QDate(), start, 30) == 0);
}

TEST_CASE("The trial start is stored once and a clock set back does not extend it", "[trial]") {
    QTemporaryDir dir;
    REQUIRE(dir.isValid());
    QSettings settings(dir.filePath("trial.ini"), QSettings::IniFormat);
    const QDate start(2026, 12, 18);

    CHECK(LC_Trial::updateAndGetDaysLeft(settings, start, 30) == 30);
    CHECK(LC_Trial::updateAndGetDaysLeft(settings, start.addDays(10), 30) == 20);
    // Setting the clock back to the first day keeps counting from the latest day seen.
    CHECK(LC_Trial::updateAndGetDaysLeft(settings, start, 30) == 20);
    CHECK(LC_Trial::updateAndGetDaysLeft(settings, start.addDays(31), 30) == 0);
    CHECK(settings.value("Trial/FirstUse").toString() == QStringLiteral("2026-12-18"));
}
