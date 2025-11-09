UNAME := $(shell uname)

BUILD_DIR := build

BIN_SRC := src/main.c src/render.c src/shader.c
BIN := $(BUILD_DIR)/main

GLAD_SRC := extern/glad/src/glad.c
GLAD_INC := -Iextern/glad/include

SDL_CFLAGS := $(shell pkg-config SDL3 --cflags)
SDL_LDFLAGS := $(shell pkg-config SDL3 --libs)

SRC += $(BIN_SRC)
SRC += $(GLAD_SRC)

INCFLAGS += $(GLAD_INC)
INCFLAGS += $(SDL_CFLAGS)

CFLAGS := -std=gnu99
CFLAGS += -Wall
CFLAGS += -g2

LDFLAGS += $(SDL_LDFLAGS)

ifeq ($(UNAME), Darwin)
	LDFLAGS += -framework OpenGL
else ifeq ($(UNAME), Linux)
	LDFLAGS += -lGL
endif

all: $(BIN) dirs

$(BIN): $(SRC)
	$(CC) $^ $(CFLAGS) $(INCFLAGS) $(LDFLAGS) -o $@

dirs:
	$(shell mkdir -p $(BUILD_DIR))

.PHONY: dirs
