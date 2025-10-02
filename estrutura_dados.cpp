#include "estrutura_dados.h"
#include <stdexcept>

// FilaJogador
void FilaJogador::adicionar(const Estado &estado)
{
    fila.push(estado);
}

Estado FilaJogador::remover()
{
    if (fila.empty())
    {
        throw std::runtime_error("Estrutura vazia");
    }
    Estado estado = fila.front();
    fila.pop();
    return estado;
}

bool FilaJogador::vazia() const
{
    return fila.empty();
}

void FilaJogador::limpar()
{
    while (!fila.empty())
    {
        fila.pop();
    }
}

// FilaBFS
void FilaBFS::adicionar(const Estado &estado)
{
    fila.push(estado);
}

Estado FilaBFS::remover()
{
    if (fila.empty())
    {
        throw std::runtime_error("Estrutura vazia");
    }
    Estado estado = fila.front();
    fila.pop();
    return estado;
}

bool FilaBFS::vazia() const
{
    return fila.empty();
}

void FilaBFS::limpar()
{
    while (!fila.empty())
    {
        fila.pop();
    }
}

// FilaBFSLimitada
FilaBFSLimitada::FilaBFSLimitada(int limite) : limite_profundidade(limite) {}

void FilaBFSLimitada::adicionar(const Estado &estado)
{
    // So adiciona se nao exceder o limite de profundidade
    if (static_cast<int>(estado.getCaminho().size()) <= limite_profundidade)
    {
        fila.push(estado);
    }
}

Estado FilaBFSLimitada::remover()
{
    if (fila.empty())
    {
        throw std::runtime_error("Estrutura vazia");
    }
    Estado estado = fila.front();
    fila.pop();
    return estado;
}

bool FilaBFSLimitada::vazia() const
{
    return fila.empty();
}

void FilaBFSLimitada::limpar()
{
    while (!fila.empty())
    {
        fila.pop();
    }
}

void FilaBFSLimitada::setLimite(int novo_limite)
{
    limite_profundidade = novo_limite;
}

int FilaBFSLimitada::getLimite() const
{
    return limite_profundidade;
}

// PilhaDFS
PilhaDFS::PilhaDFS(int limite) : limite_profundidade(limite) {}

void PilhaDFS::adicionar(const Estado &estado)
{
    // So adiciona se nao exceder o limite de profundidade
    if (static_cast<int>(estado.getCaminho().size()) <= limite_profundidade)
    {
        pilha.push(estado);
    }
}

Estado PilhaDFS::remover()
{
    if (pilha.empty())
    {
        throw std::runtime_error("Estrutura vazia");
    }
    Estado estado = pilha.top();
    pilha.pop();
    return estado;
}

bool PilhaDFS::vazia() const
{
    return pilha.empty();
}

void PilhaDFS::limpar()
{
    while (!pilha.empty())
    {
        pilha.pop();
    }
}

void PilhaDFS::setLimite(int novo_limite)
{
    limite_profundidade = novo_limite;
}

int PilhaDFS::getLimite() const
{
    return limite_profundidade;
}

// Implementação da FilaPrioridadeAStar
void FilaPrioridadeAStar::adicionar(const Estado &estado)
{
    // g(n) é o custo do caminho até agora (número de movimentos)
    int custo_g = estado.getCaminho().size();
    
    // h(n) é a estimativa heurística até o objetivo
    int custo_h = FuncaoAvaliadora::calcularHeuristica(estado);

    // f(n) = g(n) + h(n)
    int custo_f = custo_g + custo_h;

    fila_prioridade.push({estado, custo_f});
}

Estado FilaPrioridadeAStar::remover()
{
    if (fila_prioridade.empty())
    {
        throw std::runtime_error("Estrutura vazia");
    }
    Estado estado = fila_prioridade.top().estado;
    fila_prioridade.pop();
    return estado;
}

bool FilaPrioridadeAStar::vazia() const
{
    return fila_prioridade.empty();
}

void FilaPrioridadeAStar::limpar()
{
    // Cria uma nova fila vazia para limpar a atual
    std::priority_queue<EstadoComCusto, std::vector<EstadoComCusto>, std::greater<EstadoComCusto>> fila_vazia;
    fila_prioridade.swap(fila_vazia);
}