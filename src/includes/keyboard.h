// keyboard.h
#ifndef KEYBOARD_H
#define KEYBOARD_H

// Legge un carattere. blocca finché l'utente non preme un tasto.
char kb_getchar(void);

void kb_readline(char *buf, int max, void (*echo)(char));
void kb_readline_box(char *buf, int max, void (*echo)(char));
int kb_is_ctrl_pressed(void);
char get_key(void);

#endif
