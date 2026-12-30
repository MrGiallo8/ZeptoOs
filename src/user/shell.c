#include <stout.h>
#include <time.h>
#include <keyboard.h>
#include <stdfuncs.h>
#include <fat12.h>
#include <ata.h>
#include <shell.h>
#include <games.h>

#define MAX_LINES 64
#define MAX_LINE_LEN 256

char editor_buffer[MAX_LINES][MAX_LINE_LEN];
int  editor_line_count = 0;

void load_file_into_editor(const char *filename) {
    uint8_t read_buff[2048];
    uint32_t read_size = 0;

    int res = read_file(filename, read_buff, &read_size);
    if (res != 0) {
        return; 
    }
    
    for(int i = 0; i < MAX_LINES; i++) {
        editor_buffer[i][0] = '\0';
    }
    
    int l = 0; 
    int c = 0; 
    
    for (uint32_t i = 0; i < read_size && l < MAX_LINES; i++) {
        char ch = (char)read_buff[i];
        
        if (ch == '\n' || ch == '\r') {
            if (ch == '\r' && i + 1 < read_size && read_buff[i+1] == '\n') {
                continue; 
            }
            editor_buffer[l][c] = '\0';
            l++;
            c = 0;

        } else {
            if (c < MAX_LINE_LEN - 1) {
                editor_buffer[l][c] = ch;
                c++;
                editor_buffer[l][c] = '\0';
            }
        }
    }
    
    editor_line_count = (l > 0) ? l : 1;
}

void text_editor(char *filename_to_open) {
    clear_screen();

    for(int i = 0; i < 80; i++){
        write("%g%b ", i, 0, GRIGIO);
    }

    write_center("[ Text Editor ]", 0, NERO);

    for(int i = 1; i < 23; i++){
		if(i<10){
			write("%g%b0%d", 0, i, GRIGIO, i); 
		} else{
			write("%g%b%d", 0, i, GRIGIO, i); 
		}
    }

	for(int i = 0; i < MAX_LINES; i++) {
        editor_buffer[i][0] = '\0';
    }
    editor_line_count = 1;

	if (filename_to_open != 0 && filename_to_open[0] != '\0') {
        load_file_into_editor(filename_to_open);
        
        for (int i = 0; i < editor_line_count; i++) {
            set_cursor_position(4, i + 1);
            write("%s", editor_buffer[i]);
        }
    }


	int cur_x = 4; 
    int cur_y = 1;  
    int line_idx = 0;
    int col_idx = 0;

	while(1){
        set_cursor_position(cur_x, cur_y); pos_char = cur_y * 80 + cur_x;

        char c = kb_getchar();

        if(kb_is_ctrl_pressed()){
            if(c == 's' || c == 'S'){
                clear_screen(); 
                char filename[16];
				bordo();
                write_center("Insert file name: ", 10, BIANCO);
                set_cursor_position(32, 13); pos_char = 11 * 80 + 32;
                kb_readline(filename, 16, pputc);

				uint32_t tot_bytes=0;
				for(int i=0; i< editor_line_count;i++){
					tot_bytes += strleng(editor_buffer[i]);
					if (i < editor_line_count - 1) tot_bytes += 1;
				}
                write_file(filename, (uint8_t*)editor_buffer, tot_bytes);
                clear_screen(); 
    			terminal_base();
				return;
            }
            if (c == 'q' || c == 'Q') {
                break;
            }
            continue;
        }

        if (c == '\n' || c == 13) {
            if (line_idx < MAX_LINES - 1) {
                line_idx++;
                editor_line_count++;
                col_idx = 0;
                cur_x = 4; 
                cur_y++; 
                if (cur_y > 22) cur_y = 22;
            }
        }

        else if (c == 8 || c == 127) {
            if (col_idx > 0) {
                col_idx--;
                cur_x--;
                editor_buffer[line_idx][col_idx] = '\0';

                set_cursor_position(cur_x, cur_y);pos_char = cur_y * 80 + cur_x;
                write(" ");
                set_cursor_position(cur_x, cur_y);pos_char = cur_y * 80 + cur_x;
            }
        }

        else if (c >= 32 && c <= 126) {
            if (col_idx < MAX_LINE_LEN - 1 && cur_x < 78) {
                editor_buffer[line_idx][col_idx] = c;
                editor_buffer[line_idx][col_idx + 1] = '\0';
                

                write("%k%b%c", BIANCO, NERO, c);
                
                col_idx++;
                cur_x++;
            }
        }
    }
}



