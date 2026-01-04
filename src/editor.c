#include <stdio.h>
#include <stdlib.h>
#include <string.h> 

#include "screen.h"

// Cursor position variables
int cx_val = 0;
int cy_val = 0;
int* cx = &cx_val;  // cursor column (x position)
int* cy = &cy_val;  // cursor row (y position)

// Function to count lines in text
int countLines(const char* text) {
    if (!text || !*text) return 1;
    int lines = 1;
    for (const char* p = text; *p; p++) {
        if (*p == '\n') lines++;
    }
    return lines;
}

// Function to get line length at specific row
int getLineLength(const char* text, int row) {
    if (!text) return 0;
    
    int currentRow = 0;
    int lineStart = 0;
    int i = 0;
    
    while (text[i] && currentRow <= row) {
        if (text[i] == '\n' || text[i] == '\0') {
            if (currentRow == row) {
                return i - lineStart;
            }
            currentRow++;
            lineStart = i + 1;
        }
        i++;
    }
    
    // If we reach end and it's the target row
    if (currentRow == row) {
        return i - lineStart;
    }
    
    return 0;
}

// Function to constrain cursor to text bounds
void constrainCursor(const char* text) {
    if (!text) {
        *cx = 0;
        *cy = 0;
        return;
    }

    int totalLines = countLines(text);

    // Constrain row
    if (*cy >= totalLines) *cy = totalLines - 1;
    if (*cy < 0) *cy = 0;

    // Constrain column
    int lineLen = getLineLength(text, *cy);
    if (*cx >= lineLen) *cx = lineLen;
    if (*cx < 0) *cx = 0;
}

// Function to get index in text from cursor position
int getIndexFromCursor(const char* text, int row, int col) {
    if (!text) return 0;
    int currentRow = 0;
    int index = 0;
    while (text[index] && currentRow < row) {
        if (text[index] == '\n') {
            currentRow++;
        }
        index++;
    }
    index += col;
    return index;
}

void alterCharBuffer(char** b_textFileData, int index, char newData[]) {
    size_t len = strlen(*b_textFileData);

    if (index < 0) {
        return;  // Safety check
    }
    if (index > (int)len) {
        index = len;  // Clamp index to buffer length
    }

    size_t newDataLen = strlen(newData);

    if (newData[0] == '\b') { // Backspace detection
        if (index > 0) {
            char* temp = realloc(*b_textFileData, len); // shrink by 1
            if (temp) {
                *b_textFileData = temp;
                memmove(&(*b_textFileData)[index - 1], &(*b_textFileData)[index], len - index + 1); // +1 to include null terminator
                (*cx)--; // Move cursor left
                if (*cx < 0) {
                    (*cy)--;
                    *cx = getLineLength(*b_textFileData, *cy);
                }
            }
        }
        constrainCursor(*b_textFileData);
        return;
    } else if (newData[0] == 127) { // Delete detection
        if (index < (int)len) {
            char* temp = realloc(*b_textFileData, len); // shrink by 1
            if (temp) {
                *b_textFileData = temp;
                memmove(&(*b_textFileData)[index], &(*b_textFileData)[index + 1], len - index); // includes null terminator
            }
        }
        constrainCursor(*b_textFileData);
        return;
    } else if (*newData == '\n') { // Handle newline character
        char* temp = realloc(*b_textFileData, len + 2); // Grow buffer for \n and null terminator (\0)
        if (temp) {
            *b_textFileData = temp;
            memmove(&(*b_textFileData)[index + 1], &(*b_textFileData)[index], len - index + 1); // Shift data to the right
            (*b_textFileData)[index] = '\n';
            (*cx) = 0; // Reset column to 0
            (*cy)++;   // Move to the next line
        }
        constrainCursor(*b_textFileData);
        return;
    } else if (newDataLen > 0) {
        char* temp = realloc(*b_textFileData, len + newDataLen + 1); // grow for new data + null
        if (temp) {
            *b_textFileData = temp;
            memmove(&(*b_textFileData)[index + newDataLen], &(*b_textFileData)[index], len - index + 1); // +1 for null terminator
            memcpy(&(*b_textFileData)[index], newData, newDataLen);
            (*cx) += newDataLen; // Move cursor right
        }
        constrainCursor(*b_textFileData);
        return;
    }
}

void drawTextFile(char** b_textFileData) {
    const char* text = *b_textFileData;
    if (!text) return;
    
    const char* lineStart = text;
    while (*text) {
        if (*text == '\n') {
            // Draw the line from lineStart to text
            size_t lineLen = text - lineStart;
            char* line = (char*)malloc(lineLen + 1);
            if (line) {
                memcpy(line, lineStart, lineLen);
                line[lineLen] = '\0';
                sfText* sf_text = createText(line);
                drawText(sf_text);
                sfText_destroy(sf_text);
                free(line);
            }
            lineStart = text + 1;
        }
        text++;
    }
    // Draw the last line if no trailing newline
    if (lineStart < text) {
        size_t lineLen = text - lineStart;
        char* line = (char*)malloc(lineLen + 1);
        if (line) {
            memcpy(line, lineStart, lineLen);
            line[lineLen] = '\0';
            sfText* sf_text = createText(line);
            drawText(sf_text);
            sfText_destroy(sf_text);
            free(line);
        }
    }
}