#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SFML/Graphics.h>

#include "fileio.h"
#include "screen.h"
#include "editor.h"

extern int *cx;
extern int *cy;

int running = 1;

int main(int argc, char *argv[]) {

    // CLI Args
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    
    // Declarations for loading the text file
    char fileName[strlen(argv[1]) + 1];
    strcpy(fileName, argv[1]);
    long fileSize;
    char* b_fileData = loadFile(fileName);
    fileSize = strlen(b_fileData);
    if (b_fileData) {
        printf("File size %ld bytes\n", fileSize);
        printf("File contents:\n%.*s", (int)fileSize, b_fileData);
    }
    
    // Initialize b_textFileData with loaded data
    char *b_textFileData;
    if (b_fileData) {
        b_textFileData = malloc(fileSize + 1); // +1 of null terminator
        if (b_textFileData) {
            memcpy(b_textFileData, b_fileData, fileSize);
            b_textFileData[fileSize] = '\0';
        }
        free(b_fileData);
    } else {
        b_textFileData = malloc(1);
        b_textFileData[0] = '\0';
    }
    
    // Initialize SFML
    // char windowName[] = "Plain Text Editor";
    sfRenderWindow* sf_window;
    sfVideoMode mode = {800, 600, 32};
    sf_window = initSFML("Plain Text Editor");

    // Check if SFML initialized correctly
    if (!sf_window) {
        printf("Failed to initialize SFML window or font\n");
        return 1;
    }
    
    sfEvent sf_event;
    sfText* sf_text;

    char typedChar;
    int cursorIndex;

    // Main loop for editor
    while (running)
    {   
        int eventHappened = 0;
        // Poll window events
        while (sfRenderWindow_pollEvent(sf_window, &sf_event)) {
            if (sf_event.type == sfEvtClosed) {
                running = 0;
            }
            else if (sf_event.type == sfEvtTextEntered) {
                eventHappened = 1;
                if (sf_event.text.unicode >= 32 && sf_event.text.unicode < 128) {
                    typedChar = (char)sf_event.text.unicode;
                }
            }
            else if (sf_event.type == sfEvtKeyPressed) { // Detect if key pressed is not unicode ie. \b, left, right, \n, ect.
                eventHappened = 1;
                switch (sf_event.key.code)
                {
                case sfKeyBackspace:
                    typedChar = '\b';
                    break;
                case sfKeyReturn:
                    typedChar = '\n';
                    break;
                case sfKeyDelete:
                    typedChar = 127;
                    break;
                case sfKeyTab:
                    typedChar = '\t';
                    break;
                case sfKeyRight:
                    (*cx)++;
                    constrainCursor(b_textFileData);
                    break;
                case sfKeyLeft:
                    (*cx)--;
                    constrainCursor(b_textFileData);
                    break;
                case sfKeyUp:
                    (*cy)--; // Move up decreases row
                    constrainCursor(b_textFileData);
                    break;
                case sfKeyDown:
                    (*cy)++; // Move down increases row
                    constrainCursor(b_textFileData);
                    break;
                }
            }
        }

        // Constrain cursor after any input
        constrainCursor(b_textFileData);

        sfRenderWindow_clear(sf_window, sfBlack); // Clear display for frame creation
        
        drawTextFile(&b_textFileData);
        
        sfRenderWindow_display(sf_window); // Draw frame to screen
        
        cursorIndex = getIndexFromCursor(b_textFileData, *cy, *cx);
        if (typedChar != 0) {
            if (typedChar == '\b') {
                printf("Backspace\n");
                alterCharBuffer(&b_textFileData, cursorIndex, "\b");
            }
            else if (typedChar == 127) {
                printf("Delete\n");
                alterCharBuffer(&b_textFileData, cursorIndex, "\x7f");
            }
            else {
                printf("%c\n", typedChar);
                char temp[2] = {typedChar, '\0'};
                alterCharBuffer(&b_textFileData, cursorIndex, temp);
            }
        }
        if (eventHappened) {
            printf("cx: %d, cy: %d\n", *cx, *cy);
            printf("%d\n", cursorIndex);
        }
        
        // Declare typedChar to null
        typedChar = 0;
        eventHappened = 0;
        
    }
    
    // Clean up resources after the loop
    clean();
    printf("\rProgram Exited\n");
    return EXIT_SUCCESS;
}