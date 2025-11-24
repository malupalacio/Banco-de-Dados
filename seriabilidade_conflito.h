#ifndef SERIABILIDADE_CONFLITO_H
#define SERIABILIDADE_CONFLITO_H

#include "grafo.h"

grafo adiciona_transacao(grafo G, int transacao, operacao_t op, int *id_vert);
void adiciona_arestas_conflito(grafo G);
int tem_ciclo_dfs(vertice v);
int verifica_serial_dfs(grafo G);

#endif //SERIABILIDADE_CONFLITO_H