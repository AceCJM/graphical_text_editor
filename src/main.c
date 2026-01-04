#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SFML/Graphics.h>

#include "fileio.h"
#include "screen.h"
#include "editor.h"

extern int *cx;
extern int *cy;


// Editor flags
int confirmExit = 0;
int fileSaved = 0; 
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
                if (sfKeyboard_isKeyPressed(sfKeyS) && (sfKeyboard_isKeyPressed(sfKeyLControl) || sfKeyboard_isKeyPressed(sfKeyRControl))) {
                    saveFile(fileName, b_textFileData);
                    fileSaved = 1;
                }
                else if (sfKeyboard_isKeyPressed(sfKeyX) && (sfKeyboard_isKeyPressed(sfKeyLControl) || sfKeyboard_isKeyPressed(sfKeyRControl))) {
                    if (fileSaved) {
                        running = 0;
                    } else if (confirmExit == 0) {
                        confirmExit = 1;
                    } else if (confirmExit == 1) {
                        running = 0;
                    }
                }
            }
        }

        // Constrain cursor after any input
        constrainCursor(b_textFileData);

        // Check for editor messages
        if (confirmExit) drawEditorMessage("Are you sure you want to exit? Any unsaved data will be discarded/\n");

        cursorIndex = getIndexFromCursor(b_textFileData, *cy, *cx);
        if (typedChar != 0) {
            if (typedChar == '\b') {
                alterCharBuffer(&b_textFileData, cursorIndex, "\b");
            }
            else if (typedChar == 127) {
                alterCharBuffer(&b_textFileData, cursorIndex, "\x7f");
            }
            else {
                char temp[2] = {typedChar, '\0'};
                alterCharBuffer(&b_textFileData, cursorIndex, temp);
            }
        }

        sfRenderWindow_clear(sf_window, sfBlack); // Clear display for frame creation

        drawTextFile(&b_textFileData);
        drawCursor(&b_textFileData);

        sfRenderWindow_display(sf_window); // Draw frame to screen

        // Declare typedChar to null
        typedChar = 0;
        eventHappened = 0;

        // Reset confirmExit only if Ctrl+X is not being held
        if (confirmExit > 0 && !sfKeyboard_isKeyPressed(sfKeyX)) {
            confirmExit = 0;
        }
        if (fileSaved) fileSaved = 0;
    }
    
    // Clean up resources after the loop
    clean();
    printf("\rProgram Exited\n");
    return EXIT_SUCCESS;
}