void terminal_base(){
	write("\n%k \xC9\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xBB", BIANCO);
	write("\n%k \xBA                        %kZeptoOS Kernel v0.3.0 alpha                        %k\xBA", BIANCO, BLU_CHIARO, BIANCO);
	write("\n%k \xCC\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xB9", BIANCO);
	write("\n%k \xBA  Mode: Protected 32-bit       | CPU: x86 fam                              \xBA", BIANCO);
	write("\n%k \xC8\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xBC", BIANCO);
	write("\n");
}

void terminal_run(){
	char input[256];
	clear_screen();
	
	terminal_base();
	int line_terminal = 7; 

	pos_char = line_terminal * 80;

	while (1) {
		write("%kZeptoOS > ",BIANCO);
		kb_readline(input, 256, pputc);
		write("\n");
		    
		if(strcmp(input, "help") == 0){
			write("%k help     - show commands\n",BIANCO);
			write("%k clear    - clear the screen\n",BIANCO);
			write("%k quit     - exit the shell\n",BIANCO);
			write("%k print    - print the following string\n",BIANCO);
			write("%k sysinfo  - system infos\n",BIANCO);
			write("%k uptime   - shows kernel uptime\n",BIANCO);
			write("%k time     - shows time\n",BIANCO);
			write("%k game     - shows some games!\n",BIANCO);
			write("%k random64 - print a random 64bits number\n",BIANCO);
			write("%k random X - print a random with X digits\n",BIANCO);
		}
		else if (strcmp(input, "clear") == 0){
			clear_screen();
			terminal_base();
		}else if (strcmp(input, "cls") == 0){
			clear_screen();
			terminal_base();
		}
		else if (strcmp_n(input, "print ",6) == 0){
			write( input + 6 );
			write("\n\n");
		}
		else if(strcmp(input, "sysinfo")== 0){
			write("%k [ OS ]       %kZeptoOS Pivot [1.0.0]\n", GRIGIO_SCURO, BIANCO);
    		write("%k [ Mode ]     %kx86 (32-bit Protected Mode)\n", GRIGIO_SCURO, BIANCO);
    		write("%k [ Display ]  %kVGA Text Mode (80x25)\n", GRIGIO_SCURO, BIANCO);
    		write("%k [ Storage ]  %kFAT12 (fs.img)\n\n", GRIGIO_SCURO, BIANCO);

		}
		else if(strcmp(input, "uptime") == 0){
			int uptime = get_uptime_sec();
			write("%kUptime: %d sec\n\n", BIANCO, uptime);
		}
		else if(strcmp(input, "time") == 0){
			uint8_t hrs = get_rtc_hours();
    		uint8_t min = get_rtc_minutes();
    		uint8_t sec = get_rtc_seconds();

			if(min<10) {write("0");} write("%k[ %d:",BIANCO,hrs+2);

			if(min<10) {write("0");} write("%k%d:",BIANCO,min);

			if(sec<10) {write("0");} write("%k%d ]\n\n",BIANCO,sec);
		}
		else if(strcmp_n(input, "editor", 6)== 0){
			char *arg = input + 6;
			while (*arg == ' ') arg++; 
			text_editor(arg);
		}
		else if(strcmp(input, "random64")==0){
			uint64_t n_random = random64();
			write("%k%u\n\n", BIANCO, n_random);
		}
		else if(strcmp_n(input, "random", 6)== 0){
			char *argomento = input + 7;
			int cifre = str_to_int(argomento);
			uint64_t random_number = random_dig(cifre);
			write("%k%u\n\n",BIANCO,random_number);
		}
		else if(strcmp(input, "game")== 0){
			clear_screen();game_menu();clear_screen();terminal_base();
		}
		else if(strcmp_n(input, "calc ", 5)==0){

			char *args = input+5;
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
					write("%kDivisione per 0!",ROSSO);
					errors = 1;
				}else {
					risultato = num1 / num2;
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
					write("%kModulo per 0!\n\n", ROSSO);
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
				if (bools == 1){write("%kTrue\n\n",VERDE);}
				else if(bools == 0){write("%kFalse\n\n",VERDE);}
			}else{
				if (errors != 1){
					write("%k%d\n\n",VERDE,risultato);
				}
			}
			
		}
		else if(strcmp(input, "calc")==0){
			write("%kUnknown command: ",ROSSO);
			write(input);
			write("\n");
			write("%kInsert an expression after : %s\n",ROSSO,input);
			
		}
		else if (strcmp_n(input, "hexdump ", 8) == 0) {
			char *arg = input + 8;

			while (*arg == ' ') {
				arg++;
			}

			unsigned int addr = hexstr_to_int(arg);

			clear_screen();

			for (int i = 0; i < 80; i++) {
				write("%g%b ", i, 0, GRIGIO);
			}
			write("%g%k[ Hexdump at %s ]\n\n%b", 29, 0, NERO, arg,NERO);

			hexdump((void*)addr, 256);

			write("\n\n Press \'w\' to exit the hexdump...");
			
			while (1) {
				char k = get_key();
				
				if (k == 'w') {
					write("%k\n Leaving the hexdump...\n", BIANCO);
					delay_s(2);
					break; 
				}
			}
			clear_screen();terminal_base();
		}
		else if (strcmp_n(input, "touch ", 6) == 0) {
			char *filename = input + 6;
			char *content = "Ciao, questo e' un file di test scritto dal kernel!\n";
			
			uint32_t len = strleng(content);
			write("len=%d\n", len);
			int res = write_file(filename, (const uint8_t *)content, len);
			write("res=%d\n", res);

			if (res == 0) {
				write("%kFile written successfully!\n", BIANCO);
			} else {
				write("%kError during the writing of the file.\n", ROSSO);
			}

			uint8_t read_buff[512];
			uint32_t read_size = 0;
			

			int resq = read_file(filename, read_buff, &read_size);
			if (resq == 0) {
				if (read_size > 511) read_size = 511;
				read_buff[read_size] = '\0';
				write("%kFile read successfully, file:\n",BIANCO);
				write("%s", (char *)read_buff);
				write("\n");
			} else {
				write("%kError: cannot find the file or the file cannot be read.\n",ROSSO);
			}
		}
		else if(strcmp_n(input,"read ",5)==0){
			char *filename = input + 5;

			uint8_t read_buff[512];
			uint32_t read_size = 0;
			

			int resq = read_file(filename, read_buff, &read_size);
			if (resq == 0) {
				if (read_size > 511) read_size = 511;
				read_buff[read_size] = '\0';
				write("%kFile read successfully, file:\n",BIANCO);
				write("%s", (char *)read_buff);
				write("\n");
			} else {
				write("%kError: cannot find the file or the file cannot be read.\n",ROSSO);
			}

		}
		else if(strcmp_n(input,"beep ",5)==0){
			char *arg = input + 5;
			int freq = str_to_int(arg);

			beep(freq, 500);
			no_sound();
			write("Played %d Hz;\n",freq);
		}
		else if(strcmp(input,"bgtest")== 0){
			write("%k%bTest\n",BIANCO,BLU);
			write("%k%bTest\n",BLU,BIANCO);
			write("%k%bTest\n",NERO,BIANCO);
			write("%k%bTest\n%b\n",BIANCO,BIANCO,NERO);
		}
		else if(strcmp(input, "jingletest")==0){
			write("start.\n");

			__attribute__((aligned(4))) uint16_t note[] = {262, 330, 392, 523, 659, 784};
    
			for (int i = 0; i < 6; i++) {
				sound(note[i]);
				
				// Delay lungo forzato
				for (volatile int d = 0; d < 50000000; d++) { __asm__("nop"); }
				
				no_sound();
				
				// Pausa silenziosa tra le note
				for (volatile int d = 0; d < 10000000; d++) { __asm__("nop"); }
			}
			write("stop.\n");
		}
		else if(strcmp(input, "") == 0){
			// Nulla
		}
		else if(strcmp(input, "quit")== 0) return;
		else {
			write("%kUnknown command: ",ROSSO);
			write(input);
			write("\n\n");
		}
	}
	
}

