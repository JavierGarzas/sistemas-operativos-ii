# Compilador y flags
CC = g++
CFLAGS = -Wall -Wextra -O2 -std=c++20 -pthread -Ilib

# Directorios
SRCDIR = src
OBJDIR = obj
BINDIR = exec

# Archivos fuente y objetos
SOURCES = $(wildcard $(SRCDIR)/*.cpp) # Todos los archivos cpp en src
OBJECTS = $(patsubst $(SRCDIR)/%.cpp, $(OBJDIR)/%.o, $(SOURCES)) # Para cada archivo cpp en src, se crea un archivo .o en obj
EXECUTABLE = $(BINDIR)/SSOOIIGLE

# Regla por defecto
all: $(EXECUTABLE)

# Regla para compilar archivos .cpp en .o
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Regla para enlazar el ejecutable final
$(EXECUTABLE): $(OBJECTS) | $(BINDIR)
	$(CC) $(CFLAGS) $^ -o $@

# Crear directorios si no existen
$(OBJDIR):
	mkdir -p $(OBJDIR)

$(BINDIR):
	mkdir -p $(BINDIR)

# Regla para ejecutar el programa
# Uso: make run NOMBRELIBRO=archivo.txt PALABRA=castillo NHILOS=2
run: $(EXECUTABLE)
	./$(EXECUTABLE) $(CLIENTES)
# Limpiar archivos compilados
clean:
	rm -rf $(BINDIR) $(OBJDIR) *~

.PHONY: all clean run
