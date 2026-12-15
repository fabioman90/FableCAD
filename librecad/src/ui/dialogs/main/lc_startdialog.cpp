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
#include "lc_startdialog.h"

#include <QCheckBox>
#include <QDesktopServices>
#include <QDir>
#include <QFileInfo>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QUrl>
#include <QVBoxLayout>

#include "rs_settings.h"

namespace {
QPushButton* bigButton(const QString& text, const QString& icon, QWidget* parent) {
    auto* button = new QPushButton(QIcon(icon), text, parent);
    button->setIconSize(QSize(24, 24));
    button->setMinimumHeight(40);
    button->setStyleSheet(QStringLiteral("text-align: left; padding: 4px 10px;"));
    return button;
}

QLabel* heading(const QString& text, QWidget* parent) {
    auto* label = new QLabel(text, parent);
    QFont font = label->font();
    font.setBold(true);
    font.setPointSizeF(font.pointSizeF() * 1.15);
    label->setFont(font);
    return label;
}
}

LC_StartDialog::LC_StartDialog(QWidget* parent, const QStringList& recentFiles, const QString& exampleFile)
    : QDialog(parent) {
    setWindowTitle(tr("Start"));
    setMinimumSize(720, 440);

    auto* columns = new QHBoxLayout;
    columns->setSpacing(24);

    // New drawing
    auto* left = new QVBoxLayout;
    left->addWidget(heading(tr("New drawing"), this));
    const QList<QPair<QString, QString>> sheets{
        {QStringLiteral("Empty"), tr("Empty drawing (mm)")},
        {QStringLiteral("A4 portrait"), tr("A4 portrait with title block")},
        {QStringLiteral("A4 landscape"), tr("A4 landscape with title block")},
        {QStringLiteral("A3 landscape"), tr("A3 landscape with title block")},
    };
    for (const auto& [name, label] : sheets) {
        auto* button = bigButton(label, QStringLiteral(":/icons/new.lci"), this);
        connect(button, &QPushButton::clicked, this, [this, name] { choose(Choice::Template, name); });
        left->addWidget(button);
    }
    auto* moreTemplates = new QLabel(tr("More sheets: File > New From Template."), this);
    moreTemplates->setEnabled(false);
    left->addWidget(moreTemplates);
    left->addSpacing(12);
    left->addWidget(heading(tr("Open"), this));
    auto* open = bigButton(tr("Open a drawing (DWG, DXF)…"), QStringLiteral(":/icons/open.lci"), this);
    connect(open, &QPushButton::clicked, this, [this] { choose(Choice::Open, {}); });
    left->addWidget(open);
    if (QFileInfo::exists(exampleFile)) {
        auto* example = bigButton(tr("Open the example drawing"), QStringLiteral(":/icons/open.lci"), this);
        connect(example, &QPushButton::clicked, this, [this, exampleFile] { choose(Choice::File, exampleFile); });
        left->addWidget(example);
    }
    left->addStretch();
    columns->addLayout(left, 1);

    // Recent files and help
    auto* right = new QVBoxLayout;
    right->addWidget(heading(tr("Recent drawings"), this));
    m_recent = new QListWidget(this);
    for (const QString& path : recentFiles) {
        if (!QFileInfo::exists(path)) {
            continue;
        }
        auto* item = new QListWidgetItem(QFileInfo(path).fileName(), m_recent);
        item->setToolTip(QDir::toNativeSeparators(path));
        item->setData(Qt::UserRole, path);
    }
    if (m_recent->count() == 0) {
        auto* item = new QListWidgetItem(tr("No recent drawings yet."), m_recent);
        item->setFlags(Qt::NoItemFlags);
    }
    connect(m_recent, &QListWidget::itemActivated, this, [this](const QListWidgetItem* item) {
        const QString path = item->data(Qt::UserRole).toString();
        if (!path.isEmpty()) {
            choose(Choice::File, path);
        }
    });
    right->addWidget(m_recent, 1);
    auto* guides = new QLabel(QStringLiteral("<a href=\"https://www.fablecad.com/guides.html\">%1</a>")
                                  .arg(tr("Online guides: first steps, DWG files, printing")), this);
    guides->setOpenExternalLinks(true);
    right->addWidget(guides);
    columns->addLayout(right, 1);

    auto* bottom = new QHBoxLayout;
    m_showAtStartup = new QCheckBox(tr("Show this window when FableCAD starts"), this);
    m_showAtStartup->setChecked(showAtStartup());
    connect(m_showAtStartup, &QCheckBox::toggled, this,
            [](const bool on) { LC_SET_ONE("Startup", "ShowStartPage", on); });
    bottom->addWidget(m_showAtStartup);
    bottom->addStretch();
    auto* close = new QPushButton(tr("Close"), this);
    connect(close, &QPushButton::clicked, this, &QDialog::reject);
    bottom->addWidget(close);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 18, 20, 14);
    layout->addLayout(columns, 1);
    layout->addLayout(bottom);
}

bool LC_StartDialog::showAtStartup() {
    return LC_GET_ONE_BOOL("Startup", "ShowStartPage", true);
}

void LC_StartDialog::choose(const Choice choice, const QString& file) {
    m_choice = choice;
    m_file = file;
    accept();
}
