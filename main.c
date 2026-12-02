/*
 * KallistiOS dbglog サンプル
 *
 * dbglog() / dbglog_set_level() / DBG_SOURCE() の動作を確認するデモです。
 * Flycast で結果が見えるよう、標準出力 (printf / dbglog) の出力先を
 * フレームバッファ ("fb" dbgio デバイス) に切り替えて画面に表示します。
 *
 * 操作: A ボタンで次のページへ / START ボタンで終了
 */

#include <kos.h>
#include <kos/dbglog.h>
#include <kos/dbgio.h>
#include <dc/fb_console.h>
#include <dc/maple.h>
#include <dc/maple/controller.h>

/* DBG_SOURCE() の確認用。
   MY_MODULE_DEBUG を定義すると DBG_SOURCE(MY_MODULE_DEBUG) は DBG_DEAD(0) になり
   常に出力されます。未定義なら DBG_MAX(8) となり、レベルが DBG_MAX のときだけ出力。 */
#define MY_MODULE_DEBUG 1
/* #define OTHER_MODULE_DEBUG 1 */

static const char *level_name(int lvl) {
    switch(lvl) {
        case DBG_DISABLED: return "DBG_DISABLED";
        case DBG_DEAD:     return "DBG_DEAD";
        case DBG_CRITICAL: return "DBG_CRITICAL";
        case DBG_ERROR:    return "DBG_ERROR";
        case DBG_WARNING:  return "DBG_WARNING";
        case DBG_NOTICE:   return "DBG_NOTICE";
        case DBG_INFO:     return "DBG_INFO";
        case DBG_DEBUG:    return "DBG_DEBUG";
        case DBG_KDEBUG:   return "DBG_KDEBUG";
        case DBG_MAX:      return "DBG_MAX";
        default:           return "?";
    }
}

/* 画面をクリアしてカーソルを左上に戻す */
static void clear_screen(void) {
    vid_clear(0, 0, 0);
    dbgio_fb_set_target(NULL, 640, 480, 24, 24);
}

/* 全レベルで dbglog を呼び、現在のレベルで何が出力されるかを見る */
static void print_all_levels(void) {
    dbglog(DBG_DEAD,     " [0] DEAD     : system is dead\n");
    dbglog(DBG_CRITICAL, " [1] CRITICAL : critical error\n");
    dbglog(DBG_ERROR,    " [2] ERROR    : error code=%d\n", -1);
    dbglog(DBG_WARNING,  " [3] WARNING  : low memory?\n");
    dbglog(DBG_NOTICE,   " [4] NOTICE   : significant event\n");
    dbglog(DBG_INFO,     " [5] INFO     : value=0x%08x\n", 0xC0FFEEu);
    dbglog(DBG_DEBUG,    " [6] DEBUG    : user debug\n");
    dbglog(DBG_KDEBUG,   " [7] KDEBUG   : kernel debug\n");
}

/* A か START が押されるまで待つ。START なら 1 を返す */
static int wait_button(void) {
    int prev = CONT_A | CONT_START; /* 押しっぱなしを無視するため */

    printf("\n  A: next   START: exit\n");
    fflush(stdout);

    for(;;) {
        maple_device_t *dev = maple_enum_type(0, MAPLE_FUNC_CONTROLLER);
        int buttons = 0;

        if(dev) {
            cont_state_t *st = (cont_state_t *)maple_dev_status(dev);
            if(st)
                buttons = st->buttons;
        }

        int pressed = buttons & ~prev;
        prev = buttons;

        if(pressed & CONT_START) return 1;
        if(pressed & CONT_A)     return 0;

        thd_sleep(16);
    }
}

static void page_level(int lvl, const char *title) {
    clear_screen();
    printf("=== %s ===\n", title);
    dbglog_set_level(lvl);
    printf("dbglog_set_level(%s) -> level=%d\n\n", level_name(lvl), dbglog_level);
    print_all_levels();
    fflush(stdout);
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    /* 標準出力を画面に出す (外すとシリアル / dcload に出力されます) */
    dbgio_dev_select("fb");

    for(;;) {
        /* 1. 初期状態: KOS の既定は DBG_INFO */
        clear_screen();
        printf("=== KOS dbglog sample ===\n");
        printf("default level = %d (%s)\n", dbglog_level, level_name(dbglog_level));
        printf("DBGLOG_LEVEL_SUPPORT = %d\n\n", DBGLOG_LEVEL_SUPPORT);
        print_all_levels();
        printf("\n-> DEBUG/KDEBUG are filtered\n");
        if(wait_button()) break;

        /* 2. WARNING 以上だけ */
        page_level(DBG_WARNING, "Errors and warnings only");
        if(wait_button()) break;

        /* 3. すべて表示 */
        page_level(DBG_MAX, "Show everything");
        if(wait_button()) break;

        /* 4. 出力禁止 */
        page_level(DBG_DISABLED, "Logging disabled");
        printf(" (nothing printed above)\n");
        if(wait_button()) break;

        /* 5. DBG_SOURCE: モジュール単位のデバッグ出力 */
        clear_screen();
        printf("=== DBG_SOURCE() ===\n");
        dbglog_set_level(DBG_ERROR);
        printf("level=%s\n", level_name(dbglog_level));
        printf("DBG_SOURCE(MY_MODULE_DEBUG)    = %d\n", DBG_SOURCE(MY_MODULE_DEBUG));
        printf("DBG_SOURCE(OTHER_MODULE_DEBUG) = %d\n\n", DBG_SOURCE(OTHER_MODULE_DEBUG));
        dbglog(DBG_SOURCE(MY_MODULE_DEBUG),    " my module   : printed (defined)\n");
        dbglog(DBG_SOURCE(OTHER_MODULE_DEBUG), " other module: hidden unless DBG_MAX\n");

        dbglog_set_level(DBG_MAX);
        printf("\nlevel=%s\n", level_name(dbglog_level));
        dbglog(DBG_SOURCE(OTHER_MODULE_DEBUG), " other module: printed at DBG_MAX\n");

        dbglog_set_level(DBG_INFO); /* 既定に戻す */
        if(wait_button()) break;
    }

    clear_screen();
    printf("Bye!\n");
    fflush(stdout);
    thd_sleep(1000);
    return 0;
}
