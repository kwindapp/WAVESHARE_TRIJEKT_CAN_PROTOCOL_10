
#include "screenecu.h"
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

extern void open_trijekt_mode1(void);

#ifdef __cplusplus
}
#endif

// ============================================================
// AIR WERK / TRIJEKT ECU DATA
// 800 x 480 / LVGL 8
// ============================================================

#define ECU_COUNT 20

static lv_obj_t *screen = NULL;
static lv_obj_t *values[ECU_COUNT] = {0};

// ============================================================
// COLORS
// ============================================================

#define COLOR_BG       0x080B10
#define COLOR_CARD     0x151B22
#define COLOR_BORDER   0x303943
#define COLOR_WHITE    0xF1F3F6
#define COLOR_ORANGE   0xFFAA44
#define COLOR_GREY     0x929CA8
#define COLOR_BACK     0xA64C1B

// ============================================================
// FONTS
// ============================================================

LV_FONT_DECLARE(ui_font_Hollow85);
#define FONT_BIG (&ui_font_Hollow85)

#if LV_FONT_MONTSERRAT_24
    #define FONT_MEDIUM (&lv_font_montserrat_24)
#else
    #define FONT_MEDIUM LV_FONT_DEFAULT
#endif

#if LV_FONT_MONTSERRAT_20
    #define FONT_HEADER (&lv_font_montserrat_20)
#else
    #define FONT_HEADER LV_FONT_DEFAULT
#endif

#if LV_FONT_MONTSERRAT_16
    #define FONT_SMALL (&lv_font_montserrat_16)
#else
    #define FONT_SMALL LV_FONT_DEFAULT
#endif

// ============================================================
// ECU INDEX
// Must match main.cpp exactly
// ============================================================

enum {
    ECU_RPM = 0,
    ECU_TORQUE,
    ECU_STATUS,
    ECU_FUEL,
    ECU_THROTTLE,
    ECU_PEDAL,
    ECU_EGAS,
    ECU_ETARGET,
    ECU_ENGINE_TEMP,
    ECU_AIR_TEMP,
    ECU_INTERNAL_TEMP,
    ECU_OIL_TEMP,
    ECU_INTAKE,
    ECU_EXTERNAL,
    ECU_FUEL_PRESSURE,
    ECU_OIL_PRESSURE,
    ECU_LAMBDA1,
    ECU_LAMBDA2,
    ECU_BATTERY,
    ECU_MAX_RPM
};

// ============================================================
// DASHBOARD BUTTON
// ============================================================

static void dashboard_clicked(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED) {
        open_trijekt_mode1();
    }
}

// ============================================================
// LABEL HELPER
// ============================================================

static lv_obj_t *create_label(
    lv_obj_t *parent,
    const char *text,
    const lv_font_t *font,
    uint32_t color
)
{
    lv_obj_t *label = lv_label_create(parent);

    if (!label) return NULL;

    lv_label_set_text(label, text);

    lv_obj_set_style_text_font(
        label, font, 0
    );

    lv_obj_set_style_text_color(
        label, lv_color_hex(color), 0
    );

    lv_obj_clear_flag(
        label, LV_OBJ_FLAG_CLICKABLE
    );

    return label;
}

// ============================================================
// CARD HELPER
// ============================================================

static lv_obj_t *create_card(
    lv_obj_t *parent,
    int x,
    int y,
    int w,
    int h
)
{
    lv_obj_t *card = lv_obj_create(parent);

    if (!card) return NULL;

    lv_obj_remove_style_all(card);

    lv_obj_set_pos(card, x, y);
    lv_obj_set_size(card, w, h);

    lv_obj_set_style_bg_color(
        card, lv_color_hex(COLOR_CARD), 0
    );

    lv_obj_set_style_bg_opa(
        card, LV_OPA_COVER, 0
    );

    lv_obj_set_style_border_color(
        card, lv_color_hex(COLOR_BORDER), 0
    );

    lv_obj_set_style_border_width(card, 1, 0);
    lv_obj_set_style_radius(card, 8, 0);
    lv_obj_set_style_pad_all(card, 0, 0);
    lv_obj_set_style_shadow_width(card, 0, 0);

    lv_obj_clear_flag(
        card, LV_OBJ_FLAG_SCROLLABLE
    );

    lv_obj_clear_flag(
        card, LV_OBJ_FLAG_CLICKABLE
    );

    return card;
}

