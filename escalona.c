#include <stdio.h>
#include <stdlib.h>
#include "grafo.h"
#include "seriabilidade_conflito.h"
#include "visao_equivalente.h"

#define MAX_LINE_LENGTH 256


// verifica se a transação já está na lista de ativas
int transacao_ja_ativa(lista l, int transacao) {
  for (no n = primeiro_no(l); n != NULL; n = proximo(n)) {
      if (*(int*)conteudo(n) == transacao)
          return 1;
  }
  return 0;
}

// adiciona a transação à lista de commits, se ainda não estiver presente
void adiciona_commit(lista l, int transacao) {
  for (no n = primeiro_no(l); n != NULL; n = proximo(n)) {
      if (*(int*)conteudo(n) == transacao)
          return; // já está na lista
  }

  int *ptr = malloc(sizeof(int));
  *ptr = transacao;
  empilha(ptr, l);
}

void imprime_transacoes(lista l) {
  int count = 0;
  for (no n = primeiro_no(l); n != NULL; n = proximo(n)) {
      count++;
  }
  if (count == 0) return;

  int *valores = malloc(count * sizeof(int));
  int i = 0;
  for (no n = primeiro_no(l); n != NULL; n = proximo(n)) {
      valores[i++] = *(int*)conteudo(n);
  }

  // ordena os valores
  for (int i = 0; i < count; i++) {
      for (int j = i + 1; j < count; j++) {
          if (valores[i] > valores[j]) {
              int temp = valores[i];
              valores[i] = valores[j];
              valores[j] = temp;
          }
      }
  }

  // imprime formatado, ignorando qualquer transação com ID 0
  int printed = 0;
  for (int i = 0; i < count; i++) {
      if (valores[i] == 0) continue;

      if (printed > 0) printf(",");
      printf("%d", valores[i]);
      printed++;
  }

  free(valores);
}



//  ./escalona < teste.in > teste.out
int main(int argc, char **argv) {

  FILE *entrada = stdin;  // usa entrada padrão
 

  char linha[MAX_LINE_LENGTH];
  grafo G = cria_grafo(); // inicializa o grafo
  int id_vert = 1, escalonamento_id = 1;

  // listas para controlar transações em andamento e finalizadas (committed)
  lista trans_ativas = cria_lista();
  lista trans_finalizadas = cria_lista();

  // enquanto ha linhas para ler
  while (fgets(linha, sizeof(linha), entrada)) {
      operacao_t op;

      // le os campos da linha: tempo, transação, tipo de operação e atributo
      int n = sscanf(linha, "%d %d %c %c", &op.tempo, &op.transacao, &op.operacao, &op.atributo);
      if (n != 4) continue;  // Só processa se todos os 4 campos forem lidos
      
      G = adiciona_transacao(G, op.transacao, op, &id_vert); // para o algoritmo de seriabilidade por conflito

      // se a transação ainda não está ativa, adiciona na lista de ativas
      if (!transacao_ja_ativa(trans_ativas, op.transacao)) {
          int *ptr = malloc(sizeof(int));
          *ptr = op.transacao;
          empilha(ptr, trans_ativas);
      }

      // se a operação é um commit, registra como finalizada
      if (op.operacao == 'C') {
          adiciona_commit(trans_finalizadas, op.transacao);
      }

      // roda os dois algoritmos quando as todas transacoes ativas fazem commit
      if (tamanho(trans_ativas) == tamanho(trans_finalizadas)) {

        // adiciona arestas de conflito no grafo
        adiciona_arestas_conflito(G); // para o algoritmo de seriabilidade por conflito
     
        // verifica se o grafo é acíclico (serializável por conflito)
        int serial = verifica_serial_dfs(G);
        
        // verifica se o escalonamento eh equivalente por visao
        // retorna true se for equivalente ou false se nao
        int visao = verifica_visao(vertices(G)); 
    
        // imprime o resultado na saida esperada
        printf("%d ", escalonamento_id++);
        imprime_transacoes(trans_ativas);
        printf(" %s %s\n", serial ? "SS" : "NS", visao ? "SV" : "NV");
       
        // limpa as estruturas para o proximo agendamento
        destroi_grafo(G);
        G = cria_grafo();
        destroi_lista(trans_ativas);
        destroi_lista(trans_finalizadas);
        id_vert = 1;
    }
  }

  destroi_lista(trans_ativas);
  destroi_lista(trans_finalizadas);
  free(trans_ativas);
  free(trans_finalizadas);
  destroi_grafo(G);
  fclose(entrada);


  return 0;
}
