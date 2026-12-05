# Definir compilador
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -pthread -Iinclude

# Directorios
SRC_DIR = src
INCLUDE_DIR = include
OBJ_DIR = obj
EXEC_DIR = exec

# Archivos
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SOURCES))
EXECUTABLE = $(EXEC_DIR)/SSOOIIGLE

# Regla principal
all: $(EXECUTABLE)

# Compilar archivos objeto
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Enlazar el ejecutable
$(EXECUTABLE): $(OBJECTS) | $(EXEC_DIR)
	$(CXX) -pthread $(OBJECTS) -o $(EXECUTABLE)

# Crear directorios si no existen
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(EXEC_DIR):
	mkdir -p $(EXEC_DIR)

start: $(EXECUTABLE)
	./$(EXECUTABLE) ejemplo.txt red 3

# Limpiar archivos generados
clean:
	rm -rf $(OBJ_DIR) $(EXEC_DIR)

.PHONY: all start clean
