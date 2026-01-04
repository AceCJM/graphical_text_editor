#include <stdio.h>
#include <SFML/Graphics.h>


sfRenderWindow* initSFML(char passedWindowName[]);

sfText* createText(char* text);

void drawText(sfText* sf_text);

void clean();