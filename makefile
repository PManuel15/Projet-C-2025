
# make			// pour lancer gcc
# make clean	// pour supprimer les .o et l'exécutable
#make clean all	// fait make et clean a la fois
# ./main.out  	// a la racine du projet pour lancer le programme

# Compilateur et options
CC      = gcc
CFLAGS  = -W -I./src -I"/opt/homebrew/Cellar/raylib/5.5/include"   # Chemin vers raylib.h A CHANGER SI BESOIN
LDFLAGS = -lraylib -lm -L"/opt/homebrew/Cellar/raylib/5.5/lib"     # Chemin vers libraylib.a A CHANGER SI BESOIN

#Pour Dhruvi
#CFLAGS  = -W -I./src -I"C:\raylib\raylib\src" #Chemin vers raylib.h
#LDFLAGS = -lraylib -lwinmm -lgdi32 -lopengl32 -lm -L"C:\raylib\raylib\src"  # Chemin vers libraylib.a

# Répertoire source
SRC_DIR = src

# Fichiers sources et objets
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c,$(SRC_DIR)/%.o,$(SRCS))

# Nom de l'exécutable
TARGET = main.out

# Règle par défaut
all: $(TARGET)

# Link : génère l'exécutable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Compile : génère chaque .o
$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage
clean:
	rm -f $(OBJS) $(TARGET)

# Regénérer tout
rebuild: clean all

.PHONY: all clean rebuild
