CC = g++

TARGET = build/libminiui.so

SRC = $(wildcard src/*.cc) \
      $(wildcard src/widgets/*.cc)

OBJ = $(SRC:src/%.cc=build/%.o)

GLAD_OBJ = build/glad.o

CFLAGS = -Wall -Wextra -O2 -fPIC -Iinclude
LDFLAGS = -shared

LIBS = -lglfw -lGL

all: $(TARGET)

$(TARGET): $(OBJ) $(GLAD_OBJ)
	$(CC) $(LDFLAGS) -o $@ $^ $(LIBS)

build/%.o: src/%.cc
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

build/glad.o: src/glad.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

install: $(TARGET)
	cp $(TARGET) /usr/lib/
	mkdir -p /usr/local/include/miniui
	cp include/*.h /usr/local/include/miniui/
	mkdir -p /usr/local/include/miniui/widgets
	cp include/widgets/*.h /usr/local/include/miniui/widgets/

clean:
	rm -rf build

rebuild: clean all