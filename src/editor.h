void constrainCursor(const char* text);
int getIndexFromCursor(const char* text, int row, int col);
void alterCharBuffer(char** b_textFileData, int index, char newData[]);
void drawTextFile(char** b_textFileData);
void drawCursor(char** b_textFileData);
void drawEditorMessage(char* message);