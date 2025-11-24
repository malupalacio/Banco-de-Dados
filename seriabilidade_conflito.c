#include "seriabilidade_conflito.h"

// Adiciona uma transação ao grafo, se ainda não existir, e insere sua operação
grafo adiciona_transacao(grafo G, int transacao, operacao_t op, int *id_vert) {
  vertice v = busca_chave_int(transacao, vertices(G), (int_f_obj) vertice_transacao);

  if (!v) {
      adiciona_vertice((*id_vert), transacao, G); 
      v = busca_chave_int(transacao, vertices(G), (int_f_obj) vertice_transacao);
      (*id_vert)++; 
    }

    adiciona_operacao(v, op); // Adiciona a opercao na lista de operacoes do vertice que contem a transacao

  return G;
}

// Adiciona arestas de conflito entre transações no grafo
void adiciona_arestas_conflito(grafo G) {
    int id_aresta = 1;
    lista vertices_list = vertices(G);

    // Para cada par de transações i e j diferentes
    for (no i = primeiro_no(vertices_list); i; i = proximo(i)) {
        vertice vertice_i = conteudo(i);
        lista operacoes_i = operacoes(vertice_i);
        if (!operacoes_i) continue;

        for (no op_i = primeiro_no(operacoes_i); op_i; op_i = proximo(op_i)) {
            operacao_t *opi = conteudo(op_i);

            for (no j = proximo(i); j; j = proximo(j)) {
                vertice vertice_j = conteudo(j);
                lista operacoes_j = operacoes(vertice_j);
                if (!operacoes_j) continue;

                for (no op_j = primeiro_no(operacoes_j); op_j; op_j = proximo(op_j)) {
                    operacao_t *opj = conteudo(op_j);

                    // Se operam no mesmo atributo
                    if (opi->atributo == opj->atributo) {
                        // Conflito: W antes de R ou W, ou R antes de W (e tempos compatíveis)
                        if ((opi->operacao == 'W' && (opj->operacao == 'R' || opj->operacao == 'W') && opj->tempo > opi->tempo) ||
                            (opi->operacao == 'R' && opj->operacao == 'W' && opj->tempo > opi->tempo)) {

                            adiciona_aresta(id_aresta++, vertice_id(vertice_i), vertice_id(vertice_j), G);
                        }

                        // Também verifica o inverso (opj antes de opi)
                        if ((opj->operacao == 'W' && (opi->operacao == 'R' || opi->operacao == 'W') && opi->tempo > opj->tempo) ||
                            (opj->operacao == 'R' && opi->operacao == 'W' && opi->tempo > opj->tempo)) {

                            adiciona_aresta(id_aresta++, vertice_id(vertice_j), vertice_id(vertice_i), G);
                        }
                    }
                }
            }
        }
    }
}

// Busca em profundidade (DFS) para detectar ciclos
int tem_ciclo_dfs(vertice v) {
    v->estado = ABERTO;  // visitando

    for (no a = primeiro_no(fronteira_saida(v)); a; a = proximo(a)) {
        aresta ar = conteudo(a);
        vertice vizinho = vertice_v(ar);

        if (vizinho->estado == ABERTO) {
            return 1;  // ciclo detectado
        }
        if (vizinho->estado == 0) {
            if (tem_ciclo_dfs(vizinho)) {
                return 1;
            }
        }
    }

    v->estado = PROCESSADO;  // visitado completamente
    return 0;
}

// Verifica se o grafo é acíclico (serializável por conflito)
int verifica_serial_dfs(grafo G) {
    lista vs = vertices(G);

    // Marca todos os vértices como não visitados
    for (no ni = primeiro_no(vs); ni; ni = proximo(ni)) {
        vertice v = conteudo(ni);
        v->estado = 0;
    }

    // Faz DFS a partir dos vértices ainda não visitados
    for (no ni = primeiro_no(vs); ni; ni = proximo(ni)) {
        vertice v = conteudo(ni);
        if (estado(v) == 0) {
            if (tem_ciclo_dfs(v)) {
                return 0;  // ciclo detectado, nao eh serializavel
            }
        }
    }

    return 1;  // sem ciclos, ou seja, eh serializável
}
