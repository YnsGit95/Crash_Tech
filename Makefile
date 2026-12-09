# Compilateur et options(de configuration)
CC = gcc
CFLAGS  = -Wall -Wextra -g -Iinclude
LDFLAGS =

# Dossiers
SRC_DIR = src
OBJ_DIR = obj
INC_DIR = include

#Exécutable
EXEC = crashTech

#Modules compilés
SRCS = $(SRC_DIR)/main.c \
       $(SRC_DIR)/menu.c \
       $(SRC_DIR)/utils.c \
       $(SRC_DIR)/csv.c \
       $(SRC_DIR)/avl.c \
       $(SRC_DIR)/year_data.c \
       $(SRC_DIR)/age_data.c \
       $(SRC_DIR)/crash_data.c \
#on transforme les sources.c en .o
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

#"wildcard" demande à make de chercher les fichiers qui correspondent au motif include/*.h(un point h tout simplement) 
#alors cette etape nous permet de Lister tous les fichiers .h du dossier include/. Si l'un d'eux est modifié alors tous les .c sont recompilés 
HEADERS = $(wildcard $(INC_DIR)/*.h)

#pour faire le all on a besoin de exec
all: $(EXEC)

# Édition de liens(on fabrique crashtech)
$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Couleur orange #EA7500 (RGB 234,117,0)
ORANGE = \033[38;2;234;117;0m
RESET  = \033[0m

# Compilation de chaque .c en .o (obj/ est créé si besoin)(ou tout simpllement icic on repond a la question:d'ou vient ces .o)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS) | $(OBJ_DIR)#ce dernier truc voulait dire que cet obj_dir doit exister pour continuer
	$(CC) $(CFLAGS) -c $< -o $@   #ce symbole :"$@" pour la cible(le .c)
                                  #ce symbole;"$<" pour dire quon a besoin que du .c pas de .h

#on va creer le dosiier obj
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR) #le -p pour eviter une erreur si y'en a

run: $(EXEC)
	@echo ""
	@echo "  ██████╗██████╗  █████╗ ███████╗██╗  ██╗    ████████╗███████╗ ██████╗██╗  ██╗"
	@echo " ██╔════╝██╔══██╗██╔══██╗██╔════╝██║  ██║    ╚══██╔══╝██╔════╝██╔════╝██║  ██║"
	@echo " ██║     ██████╔╝███████║███████╗███████║       ██║   █████╗  ██║     ███████║"
	@echo " ██║     ██╔══██╗██╔══██║╚════██║██╔══██║       ██║   ██╔══╝  ██║     ██╔══██║"
	@echo " ╚██████╗██║  ██║██║  ██║███████║██║  ██║       ██║   ███████╗╚██████╗██║  ██║"
	@echo "  ╚═════╝╚═╝  ╚═╝╚═╝  ╚═╝╚══════╝╚═╝  ╚═╝       ╚═╝   ╚══════╝ ╚═════╝╚═╝  ╚═╝"
	@echo ""
	./$(EXEC)


# Nettoyage : supprime obj/ et l'exécutable(pour qu'on renvoie rien)
clean:
	rm -rf $(OBJ_DIR) $(EXEC)

rebuild: clean all#tout est supprimer et recompilé
#phony dit au make que ces commande la ne sont pas des fichiers
.PHONY: all run clean rebuild//on efface tout ce qui a ete compilé et puis recompile depuis zero
