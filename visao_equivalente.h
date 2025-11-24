#ifndef VISAO_EQUIVALENTE_H
#define VISAO_EQUIVALENTE_H

#include "grafo.h"
#include <stdbool.h>


int coleta_ids_transacoes(lista transacoes, int *trans_ids);

// Coleta todas as operações de leitura e escrita (ignora commits)
// Retorna o número total de operações coletadas
int coleta_operacoes_rw(lista transacoes, operacao_t ***ops_out);

// Preenche estruturas auxiliares para análise de equivalência por visão
void preenche_estruturas_visao(operacao_t **ops, int total_ops, int n_trans, int *read_from, int *read_idx, int *n_reads, int *writer_last, int **writer_set, int *writer_count);

// Função que retorna 1 se o escalonamento G for SV, 0 caso NV
int verifica_visao(lista transacoes);

#endif 

