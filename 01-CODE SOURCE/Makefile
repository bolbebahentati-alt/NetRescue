CC         = gcc
CFLAGS     = -std=c99 -Wall -Wextra -Iinclude

TARGET     = netrescue_fr
GUI_TARGET = NetRescueGUI

CLI_SRCS   = src/main.c src/ui.c src/network.c src/algorithms.c src/diagnostics.c src/storage.c src/menus.c
CLI_OBJS   = $(CLI_SRCS:.c=.o)

GUI_SRCS   = src/gui.c src/ui.c src/network.c src/algorithms.c src/diagnostics.c src/storage.c

ifeq ($(OS),Windows_NT)
	GUI_LIBS   = -lraylib -lopengl32 -lgdi32 -lwinmm
	GUI_TARGET = NetRescueGUI.exe
else
	GUI_LIBS   = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
endif

.PHONY: all gui run run-gui clean

all: $(TARGET)

$(TARGET): $(CLI_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

gui: $(GUI_TARGET)

$(GUI_TARGET): $(GUI_SRCS)
	$(CC) $(CFLAGS) -o $@ $^ $(GUI_LIBS)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

run-gui: $(GUI_TARGET)
	./$(GUI_TARGET)

clean:
	rm -f $(CLI_OBJS) $(TARGET) $(TARGET).exe $(GUI_TARGET) NetRescueGUI.exe
