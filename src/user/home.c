#include <stout.h>
#include <time.h>
#include <keyboard.h>
#include <stdfuncs.h>
#include <fat12.h>
#include <ata.h>
#include <shell.h>
#include <games.h>
#include <apps.h>

void draw_menu_items(int selected) {
    write("%k%b%g[1]%b%k   Shell",     NERO, (selected == 1) ? BLU_CHIARO : BIANCO, 26, 4, NERO, BIANCO);
    write("%k%b%g[2]%b%k   Utility",   NERO, (selected == 2) ? BLU_CHIARO : BIANCO, 26, 6, NERO, BIANCO);
    write("%k%b%g[3]%b%k   System",    NERO, (selected == 3) ? BLU_CHIARO : BIANCO, 26, 8, NERO, BIANCO);
    write("%k%b%g[4]%b%k   Games",     NERO, (selected == 4) ? BLU_CHIARO : BIANCO, 26, 10, NERO, BIANCO);
}

void draw_menu_items_utility(int selected) {
    write("%k%b%g[1]%b%k   Time",       NERO, (selected == 1) ? BLU_CHIARO : BIANCO, 26, 4, NERO, BIANCO);
    write("%k%b%g[2]%b%k   Calculator", NERO, (selected == 2) ? BLU_CHIARO : BIANCO, 26, 6, NERO, BIANCO);
}

void draw_menu_items_system(int selected) {
    write("%k%b%g[1]%b%k   Sysinfo", NERO, (selected == 1) ? BLU_CHIARO : BIANCO, 26, 4, NERO, BIANCO);
    write("%k%b%g[2]%b%k   Hexdump", NERO, (selected == 2) ? BLU_CHIARO : BIANCO, 26, 6, NERO, BIANCO);
    write("%k%b%g[3]%b%k   DevTools", NERO, (selected == 3) ? BLU_CHIARO : BIANCO, 26, 8, NERO, BIANCO);
}

void draw_home(int selected) {
    clear_screen();
    bordo_sfondo();
    write_center("[ Home ]", 0, BLU);
    draw_menu_items(selected);
}

void draw_utility(int selected) {
    clear_screen();
    bordo_sfondo();
    write("%k%g[0] Back", NERO, 0, 0);
    write_center("[ Utility ]", 0, BLU);
    draw_menu_items_utility(selected);
}

void draw_system(int selected) {
    clear_screen();
    bordo_sfondo();
    write("%k%g[0] Back", NERO, 0, 0);
    write_center("[ System ]", 0, BLU);
    draw_menu_items_system(selected);
}

void load_home(void) {
    int selected = 0;
    draw_home(selected);

    while (1) {
        char k = get_key();
        if (k == '1')      { selected = 1; draw_menu_items(selected); }
        else if (k == '2') { selected = 2; draw_menu_items(selected); }
        else if (k == '3') { selected = 3; draw_menu_items(selected); }
        else if (k == '4') { selected = 4; draw_menu_items(selected); }
        else if (k == '\n') {
            if (selected == 1) {
                terminal_run();
            } else if (selected == 2) {
                load_utility();
            } else if (selected == 3) {
                load_system();
            } else if (selected == 4) {
                game_menu();
            }
            selected = 0;
            draw_home(selected);
        }
    }
}

void load_utility(void) {
    int selected = 0;
    draw_menu_items_utility(selected);

    clear_screen();
    bordo_sfondo();
    write("%k%g[0] Back", NERO, 0, 0);
    write_center("[ Utility ]", 0, BLU);
    draw_menu_items_utility(0);

    while (1) {
        char k = get_key();
        if (k == '0') return;
        if(k == '1') { 
            selected = 1; draw_menu_items_utility(selected);
        }
        if(k == '2') { 
            selected = 2; draw_menu_items_utility(selected);
        }
        else if (k == '\n') {
            if (selected == 1) {
                time_app();write("%b",NERO);
            } else if (selected == 2) {
                calculator_app(); 
            }
            selected = 0;
            draw_utility(selected);
        }
    }
}

void load_system(void) {
    int selected = 0;

    clear_screen();
    bordo_sfondo();
    write("%k%g[0] Back", NERO, 0, 0);
    write_center("[ System ]", 0, BLU);
    draw_menu_items_system(0);

    while (1) {
        char k = get_key();
        if (k == '0') return;
        if(k == '1') { 
            selected = 1; draw_menu_items_system(selected);
        }
        if(k == '2') { 
            selected = 2; draw_menu_items_system(selected);
        }
        if(k == '3') { 
            selected = 3; draw_menu_items_system(selected);
        }
        else if (k == '\n') {
            if (selected == 1) {
                sysinfo_app();write("%b",NERO);
            } else if (selected == 2) {
                hexdump_app(); 
            }
            selected = 0;
            draw_system(selected);
        }
    }
}