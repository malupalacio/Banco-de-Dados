
 #ifndef _GRAFO_
 #define _GRAFO_

 #include "lista.h"
 #include <stdio.h>
 #include <stdlib.h>
 #include <string.h>
 #include <limits.h> // INT_MAX
 
// flags para vertice->estado (usado em algoritmos de busca)
#define ABERTO 1        // Em processamento (DFS em andamento)
#define PROCESSADO 2    // Visitado completamente
 
 typedef struct t_vertice *vertice;
 typedef struct t_aresta *aresta;
 typedef struct t_grafo *grafo;

 typedef struct t_vertice {
   int id; 
   int transacao;
   int estado;
   lista fronteira_entrada;
   lista fronteira_saida;
   lista operacoes;
 } t_vertice;
 
 typedef struct t_aresta {
   int id;
   vertice u, v;     // direcionada de u para v
 } t_aresta;
 
 typedef struct t_grafo {
   int id;
   lista vertices;
   lista arestas;
 } t_grafo ;
 
 typedef struct operacao_t{
  int tempo;
  int transacao;
  char operacao;
  char atributo;
  } operacao_t;
  
    
  //---------------------------------------------------------
  // getters operacoes:
  int tempo_op(operacao_t op);
  int transacao_op(operacao_t op);
  char tipo_op(operacao_t op);
  char atributo_op(operacao_t op);
  lista operacoes(vertice v);

 //---------------------------------------------------------
 // getters vertice:
 
 int vertice_id(vertice v);
 int estado(vertice v);
 lista fronteira_entrada(vertice v);
 lista fronteira_saida(vertice v);
 int aresta_id(aresta e);
 vertice vertice_u(aresta e);
 vertice vertice_v(aresta e);
 int grafo_id(grafo G);
 lista vertices(grafo G);
 lista arestas(grafo G);
 int vertice_transacao(vertice v);

 //---------------------------------------------------------
 // funcoes para construcao/desconstrucao do grafo:
 
 // cria grafo vazio e o retorna
 grafo cria_grafo();
 
 // destroi grafo G (desaloca toda a memoria)
 void destroi_grafo(grafo G);
 
 // cria novo vertice com id <id> e transacao <transacao> e adiciona ao grafo G
 void adiciona_vertice(int id_vert, int transacao, grafo G);
 
 // adiciona uma operacao na lista de operacoes de cada vertice
 void adiciona_operacao(vertice v, operacao_t op);

 // remove vertice com id <id> do grafo G e o destroi
 void remove_vertice(int id, grafo G);
 
 // cria aresta com id <id> incidente a vertices com ids
 // <u_id> e <v_id> e adiciona ao grafo G
 void adiciona_aresta(int id, int u_id, int v_id, grafo G);
 
 // remove aresta com id <id> do grafo G e a destroi
 void remove_aresta(int id, grafo G);
 
 //---------------------------------------------------------
 // funcoes para operacoes com o grafo pronto:
 
 // calcula e devolve os graus do vertice v
 int grau_entrada(vertice v);
 int grau_saida(vertice v);
 
 // imprime o grafo G
 void imprime_grafo(grafo G);
 
 // imprime o vertice v
 void imprime_vertice(vertice v);
 
 // imprime a aresta e
 void imprime_aresta(aresta e);


 #endif

 