// ============================================================
// BIG VALUE CARD
// ============================================================

static void create_big_value(
    lv_obj_t *parent,
    int index,
    const char *name,
    const char *unit,
    int x,
    int y
)
{
    const int w = 250;
    const int h = 118;

    lv_obj_t *card = create_card(
        parent, x, y, w, h
    );

    if (!card) return;

    // Title

    lv_obj_t *title = create_label(
        card,
        name,
        FONT_SMALL,
        COLOR_GREY
    );

    if (title) {
        lv_obj_align(
            title,
            LV_ALIGN_TOP_LEFT,
            12, 7
        );
    }

    // Large number

    lv_obj_t *value = create_label(
        card,
        "---",
        FONT_BIG,
        COLOR_WHITE
    );

    if (value) {

        lv_obj_set_width(value, w - 16);

        lv_obj_set_style_text_align(
            value,
            LV_TEXT_ALIGN_CENTER,
            0
        );

        lv_label_set_long_mode(
            value,
            LV_LABEL_LONG_CLIP
        );

        lv_obj_align(
            value,
            LV_ALIGN_CENTER,
            0, 0
        );
    }

    values[index] = value;

    // Unit

    lv_obj_t *unit_label = create_label(
        card,
        unit,
        FONT_SMALL,
        COLOR_ORANGE
    );

    if (unit_label) {
        lv_obj_align(
            unit_label,
            LV_ALIGN_BOTTOM_RIGHT,
            -12, -6
        );
    }
}

// ============================================================
// SMALL VALUE CARD
// ============================================================

static void create_small_value(
    lv_obj_t *parent,
    int index,
    const char *name,
    int x,
    int y
)
{
    const int w = 148;
    const int h = 50;

    lv_obj_t *card = create_card(
        parent, x, y, w, h
    );

    if (!card) return;

    // Small title

    lv_obj_t *title = create_label(
        card,
        name,
        FONT_SMALL,
        COLOR_GREY
    );

    if (title) {

        lv_obj_set_width(title, w - 10);

        lv_label_set_long_mode(
            title,
            LV_LABEL_LONG_CLIP
        );

        lv_obj_align(
            title,
            LV_ALIGN_TOP_LEFT,
            5, 2
        );
    }

    // Medium number

    lv_obj_t *value = create_label(
        card,
        "---",
        FONT_MEDIUM,
        COLOR_WHITE
    );

    if (value) {

        lv_obj_set_width(value, w - 10);

        lv_label_set_long_mode(
            value,
            LV_LABEL_LONG_CLIP
        );

        lv_obj_align(
            value,
            LV_ALIGN_BOTTOM_LEFT,
            5, -1
        );
    }

    values[index] = value;
}

// ============================================================
// CREATE COMPLETE ECU SCREEN
// ============================================================

