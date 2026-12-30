#include <stout.h>
#include <time.h>
#include <keyboard.h>
#include <stdfuncs.h>
#include <fat12.h>
#include <ata.h>
#include <shell.h>
#include <games.h>

#define CALC_HIST_MAX 14  
#define CALC_LINE_MAX 72


void time_app(){
    clear_screen();
    bordo_sfondo();
    write("%k%g[0] Back", NERO, 0, 0);
    write_center("[ Time ]", 0, BLU);

    write("%g%k%bClock:",3,5,BIANCO,NERO);
    for(int i=2;i<77;i++){
        write("%g%b ",i,6,BLU_CHIARO);
    }

    write("%g%k%bUptime:",3,8,BIANCO,NERO);
    for(int i=2;i<77;i++){
        write("%g%b ",i,9,BLU_CHIARO);
    }

    while(1){
        uint8_t hrs = get_rtc_hours();
        uint8_t min = get_rtc_minutes();
        uint8_t sec = get_rtc_seconds();

        int uptimesec = get_uptime_sec();

        write("%g",3,6);
        write("%b%k[ %s%d:",BLU_CHIARO,BIANCO, hrs+2<10 ? "0":"",hrs+2);

        if(min<10) {write("0");} write("%b%k%d:",BLU_CHIARO,BIANCO,min);

        if(sec<10) {write("0");} write("%b%k%d ]\n\n",BLU_CHIARO,BIANCO,sec);

        write("%g",3,9);
        write("%b%k%d seconds",BLU_CHIARO, BIANCO, uptimesec);
        
        char k = get_key();
        if (k == '0')return;
        delay_ms(500);

    }
    
}

void sysinfo_app(){
    clear_screen();
    bordo_sfondo();
    write("%k%g[0] Back", NERO, 0, 0);
    write_center("[ Sysinfo ]", 0, BLU);

    write("%b%g%k# %kOS name:     Zepto OS",NERO,3,3,VERDE,BIANCO);
    write("%g%k# %kOS version:  Pivot (1.0.0)",3,4,VERDE,BIANCO);
    write("%g%k# %kDisplay:     VGA Text Mode (80x25)",3,5,VERDE,BIANCO);
    write("%g%k# %kOS Mode:     x86 (32-bit Protected Mode)",3,6,VERDE,BIANCO);
    write("%g%k# %kShell:       Zepto Kernel Shell (0.3.0)",3,7,VERDE,BIANCO);
    write("%g%k# %kFile system: QDOS FAT12",3,8,VERDE,BIANCO);
    write("%g%kThank you for choosing us :)",50,23,GIALLO);

    while(1){
        char k = get_key();
        if (k == '0')return;
    }
}

void hexdump_app(){
    clear_screen();
    bordo_sfondo();
    write("%k%g[0] Back", NERO, 0, 0);
    write_center("[ Hexdump ]", 0, BLU);

    for(int i=2;i<77;i++){
        write("%g%b ",i,5,BLU_CHIARO);
    }

    char input[256];
    int line_terminal = 5; 
	pos_char = line_terminal * 80;

    write("%g%k > ", 3, 5, BIANCO);
	kb_readline(input, 10, pputc);
    write("%b",NERO);

    char *arg = input;

    while (*arg == ' ') {
        arg++;
    }
    unsigned int addr = hexstr_to_int(arg);

    clear_screen();
    bordo_sfondo();

    hexdump((void*)addr, 256);

    bordo_sfondo();write("%b",NERO);
    write("%g%k[ Hexdump at %s ]\n\n%b", 29, 0, NERO, arg,NERO);
    write("%k%g[0] Back", NERO, 0, 0);

    while (1) {
        char k = get_key();
        
        if (k == '0') {
            return; 
        }
    }

}

void draw_tab_bar(int selected) {
    int y_tab = 22;
    int x = 2;

    const char *labels[4] = {
        "[1] Modulo %",
        "[2] Shift L/R",
        "[3] Bitwise",
        "[4] Confronti"
    };

    for (int i = 1; i < 79; i++) {
        write("%g%b ", i, y_tab, NERO);
    }

    for (int t = 0; t < 4; t++) {
        int active = (selected == (t + 1));
        int bg = active ? BLU_CHIARO : GRIGIO;
        int fg = active ? NERO : BIANCO;

        write("%b%g%k %s ", bg, x, y_tab, fg, labels[t]);

        int len = 0;
        while (labels[t][len] != '\0') len++;
        x += len + 3;
    }

    for (int i = 1; i < 79; i++) {
        write("%g%b ", i, y_tab - 1, NERO);
    }
}

