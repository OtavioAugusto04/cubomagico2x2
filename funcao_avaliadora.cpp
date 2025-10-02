#include "funcao_avaliadora.h"
#include <cmath> // Para usar a função ceil()
bool FuncaoAvaliadora::ehEstadoFinal(const Estado &estado)
{
    std::vector<int> cubo = estado.getCubo();

    // Verifica se todas as 6 faces estao resolvidas
    for (int face = 0; face < 6; face++)
    {
        if (!faceResolvida(cubo, face))
        {
            return false;
        }
    }
    return true;
}

bool FuncaoAvaliadora::faceResolvida(const std::vector<int> &cubo, int face)
{
    int primeira_cor = cubo[face * 4];
    for (int pos = 1; pos < 4; pos++)
    {
        if (cubo[face * 4 + pos] != primeira_cor)
        {
            return false;
        }
    }
    return true;
}

// HEURÍSTICA APRIMORADA PARA A*
int FuncaoAvaliadora::calcularHeuristica(const Estado &estado)
{
    // Heurística baseada no número de adesivos fora do lugar.
    // Um único movimento pode, no máximo, corrigir a posição de 8 adesivos (que não estão na face que gira).
    // Dividir o total de adesivos errados por 8 nos dá uma estimativa admissível do número de movimentos restantes.
    std::vector<int> cubo = estado.getCubo();
    int adesivos_fora_do_lugar = 0;

    // Para cada uma das 24 posições de adesivo...
    for (int i = 0; i < 24; ++i)
    {
        // A cor correta para a posição 'i' é determinada pela sua face.
        // Posições 0-3  devem ter cor 0 (Front)
        // Posições 4-7  devem ter cor 1 (Back)
        // ... e assim por diante.
        int cor_correta = i / 4;

        if (cubo[i] != cor_correta)
        {
            adesivos_fora_do_lugar++;
        }
    }

    // Usamos ceil() para arredondar para cima, garantindo um inteiro e mantendo a admissibilidade.
    return static_cast<int>(ceil(adesivos_fora_do_lugar / 8.0));
}
