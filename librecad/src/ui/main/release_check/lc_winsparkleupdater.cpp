#include "lc_sparkleupdater.h"

#include <QApplication>
#include <QLocale>
#include <QMetaObject>
#include <QWidget>

#include <winsparkle.h>

#include "rs_settings.h"
#include "rs_system.h"

#if !defined(FABLECAD_WINSPARKLE_FEED_URL) || !defined(FABLECAD_WINSPARKLE_PUBLIC_KEY) || \
    !defined(FABLECAD_WINSPARKLE_APP_NAME) || !defined(FABLECAD_WINSPARKLE_VERSION)
#error "WinSparkle needs a feed URL, a public key, an application name and a version"
#endif

#define FABLECAD_WIDEN2(text) L##text
#define FABLECAD_WIDEN(text) FABLECAD_WIDEN2(text)

namespace {
    // WinSparkle calls these from its own thread.
    int __cdecl canShutdown() {
        return 1;
    }

    void __cdecl shutdownRequested() {
        // Close the main window the normal way, so unsaved drawings are offered
        // for saving; the program ends when its last window closes.
        QMetaObject::invokeMethod(qApp, [] {
            for (QWidget* widget : QApplication::topLevelWidgets()) {
                if (widget->inherits("QMainWindow") && widget->isVisible())
                    widget->close();
            }
        }, Qt::QueuedConnection);
    }

    bool start(const bool automatic) {
        win_sparkle_set_appcast_url(FABLECAD_WINSPARKLE_FEED_URL);
        if (win_sparkle_set_eddsa_public_key(FABLECAD_WINSPARKLE_PUBLIC_KEY) == 0)
            return false;
        win_sparkle_set_app_details(L"FableCAD", FABLECAD_WIDEN(FABLECAD_WINSPARKLE_APP_NAME),
                                    FABLECAD_WIDEN(FABLECAD_WINSPARKLE_VERSION));
        const QString language = LC_GET_ONE_STR("Appearance", "Language", RS_SYSTEM->systemUiLanguage());
        win_sparkle_set_lang(QLocale(language).bcp47Name().toUtf8().constData());
        win_sparkle_set_can_shutdown_callback(canShutdown);
        win_sparkle_set_shutdown_request_callback(shutdownRequested);
        // Before init: WinSparkle decides at init whether to check now, so the
        // first check comes at the first start, not the second.
        win_sparkle_set_automatic_check_for_updates(automatic ? 1 : 0);
        win_sparkle_init();
        QObject::connect(qApp, &QCoreApplication::aboutToQuit, [] { win_sparkle_cleanup(); });
        return true;
    }
}

bool LC_SparkleUpdater::check(bool manual, bool automatic) {
    static const bool started = start(automatic);
    if (!started)
        return false;
    if (win_sparkle_get_automatic_check_for_updates() != (automatic ? 1 : 0))
        win_sparkle_set_automatic_check_for_updates(automatic ? 1 : 0);
    if (manual)
        win_sparkle_check_update_with_ui();
    return true;
}
