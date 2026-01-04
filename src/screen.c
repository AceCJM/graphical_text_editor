#include <stdio.h>
#include <SFML/Graphics.h>


const int width_val = 800;
const int height_val = 800;
const int* width = &width_val;
const int* height = &height_val;

sfVideoMode sf_videoMode = {width_val, height_val, 32};
sfRenderWindow* sf_window;
sfFont* sf_font;
sfText* sf_text;
char* windowName;
char fontFilePath[] = "meslolgsnf.ttf";

sfRenderWindow* initSFML(char passedWindowName[]) {
    windowName = passedWindowName;
    sf_window = sfRenderWindow_create(sf_videoMode, windowName, sfResize | sfClose, NULL);
    if (!sf_window) {
        return NULL;
    }
    // load sf_text
    sf_font = sfFont_createFromFile(fontFilePath);
    if (!sf_font) {
        return NULL;
    }
    return sf_window;
}

sfText* createText(char* text) {
    sf_text = sfText_create();
    sfText_setString(sf_text, text);
    sfText_setFont(sf_text, sf_font);
    sfText_setCharacterSize(sf_text, 50);
    return sf_text;
}

void drawText(sfText* sf_text) {
    sfRenderWindow_drawText(sf_window, sf_text, NULL);
}

void clean() {
    sfFont_destroy(sf_font);
    sfRenderWindow_destroy(sf_window);
}