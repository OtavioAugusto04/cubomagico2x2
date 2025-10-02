#ifndef ESTRUTURA_DADOS_H
#define ESTRUTURA_DADOS_H

#include "estado.h"
#include "funcao_avaliadora.h" // Incluir para usar a heurística
#include <queue>
#include <stack>
#include <vector>
#include <functional> // Para std::greater

// Interface abstrata para estruturas de dados
class EstruturaAbstrata
{
public:
    virtual ~EstruturaAbstrata() = default;
    virtual void adicionar(const Estado &estado) = 0;
    virtual Estado remover() = 0;
    virtual bool vazia() const = 0;
    virtual void limpar() = 0;
};

// Implementacao para modo jogador (fila simples)
class FilaJogador : public EstruturaAbstrata
{
private:
    std::queue<Estado> fila;

public:
    void adicionar(const Estado &estado) override;
    Estado remover() override;
    bool vazia() const override;
    void limpar() override;
};

// Para Busca em Largura
class FilaBFS : public EstruturaAbstrata
{
private:
    std::queue<Estado> fila;

public:
    void adicionar(const Estado &estado) override;
    Estado remover() override;
    bool vazia() const override;
    void limpar() override;
};

// Para Busca em Largura com Limite de Profundidade
class FilaBFSLimitada : public EstruturaAbstrata
{
private:
    std::queue<Estado> fila;
    int limite_profundidade;

public:
    FilaBFSLimitada(int limite);
    void adicionar(const Estado &estado) override;
    Estado remover() override;
    bool vazia() const override;
    void limpar() override;
    void setLimite(int novo_limite);
    int getLimite() const;
};

// Para Busca em Profundidade com Controle de Limite
class PilhaDFS : public EstruturaAbstrata
{
private:
    std::stack<Estado> pilha;
    int limite_profundidade;

public:
    PilhaDFS(int limite);
    void adicionar(const Estado &estado) override;
    Estado remover() override;
    bool vazia() const override;
    void limpar() override;
    void setLimite(int novo_limite);
    int getLimite() const;
};

// Para Busca A* (A-Star)
class FilaPrioridadeAStar : public EstruturaAbstrata
{
private:
    // Estrutura para encapsular o estado e seu custo f(n)
    struct EstadoComCusto
    {
        Estado estado;
        int custo_f;

        // Sobrecarga do operador '>' para que a fila de prioridade (max-heap) se comporte como uma min-heap.
        bool operator>(const EstadoComCusto& outro) const
        {
            return custo_f > outro.custo_f;
        }
    };
    
    // Fila de prioridade que ordena pelo menor custo_f.
    std::priority_queue<EstadoComCusto, std::vector<EstadoComCusto>, std::greater<EstadoComCusto>> fila_prioridade;

public:
    void adicionar(const Estado &estado) override;
    Estado remover() override;
    bool vazia() const override;
    void limpar() override;
};
#endif