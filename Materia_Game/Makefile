# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: vlad-darius-turlas                        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/20                               #+#    #+#              #
#    Updated: 2025/11/20                              ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = materia_game

CC = g++
CFLAGS = -Wall -Wextra -Werror -std=c++98

# Directoare
SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj
BIN_DIR = bin

# Include paths
INC_FLAGS = -I$(INC_DIR) \
            -I$(INC_DIR)/core \
            -I$(INC_DIR)/materia \
            -I$(INC_DIR)/materia/basic \
            -I$(INC_DIR)/materia/advanced \
            -I$(INC_DIR)/combat \
            -I$(INC_DIR)/game \
            -I$(INC_DIR)/utils

# Source files organizate pe categorii
CORE_SRCS = $(SRC_DIR)/core/AMateria.cpp \
            $(SRC_DIR)/core/Character.cpp \
            $(SRC_DIR)/core/MateriaSource.cpp

MATERIA_BASIC_SRCS = $(SRC_DIR)/materia/basic/Ice.cpp \
                     $(SRC_DIR)/materia/basic/Cure.cpp \
                     $(SRC_DIR)/materia/basic/Fire.cpp \
                     $(SRC_DIR)/materia/basic/Lightning.cpp

MATERIA_ADVANCED_SRCS = $(SRC_DIR)/materia/advanced/Blizzard.cpp \
                        $(SRC_DIR)/materia/advanced/Inferno.cpp \
                        $(SRC_DIR)/materia/advanced/ThunderStorm.cpp \
                        $(SRC_DIR)/materia/advanced/HolyLight.cpp \
                        $(SRC_DIR)/materia/advanced/Poison.cpp \
                        $(SRC_DIR)/materia/advanced/Plague.cpp \
                        $(SRC_DIR)/materia/advanced/ToxicCloud.cpp \
                        $(SRC_DIR)/materia/advanced/FrostLightning.cpp \
                        $(SRC_DIR)/materia/advanced/MagmaBurst.cpp \
                        $(SRC_DIR)/materia/advanced/Shield.cpp

MATERIA_SRCS = $(SRC_DIR)/materia/MateriaRecipe.cpp

COMBAT_SRCS = $(SRC_DIR)/combat/CombatSystem.cpp \
              $(SRC_DIR)/combat/Enemy.cpp \
              $(SRC_DIR)/combat/Boss.cpp

GAME_SRCS = $(SRC_DIR)/game/GameMenu.cpp \
            $(SRC_DIR)/game/Shop.cpp \
            $(SRC_DIR)/game/Achievement.cpp \
            $(SRC_DIR)/game/Difficulty.cpp

UTILS_SRCS = $(SRC_DIR)/utils/Utils.cpp

MAIN_SRC = $(SRC_DIR)/main.cpp

# Toate sursele
SRCS = $(CORE_SRCS) $(MATERIA_BASIC_SRCS) $(MATERIA_ADVANCED_SRCS) \
       $(MATERIA_SRCS) $(COMBAT_SRCS) $(GAME_SRCS) $(UTILS_SRCS) $(MAIN_SRC)

# Object files
OBJS = $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

# Colors pentru output
GREEN = \033[0:32m
RED = \033[0:31m
YELLOW = \033[0:33m
BLUE = \033[0:34m
NC = \033[0m

all: $(BIN_DIR) $(OBJ_DIR) $(BIN_DIR)/$(NAME)

$(BIN_DIR):
	@mkdir -p $(BIN_DIR)

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)
	@mkdir -p $(OBJ_DIR)/core
	@mkdir -p $(OBJ_DIR)/materia/basic
	@mkdir -p $(OBJ_DIR)/materia/advanced
	@mkdir -p $(OBJ_DIR)/materia
	@mkdir -p $(OBJ_DIR)/combat
	@mkdir -p $(OBJ_DIR)/game
	@mkdir -p $(OBJ_DIR)/utils

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@echo "$(BLUE)Compilez: $<$(NC)"
	@$(CC) $(CFLAGS) $(INC_FLAGS) -c $< -o $@

$(BIN_DIR)/$(NAME): $(OBJS)
	@echo "$(GREEN)Linkuiesc $(NAME)...$(NC)"
	@$(CC) $(CFLAGS) $(OBJS) -o $(BIN_DIR)/$(NAME)
	@echo "$(GREEN)✓ $(NAME) compilat cu succes în $(BIN_DIR)/$(NC)"

clean:
	@echo "$(YELLOW)Curat obiecte...$(NC)"
	@rm -rf $(OBJ_DIR)
	@echo "$(GREEN)✓ Obiecte șterse$(NC)"

fclean: clean
	@echo "$(YELLOW)Curat executabil...$(NC)"
	@rm -f $(BIN_DIR)/$(NAME)
	@echo "$(GREEN)✓ Executabil șters$(NC)"

re: fclean all

run: all
	@echo "$(BLUE)Rulez $(NAME)...$(NC)"
	@./$(BIN_DIR)/$(NAME)

.PHONY: all clean fclean re run
