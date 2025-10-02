# Variáveis
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = cubo_magico

# Arquivos fonte e objeto
SOURCES = main.cpp estado.cpp funcao_sucessora.cpp funcao_avaliadora.cpp estrutura_dados.cpp interface.cpp motor_busca.cpp jogo.cpp busca_dfs_iterativa.cpp busca_bfs.cpp busca_astar.cpp
OBJECTS = $(SOURCES:.cpp=.o)

# 1. Regra principal: Cria o executável linkando todos os arquivos objeto (.o)
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

# 2. Regra genérica: Cria cada arquivo objeto (.o) a partir de seu respectivo (.cpp)
# Esta regra usa a variável especial "$<" (primeira dependência) e "$@" (o alvo)
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# 3. Regra de Limpeza
clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: clean