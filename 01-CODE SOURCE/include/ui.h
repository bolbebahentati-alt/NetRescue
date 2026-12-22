#ifndef UI_H
#define UI_H

/* Interface */
void line(void);
void title(const char *text);
void logo(void);

/* Input validation */
int readLine(char *buffer, int size);
int readInt(const char *message, int min, int max);
void readName(const char *message, char *name);
void pauseProgram(void);

#endif
