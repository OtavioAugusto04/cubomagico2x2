#ifndef BUSCA_ASTAR_H
#define BUSCA_ASTAR_H

#include "estado.h"
#include "motor_busca.h"
#include "estrutura_dados.h"
#include <memory>

class BuscaAStar
{
private:
    int total_estados_visitados;

public:
    BuscaAStar();

    bool buscar(Estado estado_inicial);
    bool buscarComRetorno(Estado estado_inicial, Estado &estado_resolvido);
    int getTotalEstadosVisitados() const;
};

#endif