lv_obj_t *screenecu_create(lv_obj_t *parent)
{
    if (screen) return screen;
    if (!parent) return NULL;

    screen = lv_obj_create(parent);

    if (!screen) return NULL;

    lv_obj_remove_style_all(screen);

    lv_obj_set_pos(screen, 0, 0);
    lv_obj_set_size(screen, 800, 480);

    lv_obj_set_style_pad_all(screen, 0, 0);
    lv_obj_set_style_border_width(screen, 0, 0);
    lv_obj_set_style_radius(screen, 0, 0);

    lv_obj_set_style_bg_color(
        screen,
        lv_color_hex(COLOR_BG),
        0
    );

    lv_obj_set_style_bg_opa(
        screen,
        LV_OPA_COVER,
        0
    );

    lv_obj_clear_flag(
        screen,
        LV_OBJ_FLAG_SCROLLABLE
    );

    // ========================================================
    // HEADER
    // ========================================================

    lv_obj_t *header = create_label(
        screen,
        "TRIJEKT  |  ECU DATA",
        FONT_HEADER,
        COLOR_ORANGE
    );

    if (header) {
        lv_obj_set_pos(header, 15, 13);
    }

    // ========================================================
    // DASHBOARD BACK BUTTON
    // ========================================================

    lv_obj_t *back = lv_btn_create(screen);

    if (back) {

        lv_obj_set_size(back, 170, 40);
        lv_obj_set_pos(back, 615, 5);

        lv_obj_set_style_bg_color(
            back,
            lv_color_hex(COLOR_BACK),
            0
        );

        lv_obj_set_style_radius(back, 8, 0);
        lv_obj_set_style_shadow_width(back, 0, 0);

        lv_obj_clear_flag(
            back,
            LV_OBJ_FLAG_SCROLLABLE
        );

        lv_obj_add_event_cb(
            back,
            dashboard_clicked,
            LV_EVENT_CLICKED,
            NULL
        );

        lv_obj_t *txt = create_label(
            back,
            "< DASHBOARD",
            FONT_SMALL,
            COLOR_WHITE
        );

        if (txt) lv_obj_center(txt);
    }

    // ========================================================
    // MAIN VALUES - ROW 1
    // ========================================================

    create_big_value(
        screen,
        ECU_BATTERY,
        "BATTERY",
        "V",
        15, 50
    );

    create_big_value(
        screen,
        ECU_LAMBDA1,
        "LAMBDA 1",
        "LAMBDA",
        275, 50
    );

    create_big_value(
        screen,
        ECU_INTAKE,
        "INTAKE PRESSURE",
        "hPa",
        535, 50
    );

    // ========================================================
    // MAIN VALUES - ROW 2
    // ========================================================

    create_big_value(
        screen,
        ECU_ENGINE_TEMP,
        "ENGINE TEMP",
        "°C",
        15, 176
    );

    create_big_value(
        screen,
        ECU_OIL_TEMP,
        "OIL TEMP",
        "°C",
        275, 176
    );

    create_big_value(
        screen,
        ECU_AIR_TEMP,
        "AIR TEMP",
        "°C",
        535, 176
    );

    // ========================================================
    // SECONDARY VALUES - ROW 1
    // ========================================================

    create_small_value(
        screen, ECU_RPM,
        "RPM", 15, 302
    );

    create_small_value(
        screen, ECU_TORQUE,
        "TORQUE Nm", 170, 302
    );

    create_small_value(
        screen, ECU_STATUS,
        "STATUS", 325, 302
    );

    create_small_value(
        screen, ECU_FUEL,
        "FUEL L/h", 480, 302
    );

    create_small_value(
        screen, ECU_THROTTLE,
        "THROTTLE %", 635, 302
    );

    // ========================================================
    // SECONDARY VALUES - ROW 2
    // ========================================================

    create_small_value(
        screen, ECU_PEDAL,
        "PEDAL %", 15, 360
    );

    create_small_value(
        screen, ECU_EGAS,
        "E-GAS", 170, 360
    );

    create_small_value(
        screen, ECU_ETARGET,
        "E-TARGET", 325, 360
    );

    create_small_value(
        screen, ECU_INTERNAL_TEMP,
        "ECU TEMP °C", 480, 360
    );

    create_small_value(
        screen, ECU_EXTERNAL,
        "EXT. hPa", 635, 360
    );

    // ========================================================
    // SECONDARY VALUES - ROW 3
    // ========================================================

    create_small_value(
        screen, ECU_FUEL_PRESSURE,
        "FUEL kPa", 15, 418
    );

    create_small_value(
        screen, ECU_OIL_PRESSURE,
        "OIL kPa", 170, 418
    );

    create_small_value(
        screen, ECU_LAMBDA2,
        "LAMBDA 2", 325, 418
    );

    create_small_value(
        screen, ECU_MAX_RPM,
        "MAX RPM", 480, 418
    );

    // ========================================================
    // AIR WERK BRANDING
    // ========================================================

    lv_obj_t *brand = create_label(
        screen,
        "AIR WERK",
        FONT_SMALL,
        COLOR_ORANGE
    );

    if (brand) {
        lv_obj_set_pos(brand, 654, 433);
    }

    // Start hidden - main.cpp controls navigation

    lv_obj_add_flag(
        screen,
        LV_OBJ_FLAG_HIDDEN
    );

    return screen;
}

// ============================================================
// RETURN VALUE LABEL TO MAIN.CPP
// ============================================================

lv_obj_t *screenecu_value_label(int index)
{
    if (index < 0 || index >= ECU_COUNT) {
        return NULL;
    }

    return values[index];
}
