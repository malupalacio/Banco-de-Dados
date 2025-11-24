#include "visao_equivalente.h"

// Função de comparação para qsort de inteiros
// Vetor de IDs em ordem crescente
static int cmp_int(const void *a, const void *b) {
  int x = *(const int*)a;
  int y = *(const int*)b;

  if (x < y) return -1;
  else if (x > y) return 1;
  else return 0; // x == y
}

// Função de comparação para qsort de operações
// Ordena as operações por ordem cronológica
static int cmp_op(const void *a, const void *b) {
  operacao_t *o1 = *(operacao_t**)a;
  operacao_t *o2 = *(operacao_t**)b;

  if (o1->tempo < o2->tempo) return -1; // o1 antes de o2
  else if (o1->tempo > o2->tempo) return 1; // o1 depois de o2
  else return 0; // o1 e o2 no mesmo tempo
}

// Verifica se a permutação única de transações satisfaça as condições de visão equivalente
// 1) Condição de read‐from: se uma transação le de outra, a que lê deve vir depois da que escreve
// 2) Condição de última escrita: se uma transação escreve um atributo, nenhuma outra transação pode escrever depois dela
static bool test_perm(int *perm, int n_trans, int n_ops, operacao_t **ops, int *read_from, int *read_idx, int n_reads, int writer_last[256], int writer_count[256], int **writer_set) {
  // 1) Condição de read‐from
  for (int r = 0; r < n_reads; ++r) {
    int i = read_idx[r];
    operacao_t *ro = ops[i]; // operação de leitura
    int read = transacao_op(*ro); // transação que le
    int write = read_from[i]; // transação que escreve
    int pos_r = -1, pos_w = -1; // posições na permutação

    // Encontra as posições das transações na permutação
    for (int k = 0; k < n_trans; ++k) {
      if (perm[k] == read) pos_r = k;
      if (perm[k] == write) pos_w = k;
    }

    // Se não encontrou a transação que escreve, é inválido
    if (write != 0) {
      if (!(pos_w < pos_r)) return false; // a transação que lê deve vir depois da que escreve
    } else {
      // Se não há transação que escreve, verifica se há escritores
      unsigned char a = (unsigned char)ro->atributo;

      // Se não há escritores, é válido
      for (int w = 0; w < writer_count[a]; ++w) {
        int tx2 = writer_set[a][w]; 
        int pos2 = -1;

        // Encontra a posição da transação que escreve
        for (int k = 0; k < n_trans; ++k) {
          if (perm[k] == tx2) { 
            pos2 = k; 
            break; 
          } 
        }
        if (pos2 < pos_r) return false; // a transação que le deve vir depois de qualquer transação que escreve
      }
    }
  }

  // 2) Condição de última escrita
  for (int a = 0; a < 256; ++a) {
    int tx_f = writer_last[a]; // Id da última transação que escreveu o atributo 'a'
    if (tx_f == 0) continue;
    int pos_f = -1;

    // Encontra a posição da última transação que escreveu o atributo 'a'
    for (int k = 0; k < n_trans; ++k) {
      if (perm[k] == tx_f) { 
        pos_f = k; 
        break; 
      }
    }

    // faz a parte de última escrita
    for (int w = 0; w < writer_count[a]; ++w) {
      int tx2 = writer_set[a][w]; // transação que escreve o atributo 'a'
      int pos2 = -1;

      // Se a transação que escreve é a mesma da última escrita, pula
      for (int k = 0; k < n_trans; ++k)
        if (perm[k] == tx2) { 
          pos2 = k; 
          break; 
        }
      // Se a transação que escreve não é a última, verifica se vem depois
      if (pos2 > pos_f) return false;
    }
  }

  return true;
}

// Função recursiva para gerar permutações de transações
static bool permuta(int *perm, bool *used, int pos_perm, int n_trans, int *trans_ids, int n_ops, operacao_t **ops, int *read_from, int *read_idx, int n_reads, int writer_last[256], int writer_count[256], int **writer_set) {
    
  // Caso base: se já preenchemos todas as posições da permutação
  if (pos_perm == n_trans) {
    return test_perm(perm, n_trans, n_ops, ops, read_from, read_idx, n_reads, writer_last, writer_count, writer_set); // testa a permutação
  }

  // Tenta colocar cada transação na posição atual da permutação
  // e chama recursivamente para a próxima posição
  for (int i = 0; i < n_trans; ++i) {
    if (!used[i]) {
      used[i] = true; // marca a transação como usada
      perm[pos_perm] = trans_ids[i];

      if (permuta(perm, used, pos_perm+1, n_trans, trans_ids, n_ops, ops, read_from, read_idx, n_reads, writer_last, writer_count, writer_set)) 
        return true; // se a permutação for válida, retorna true
      used[i] = false; // desfaz a marcação para tentar outra transação
    }
  }

  return false;
}

int coleta_ids_transacoes(lista transacoes, int *trans_ids) {
  int idx = 0;
  for (no nv = primeiro_no(transacoes); nv; nv = proximo(nv)) {
    vertice v = conteudo(nv);
    lista ops = operacoes(v);

    // Verifica se tem alguma operação de leitura ou escrita
    for (no no_op = primeiro_no(ops); no_op; no_op = proximo(no_op)) {
      operacao_t *op = conteudo(no_op);
      if (op->operacao == 'R' || op->operacao == 'W') {
        trans_ids[idx++] = vertice_transacao(v);
        break; // só adiciona uma vez
      }
    }
  }
  return idx; // retorna a quantidade de transações realmente adicionadas
}

