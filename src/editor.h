void initEditor(int* p_cx, int* p_cy);
int countLines(const char* text);
int getLineLength(const char* text, int row);
void constrainCursor(const char* text);
int getIndexFromCursor(const char* text, int row, int col);
void alterCharBuffer(char** b_textFileData, int index, char newData[]);
void drawTextFile(char** b_textFileData);