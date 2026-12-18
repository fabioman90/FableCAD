/****************************************************************************
**
** This file is part of the FableCAD project, a 2D CAD program based on
** LibreCAD.
**
** This program is free software; you can redistribute it and/or modify
** it under the terms of the GNU General Public License as published by
** the Free Software Foundation; either version 2 of the License, or
** (at your option) any later version.
**
**********************************************************************/
#ifndef LC_STARTDIALOG_H
#define LC_STARTDIALOG_H

#include <QDialog>

class QCheckBox;
class QListWidget;

/**
 * Shown when FableCAD starts without a drawing: new drawing from a sheet
 * template, open a file, recent files, the example drawing and the guides.
 * The choice is read with choice() and file() after exec().
 */
class LC_StartDialog : public QDialog {
    Q_OBJECT
public:
    enum class Choice { None, Template, Open, File };

    LC_StartDialog(QWidget* parent, const QStringList& recentFiles, const QString& exampleFile);

    Choice choice() const { return m_choice; }
    /** The template name for Template, the path for File. */
    QString file() const { return m_file; }

    /** Whether to show it when FableCAD starts (Startup/ShowStartPage). */
    static bool showAtStartup();

    /** Close the page and open \a file, e.g. one macOS asked to open. */
    void openInstead(const QString& file) { choose(Choice::File, file); }

private:
    void choose(Choice choice, const QString& file);

    QListWidget* m_recent{nullptr};
    QCheckBox* m_showAtStartup{nullptr};
    Choice m_choice{Choice::None};
    QString m_file;
};

#endif
