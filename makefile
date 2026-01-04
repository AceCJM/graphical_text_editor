TARGET = main.c
OUTPUT = editor
SRC = ./src/
BUILD = ./build/
HEADERS = $(SRC)fileio.c $(SRC)screen.c $(SRC)editor.c
ARGS = -lcsfml-graphics -lcsfml-window
CC = gcc 


$(TARGET): 
	$(CC) $(SRC)$(TARGET) $(HEADERS) $(ARGS) -o $(BUILD)$(OUTPUT)

clean:
	rm -f $(BUILD)$(TARGET)

dev:
	rm -f $(BUILD)$(TARGET)
	$(CC) $(SRC)$(TARGET) $(HEADERS) $(ARGS) -o $(BUILD)$(OUTPUT)