void draw_calc_help(int selected) {
    clear_screen();
    bordo_sfondo();
    write("%k%g[0] Back", NERO, 0, 0);
    write_center("[ Calculator - Help ]", 0, BLU);

    for (int i = 1; i < 79; i++) {
        write("%g%b ", i, 2, GRIGIO);
    }

    switch (selected) {
        case 1:
            write("%b%g%kScheda 1: Resto della divisione (%)", NERO, 4, 5, BLU_CHIARO);
            write("%b%g%kSintassi:  a % b", NERO, 4, 7, BIANCO);
            write("%b%g%kRestituisce il resto intero di a / b.", NERO, 4, 9, GRIGIO);
            write("%b%g%kEsempio:  17 % 5  ->  2", NERO, 4, 11, VERDE);
            write("%b%g%kNota:     se b == 0 restituisce Error.", NERO, 4, 13, ROSSO);
            break;

        case 2:
            write("%b%g%kScheda 2: Bit Shift (L / R)", NERO, 4, 5, BLU_CHIARO);
            write("%b%g%kSintassi:  a L b   |   a R b", NERO, 4, 7, BIANCO);
            write("%b%g%kL (<<): sposta a sinistra (equivale a * 2^b).", NERO, 4, 9, GRIGIO);
            write("%b%g%kR (>>): sposta a destra (equivale a / 2^b).", NERO, 4, 10, GRIGIO);
            write("%b%g%kEsempio:  3 L 2 -> 12   |   20 R 2 -> 5", NERO, 4, 12, VERDE);
            break;

        case 3:
            write("%b%g%kScheda 3: Operatori Bitwise (&, |, ^)", NERO, 4, 5, BLU_CHIARO);
            write("%b%g%kSintassi:  a & b  |  a | b  |  a ^ b", NERO, 4, 7, BIANCO);
            write("%b%g%k& AND: bit a 1 solo se entrambi sono 1.", NERO, 4, 9, GRIGIO);
            write("%b%g%k| OR:  bit a 1 se almeno uno e' 1.", NERO, 4, 10, GRIGIO);
            write("%b%g%k^ XOR: bit a 1 se i bit sono diversi.", NERO, 4, 11, GRIGIO);
            write("%b%g%kEsempio:  6 ^ 3 -> 5  (110 ^ 011 = 101)", NERO, 4, 13, VERDE);
            break;

        case 4:
            write("%b%g%kScheda 4: Confronti (<, >, =, !)", NERO, 4, 5, BLU_CHIARO);
            write("%b%g%kSintassi:  a < b | a > b | a = b | a ! b", NERO, 4, 7, BIANCO);
            write("%b%g%kRestituiscono True o False (non un numero).", NERO, 4, 9, GRIGIO);
            write("%b%g%kEsempio:  10 ! 3 -> True   |   4 = 4 -> True", NERO, 4, 11, VERDE);
            break;

        default:
            write("%b%g%kSeleziona una scheda con i tasti 1-4.", NERO, 4, 7, BIANCO);
            break;
    }

    draw_tab_bar(selected);
}

void calculator_app(){
    clear_screen();
    bordo_sfondo();
    write("%k%g[quit] Back", NERO, 0, 0);
    write_center("[ Calculator ]", 0, BLU);

    for(int i=2;i<77;i++){
        write("%g%b ",i,5,BLU_CHIARO);
    }

    char input[256];

    while(1){
        int line_terminal = 5; 
        pos_char = line_terminal * 80;

        write("%g%b                                 ",2,5,BLU_CHIARO);
        write("%b%g%k > ",BLU_CHIARO, 3, 5, BIANCO);

        kb_readline(input, 64, pputc);
        write("%g%b           %b",64,5,BIANCO,NERO);
        write("%b",NERO);


        char *args = input;

        if(strcmp(input, "quit")==0) return;
        else if(strcmp(input, "help")==0) {
            int x=0;
            draw_calc_help(x);
            continue;
        }

        int num1 = str_to_int(args);

        int i=0;
        while (args[i] >= '0' && args[i] <='9') i++; // salta il primo num
        while (args[i] == ' ') i++; // salta lo spazio fra num e l'op
        char op = args[i];

        i++;
        while(args[i] == ' ') i++; 
        int num2 = str_to_int(&args[i]);

        int risultato = 0;
        int bools = 2;
        int errors= 0;

        if (op == '+') {
            risultato = num1 + num2;
            
        } else if (op == '-') {
            risultato = num1 - num2;
            
        } else if (op == '*') {
            risultato = num1 * num2;
            
        } else if (op == '/') {
            if(num2==0){
                write("%b%g%kError",BIANCO,65,5,ROSSO);
                errors = 1;
            }else {
                int denom = (num2 < 0) ? -num2 : num2;
                int resto = num1 % num2;
                if(resto < 0) resto = -resto;

                int parte_intera = num1 / num2;
                int decimali = (resto * 100) / denom;

                int is_neg = ((num1 < 0) ^ (num2 < 0)) && (parte_intera == 0) && (decimali > 0);
                if(is_neg){
                    write("%b%g%k-%d.", BIANCO, 65, 5, NERO, parte_intera);
                } else {
                    write("%b%g%k%d.", BIANCO, 65, 5, NERO, parte_intera);
                }
                if(decimali < 10) write("0");
                write("%d", decimali);
                errors = 1;
            }
            
        }
        else if(op == '&') {
            risultato = num1 & num2;
        }
        else if(op == '|') {
            risultato = num1 | num2;
        }
        else if(op == '^') {
            risultato = num1 ^ num2;
        }
        else if (op == '<') {
            if (num1 < num2){
                bools = 1;
            }else{
                bools = 0;
            }
        }
        else if (op == '>') {
            if (num1 > num2){
                bools = 1;
            }else{
                bools = 0;
            }
        }else if (op == '%') {
            if (num2 == 0) {
                write("%b%g%kError",BIANCO,65,5,ROSSO);
                errors = 1;
            } else {
                risultato = num1 % num2;
            }
        }else if (op == 'L' || op == 'l') { 
            risultato = num1 << num2;
        } 
        else if (op == 'R' || op == 'r') { 
            risultato = num1 >> num2;
        }else if (op == '=') {
            bools = (num1 == num2) ? 1 : 0;
        }
        else if (op == '!') {
            bools = (num1 != num2) ? 1 : 0;
        }

        if(bools !=2){
            if (bools == 1){write("%b%g%kTrue\n\n",BIANCO,65,5,VERDE);}
            else if(bools == 0){write("%b%g%kFalse\n\n",BIANCO,65,5,ROSSO);}
        }else{
            if (errors != 1){
                write("%b%g%k%d\n\n",BIANCO,65,5,NERO,risultato);
            }
        }
    }
}