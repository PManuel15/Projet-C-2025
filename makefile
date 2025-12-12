# Compilateur et options
CC      = gcc
#CFLAGS  = -Wall -Wextra -I./src -I"/opt/homebrew/Cellar/raylib/5.5/include" #Chemin vers raylib.h
CFLAGS  = -W -I./src -I"/opt/homebrew/Cellar/raylib/5.5/include" #Chemin vers raylib.h
LDFLAGS = -lraylib -lm -L"/opt/homebrew/Cellar/raylib/5.5/lib"  # Chemin vers libraylib.a

# Répertoire source
SRC_DIR = src

# Fichiers sources et objets
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c,%.o,$(SRCS))

# Nom de l'exécutable
TARGET = main.out

# Règle par défaut
all: $(TARGET)

# Règle pour générer l'exécutable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Règle pour générer les fichiers objets
%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Règle pour nettoyer les fichiers générés
clean:
	rm -f $(OBJS) $(TARGET)

# Règle pour regénérer tout
rebuild: clean all

.PHONY: all clean rebuild