// Coleta todas as operações de leitura e escrita (ignora commits)
// Retorna o número total de operações coletadas
int coleta_operacoes_rw(lista transacoes, operacao_t ***ops_out) {
  int total_ops = 0;

  for (no nv = primeiro_no(transacoes); nv; nv = proximo(nv)) { // para cada vertice v
    lista lop = operacoes(conteudo(nv));
    for (no opn = primeiro_no(lop); opn; opn = proximo(opn)) { // para cada operação o em v
      operacao_t *op = conteudo(opn);
      if (op->operacao == 'R' || op->operacao == 'W') 
        total_ops++;
    }
  }

  // Aloca vetor para armazenar ponteiros para as operações
  operacao_t **ops = malloc(total_ops * sizeof(operacao_t*));
  
  int idx = 0;
  for (no nv = primeiro_no(transacoes); nv; nv = proximo(nv)) {
    lista lop = operacoes(conteudo(nv));
    for (no opn = primeiro_no(lop); opn; opn = proximo(opn)) {
      operacao_t *op = conteudo(opn);
      if (op->operacao == 'R' || op->operacao == 'W')
        ops[idx++] = op;
    }
  }

  *ops_out = ops;
  return total_ops;
}

// Preenche estruturas auxiliares para análise de equivalência por visão
void preenche_estruturas_visao(operacao_t **ops, int total_ops, int n_trans, int *read_from, int *read_idx, int *n_reads, int *writer_last, int **writer_set, int *writer_count) {
  
  for (int i = 0; i < total_ops; ++i) {
    operacao_t *o = ops[i]; // operação atual
    unsigned char a = (unsigned char) atributo_op(*o); // atributo da operação

    // Verifica se essa transação já escreveu no atributo antes
    if (tipo_op(*o) == 'W') {
      bool seen = false; 
      // Se for uma operação de escrita, atualiza o último escritor
      for (int w = 0; w < writer_count[a]; ++w) {
        if (writer_set[a][w] == transacao_op(*o)) {
          seen = true;
          break;
        }
      }

      // Se ainda não foi registrada, adiciona essa transação ao conjunto de escritores
      if (!seen)
        writer_set[a][writer_count[a]++] = transacao_op(*o);

      // Atualiza o último escritor conhecido para esse atributo
      writer_last[a] = transacao_op(*o);
    } else {
      // Se for uma operação de leitura, verifica se já vimos uma escrita desse atributo
      int src = 0; // se ninguém escreveu antes, assume 0 (leitura inicial)

      // Se já vimos uma escrita desse atributo, pega a transação que escreveu (busca retrospectiva)
      for (int j = i - 1; j >= 0; --j) {
        if (tipo_op(*ops[j]) == 'W' && (unsigned char)atributo_op(*ops[j]) == a) {
          src = transacao_op(*ops[j]);
          break;
        }
      }

      // Registra de quem a leitura recebeu valor
      read_from[i] = src;

      // Guarda o índice dessa leitura no vetor ops[]
      read_idx[(*n_reads)++] = i;
    }
  }
}

int verifica_visao(lista transacoes) {

  // Etapa 1: Coleta dos IDs das transações
  int *trans_ids = malloc(tamanho(transacoes) * sizeof(int));
  int n_trans = coleta_ids_transacoes(transacoes, trans_ids);

  if (n_trans <= 1) {
    free(trans_ids);
    return 1; // se só há uma transação, é SV
  }
  

  qsort(trans_ids, n_trans, sizeof(int), cmp_int); // ordena os IDs coletados

  // Etapa 2: Coleta das operações de leitura/escrita
  operacao_t **ops;
  int total_ops = coleta_operacoes_rw(transacoes, &ops);
  qsort(ops, total_ops, sizeof(operacao_t*), cmp_op);  // ordena as operações coletadas por ordem cronológica

  // Etapa 3: Inicialização das estruturas auxiliares para verificar as condições para read-from e escitores por atributo
  int *read_from = malloc(total_ops * sizeof(int));     // De quem a leitura i recebeu valor
  int *read_idx = malloc(total_ops * sizeof(int));      // Onde está a leitura i dentro do vetor ops[]
  int n_reads = 0;                                      // Total de leituras
  int writer_last[256] = {0};                           // Quem foi o último a escrever no atributo a
  int writer_count[256] = {0};                          // Quantos escreveram em a no total
  int **writer_set = malloc(256 * sizeof(int*));        // Conjunto de escritores por atributo
  for (int i = 0; i < 256; ++i)
    writer_set[i] = malloc(n_trans * sizeof(int));      // Aloca espaço para transações que escreveram em a


  // Etapa 4: Preencher estruturas com base nas operações ordenadas 
  preenche_estruturas_visao(ops, total_ops, n_trans, read_from, read_idx, &n_reads, writer_last, writer_set, writer_count);

 // Ordena os escritores por atributo
 int *perm = malloc(n_trans * sizeof(int)); // vetor de permutação de transações
 bool *used = calloc(n_trans, sizeof(bool)); // vetor de controle de transações usadas
 bool sv = permuta(perm, used, 0, n_trans, trans_ids, total_ops, ops, read_from, read_idx, n_reads, writer_last, writer_count, writer_set); // chama a função de permutação

  // Limpeza
  free(trans_ids);
  free(ops);
  free(read_from);
  free(read_idx);
  free(perm);
  free(used);
  for (int a=0; a<256; ++a)
    free(writer_set[a]);
  free(writer_set);

  if (sv == 1)
    return 1; // se a permutação é válida, retorna 1 (SV)
  else 
    return 0; // se a permutação não é válida, retorna 0 (NV)} 

}

  

