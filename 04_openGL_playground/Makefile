INC  = -I "./INC"
INC	+= -I "../lib/glad/include"
INC	+= -I "../lib/glfw-3.4.bin.WIN64/include"
INC	+= -I "../lib/stb"
INC	+= -I "../lib/glm/glm"
INC	+= -I "../lib/assimp/include"
INC	+= -I "../lib/assimp/build/include"

LIBS  = -L "./lib/glad/lib"
LIBS += -L "../lib/glfw-3.4.bin.WIN64/lib-mingw-w64"

CFLAGS = -g -O1
LDFLAGS = -lglfw3 -lgdi32 -lopengl32

SRC_DIR   = ./SRC
GLAD_DIR  = ../lib/glad/src
BUILD_DIR = ./build

SRC_CPP  = $(wildcard $(SRC_DIR)/*.cpp)
SRC_GLAD = $(wildcard $(GLAD_DIR)/*.c)

OBJ_CPP = $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SRC_CPP))
OBJ_GLAD = $(patsubst $(GLAD_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRC_GLAD))

TARGET = $(BUILD_DIR)/main.exe

all: prepare $(TARGET)

$(TARGET):$(OBJ_CPP) $(OBJ_GLAD)
	g++ $^ $(CFLAGS) $(LDFLAGS) $(LIBS) -o $@
	@echo Running $(TARGET)...
	@$(TARGET)

$(BUILD_DIR)/%.o:$(SRC_DIR)/%.cpp
	g++ -c $^ $(CFLAGS) $(INC) -o $@

$(BUILD_DIR)/%.o:$(GLAD_DIR)/%.c
	gcc -c $^ $(CFLAGS) $(INC) -o $@

.PHONY: cls prepare

cls:
	@rm -rf build/
	@rm -f ./*.o ./*exe
	@echo Complete clean!

prepare:
	@mkdir -p $(BUILD_DIR)