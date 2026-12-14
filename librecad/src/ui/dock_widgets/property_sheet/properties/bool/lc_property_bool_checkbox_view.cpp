/*
 * ********************************************************************************
 * This file is part of the LibreCAD project, a 2D CAD program
 *
 * Copyright (C) 2026 LibreCAD.org
 * Copyright (C) 2026 sand1024
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
 * ********************************************************************************
 */

#include "lc_property_bool_checkbox_view.h"

#include <QKeyEvent>
#include <QPainter>
#include <QPolygonF>
#include <algorithm>

#include "lc_properties_sheet.h"
#include "lc_property_paint_context.h"
#include "lc_property_view_part.h"
#include "lc_property_view_utils.h"

const QByteArray LC_PropertyBoolCheckBoxView::VIEW_NAME = LC_PropertyViewUtils::getViewNameCheckBox();

LC_PropertyBoolCheckBoxView::LC_PropertyBoolCheckBoxView(LC_PropertyBool* property)
    : LC_PropertyViewTyped(property) {
}

bool LC_PropertyBoolCheckBoxView::doBuildPartValue(LC_PropertyPaintContext& ctx, LC_PropertyViewPart& part) {
    part.trackState();
    part.rect.adjust(ctx.sheet->getValueLeftMargin(), 0, 0, 0);
    part.rect.setWidth(ctx.style()->pixelMetric(QStyle::PM_IndicatorWidth));

    part.funPaint = [this](const LC_PropertyPaintContext& rctx, const LC_PropertyViewPart& item) {
        // Paint the box here: the platform check box drawn without a QCheckBox
        // widget is invisible on macOS with the FableCAD dark palette.
        const QPalette& palette = rctx.getPalette();
        const bool enabled = getState(rctx.isActive, item).testFlag(QStyle::State_Enabled);
        const int side = std::min({item.rect.width(), item.rect.height() - 4, 14});
        const QRectF box(item.rect.left() + 0.5, item.rect.center().y() - side / 2.0 + 0.5, side - 1, side - 1);

        const bool mixed = isMultiValue();
        const bool checked = !mixed && propertyValue();
        QColor accent = palette.color(QPalette::Highlight);
        QColor border = palette.color(QPalette::Text);
        if (!enabled) {
            accent.setAlphaF(0.45);
            border.setAlphaF(0.45);
        }

        QPainter* painter = rctx.painter;
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        painter->setPen(QPen(checked ? accent : border, 1.2));
        painter->setBrush(checked ? accent : palette.color(QPalette::Base));
        painter->drawRoundedRect(box, 3, 3);
        QPen mark(checked ? palette.color(QPalette::HighlightedText) : border, 1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        painter->setPen(mark);
        painter->setBrush(Qt::NoBrush);
        if (checked) {
            painter->drawPolyline(QPolygonF{
                {box.left() + box.width() * 0.22, box.top() + box.height() * 0.52},
                {box.left() + box.width() * 0.42, box.top() + box.height() * 0.72},
                {box.left() + box.width() * 0.78, box.top() + box.height() * 0.30}});
        }
        else if (mixed) {
            painter->drawLine(QPointF(box.left() + box.width() * 0.25, box.center().y()),
                              QPointF(box.right() - box.width() * 0.25, box.center().y()));
        }
        painter->restore();
    };

    part.funHandleEvent = [this](LC_PropertyEventContext& eventCtx, const LC_PropertyViewPart&, LC_PropertyEditContext* editCtx) {
        bool toggleValue = false;
        switch (eventCtx.eventType()) {
            case QEvent::MouseButtonRelease: {
                toggleValue = true;
                break;
            }
            case QEvent::KeyPress: {
                const int key = eventCtx.typedEvent<QKeyEvent>()->key();
                toggleValue = (key == Qt::Key_Space) || (key == Qt::Key_Return);
                break;
            }
            default:
                return false;
        }

        if (toggleValue) {
            editCtx->setup(getProperty(), [this]() -> QWidget* {
                const auto thiz = this;
                auto& p = thiz->typedProperty();
                p.setValue(!p.value(), changeReasonDueToEdit());
                return nullptr;
            });
        }

        return true;
    };
    return true;
}
