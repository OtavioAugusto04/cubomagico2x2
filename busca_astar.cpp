#include "busca_astar.h"
#include "interface.h" // Se precisar de funções de interface
#include <iostream>

BuscaAStar::BuscaAStar() : total_estados_visitados(0) {}

bool BuscaAStar::buscar(Estado estado_inicial)
{
    total_estados_visitados = 0;

    std::cout << "\n=== BUSCA A* (A-STAR) ===" << std::endl;
    std::cout << "Explorando estados com base na heuristica g(n) + h(n)..." << std::endl;

    // Usar o MOTOR DE BUSCA com a FilaPrioridadeAStar
    auto estrutura = std::make_unique<FilaPrioridadeAStar>();
    MotorBusca motor(std::move(estrutura));

    std::cout << "\nIniciando busca A*..." << std::endl;
    bool encontrou = motor.executarBusca(estado_inicial);
    total_estados_visitados = motor.getContadorEstados();

    if (encontrou)
    {
        std::cout << "\nSolucao encontrada com A*!" << std::endl;
        std::cout << "Total de estados visitados: " << total_estados_visitados << std::endl;
    }
    else
    {
        // A* deve encontrar uma solução se ela existir, então este caso é raro.
        std::cout << "\nNenhuma solucao encontrada com A*." << std::endl;
        std::cout << "Total de estados visitados: " << total_estados_visitados << std::endl;
    }

    return encontrou;
}

bool BuscaAStar::buscarComRetorno(Estado estado_inicial, Estado &estado_resolvido)
{
    total_estados_visitados = 0;

    std::cout << "\n=== BUSCA A* (A-STAR) ===" << std::endl;
    std::cout << "Explorando estados com base na heuristica g(n) + h(n)..." << std::endl;

    // Usar o MOTOR DE BUSCA com a FilaPrioridadeAStar
    auto estrutura = std::make_unique<FilaPrioridadeAStar>();
    MotorBusca motor(std::move(estrutura));

    std::cout << "\nIniciando busca A*..." << std::endl;
    bool encontrou = motor.executarBuscaComRetorno(estado_inicial, estado_resolvido);
    total_estados_visitados = motor.getContadorEstados();

    if (encontrou)
    {
        std::cout << "\nSolucao encontrada com A*!" << std::endl;
        std::cout << "Total de estados visitados: " << total_estados_visitados << std::endl;
    }
    else
    {
        std::cout << "\nNenhuma solucao encontrada com A*." << std::endl;
        std::cout << "Total de estados visitados: " << total_estados_visitados << std::endl;
    }

    return encontrou;
}

int BuscaAStar::getTotalEstadosVisitados() const
{
    return total_estados_visitados;
}