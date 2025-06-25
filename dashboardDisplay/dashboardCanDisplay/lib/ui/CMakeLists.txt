SET(SOURCES components/ui_comp_dropdown.c
    components/ui_comp_roller.c
    components/ui_comp.c
    screens/ui_Home.c
    ui.c
    components/ui_comp_hook.c
    ui_helpers.c
    images/ui_img_comb_background_png.c
    images/ui_img_slider_battery_png.c
    images/ui_img_speed_slider_png.c
    images/ui_img_icn_flash_png.c
    images/ui_img_fhecolorrpm_png.c
    images/ui_img_settings_corner_png.c
    images/ui_img_icn_settings_png.c
    images/ui_img_canstatusb_png.c
    images/ui_img_canstatusy_png.c
    images/ui_img_canstatusr_png.c
    images/ui_img_motorb_png.c
    images/ui_img_motory_png.c
    images/ui_img_motorr_png.c
    images/ui_img_imdb_png.c
    images/ui_img_imdy_png.c
    images/ui_img_imdr_png.c
    images/ui_img_batteryb_png.c
    images/ui_img_batteryy_png.c
    images/ui_img_batteryr_png.c
    images/ui_img_batterychargingb_png.c
    images/ui_img_batterychargingy_png.c
    images/ui_img_batterychargingr_png.c
    images/ui_img_meswar_png.c
    images/ui_img_meserr_png.c
    fonts/ui_font_Big.c
    fonts/ui_font_Medium.c
    fonts/ui_font_Number.c
    fonts/ui_font_Small.c)

add_library(ui ${SOURCES})
