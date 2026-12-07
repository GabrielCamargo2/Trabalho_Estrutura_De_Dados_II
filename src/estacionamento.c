#include <stdio.h>
#include <stdlib.h>
#include "estacionamento.h"
#include "arvores.h"
#include "hash.h"

struct veiculo
  {
  int ident;
  int tamanho;
  int posicao_inicial;
  int estado;
  };

struct estacionamento
  {
  struct filaVeiculos *fila;
  struct veiculo *veiculo;
  struct AVL *vaga;
  struct AVL *resto;
  struct Tabela_Hash *hash;
  int tamanho_via; 
  int tamanho_ocupado;
  };

struct noFila
  {
  struct veiculo *veiculo;
  struct noFila *proximo;
  };

struct filaVeiculos
  {
  struct noFila *inicio;
  struct noFila *fim;
  int tamanho;
  };

struct estacionamento *criarVia(int tamanho_via, int tamanho_hash)
  { 
  int error = 0;
  struct estacionamento *via = (struct estacionamento*)malloc(sizeof(struct estacionamento));
  if(via == NULL)
    {
    printf("Erro ao alocar memória.\n");
    return(NULL);
    }

  if((via->fila = inicializar_fila()) == NULL){error = 1;}
  via->veiculo = NULL;
  if((via->vaga = inicializarAVL(0)) == NULL){error = 1;}
  if((via->resto = inicializarAVL(1)) == NULL){error = 1;}
  if((via->hash = criarTabela(tamanho_hash)) == NULL){error = 1;}
  via->tamanho_via = tamanho_via;
  via->tamanho_ocupado = 0;

  if(error != 0)
    {
    liberar_fila(via->fila);
    free(via->vaga);
    free(via->resto);
    liberar_Hash(via->hash);
    free(via);
    return(NULL);
    }

  set_raizAVL(via->vaga, NULL, 0, tamanho_via);
  set_raizAVL(via->resto, NULL, 0, tamanho_via);
  return(via);
  }

struct veiculo *criar_veiculo(int ident, int tam, int posicao_inicial, int estado)
  {
  struct veiculo *novo_veiculo = (struct veiculo*)malloc(sizeof(struct veiculo));

  if(novo_veiculo == NULL)
    {
    printf("Erro ao alocar memória.\n");
    return(NULL);
    }
  novo_veiculo->ident = ident;
  novo_veiculo->tamanho = tam;
  novo_veiculo->posicao_inicial = posicao_inicial;
  novo_veiculo->estado = estado;
  
  return(novo_veiculo);
  }

int get_identVeiculo(const struct veiculo *v)
  {
  if(v == NULL){return(0);}
  return(v->ident);
  }

int estacionar_veiculo(struct estacionamento *via, struct veiculo *veiculo)
  {
  if(via == NULL || veiculo == NULL){return(-1);}

  if(verificar_estacionar(via, veiculo) != 1)
    {
    return(0);
    }

  struct No *vaga = melhor_vaga(via->vaga, veiculo->tamanho);

  if(vaga != NULL)
    {
    int posicao_vaga = get_posicaoNo(vaga);
    int tamanho_vaga = get_tamanhoNo(vaga);
    int resto = tamanho_vaga - veiculo->tamanho;

    veiculo->posicao_inicial = posicao_vaga;
    veiculo->estado = 1;

    remover_arvoreAVL(via->vaga,tamanho_vaga, posicao_vaga);

    set_raizAVL(via->resto, veiculo, veiculo->posicao_inicial, veiculo->tamanho);

    if(resto > 0)
      {
      int posicao_resto = veiculo->posicao_inicial + veiculo->tamanho;
      set_raizAVL(via->vaga, NULL, posicao_resto, resto);
      set_raizAVL(via->resto, NULL, posicao_resto, resto);
      }

    if(inserir_Hash(via->hash, veiculo) != 1)
      {
      printf("Erro ao registrar o veiculo %d na tabela Hash.\n", veiculo->ident);
      return(0);
      }
    via->tamanho_ocupado += veiculo->tamanho;
    printf("Veiculo ID %d estacionado na posição %.2f.\n", veiculo->ident, converter_centimetros(veiculo->posicao_inicial));
    return(1);
    }
  else
    {
    veiculo->estado = 0;
    if(enqueue(via->fila, veiculo) != 1)
      {
      printf("Erro ao colocar o veiculo %d na fila.\n", veiculo->ident);
      return(0);
      }
    if(inserir_Hash(via->hash, veiculo) != 1)
      {
      printf("Erro ao registrar o veiculo %d na tabela Hash.\n", veiculo->ident);
      return(0);
      }
    printf("Sem vaga disponível, veiculo %d colocado na fila.\n", veiculo->ident);
    return(1);
    }
  }

int verificar_estacionar(struct estacionamento *via, struct veiculo *veiculo)
  {
  if(buscarHash(via->hash, veiculo->ident) != NULL)
    {
    printf("Já existe um veiculo com o ID %d\n", veiculo->ident);
    return(0);
    }
  if(via->tamanho_via < veiculo->tamanho)
    {
    printf("Não é possivel estacionar esse veiculo.\n");
    return(0);
    }
  return(1);
  }

//Funções de Fila

struct filaVeiculos *inicializar_fila()
  {
  struct filaVeiculos *nova_fila = (struct filaVeiculos*)malloc(sizeof(struct filaVeiculos));
  if(nova_fila == NULL)
    {
    printf("Falha ao alocar memória.\n");
    return(NULL);
    }
  nova_fila->inicio = NULL;
  nova_fila->fim = NULL;
  nova_fila->tamanho = 0;

  return(nova_fila);
  }

int enqueue(struct filaVeiculos *sequencia, struct veiculo *veiculo) //inserir na fila
  {
  if(sequencia == NULL || veiculo == NULL){return(0);}
  
  struct noFila *novo_veiculo = (struct noFila*)malloc(sizeof(struct noFila));

  if(novo_veiculo == NULL)
    {
    printf("Erro ao alocar memória.\n");
    return(0);
    }
  novo_veiculo->veiculo = veiculo;
  novo_veiculo->proximo = NULL;

  if(sequencia->fim == NULL)
    {
    sequencia->inicio = novo_veiculo;
    sequencia->fim = novo_veiculo;
    }
  else
    {
    sequencia->fim->proximo = novo_veiculo;
    sequencia->fim = novo_veiculo;
    }

  sequencia->tamanho++;
  return(1);
  }

int dequeue(struct filaVeiculos *sequencia)
  {
  if(sequencia == NULL || sequencia->inicio == NULL || sequencia->tamanho == 0){return(0);}
  
  struct noFila *antigo_elemento;

  antigo_elemento = sequencia->inicio;
  sequencia->inicio = sequencia->inicio->proximo;

  if(sequencia->inicio == NULL){sequencia->fim = NULL;}

  free(antigo_elemento->veiculo);
  free(antigo_elemento);
  sequencia->tamanho--;
  return(1);
  }

void liberar_fila(struct filaVeiculos *fila) 
  {
  if (fila == NULL){return;}

  struct noFila *atual = fila->inicio;
  while (atual != NULL) 
    {
    struct noFila *proximo = atual->proximo;
    free(atual);
    atual = proximo;
    }
  free(fila);
  }

void list(struct filaVeiculos *sequencia)
  {
  if(sequencia == NULL || sequencia->inicio == NULL){printf("Fila vazia.\n"); return;}

  struct noFila *atual;
  atual = sequencia->inicio;

  for(int i = 0; i < sequencia->tamanho; i++)
    {
    printf("Veiculo ID: %d\n", atual->veiculo->ident);
    atual = atual->proximo;
    }
  return;
  }

// Funções diversas da via
int converter_metros(double metros)
  {
  int centimetros = (metros * 100) + 0.5;
  return(centimetros); 
  }

float converter_centimetros(int centimetros)
  {
  float metros = (float)centimetros / 100.0;
  return(metros);
  }

int calcular_tamanhoVia(struct estacionamento *estacionamento)
  {
  if(estacionamento == NULL){return(0);}
  return(estacionamento->tamanho_ocupado);
  }

int calcular_espaco_livre(const struct estacionamento *estacionamento)
  {
  if(estacionamento == NULL){return(0);}
  int livre = estacionamento->tamanho_via - estacionamento->tamanho_ocupado;
  return(livre > 0 ? livre : 0);
  }  

struct Tabela_Hash *get_hash(const struct estacionamento *via)
  {
  if(via == NULL){return(NULL);}
  return(via->hash);
  }

struct filaVeiculos *get_fila(const struct estacionamento *via)
  {
  if(via == NULL){return(NULL);}
  return(via->fila);
  }

void imprimir_arvores_via(const struct estacionamento *via)
  {
  if(via == NULL)
    {
    printf("Arvore vazia.\n");
    return;
    }
  printf("\n=== Arvore AVL de Vagas (criterio: tamanho) ===\n");
  imprimir_arvoreAVL(via->vaga);

  printf("\n=== Arvore AVL de Resto (criterio: posicao) ===\n");
  imprimir_arvoreAVL(via->resto);
  }

int get_tamanhoVeiculo(const struct veiculo *v)
  {
  if(v == NULL){return(0);}
  return(v->tamanho);
  }

int get_posicaoVeiculo(const struct veiculo *v)
  {
  if(v == NULL){return(0);}
  return(v->posicao_inicial);
  }

int get_estadoVeiculo(const struct veiculo *v)
  {
  if(v == NULL){return(-1);}
  return(v->estado);
  }

void liberar_via(struct estacionamento *via)
  {
  if(via == NULL){return;}

  liberar_Hash(via->hash);
  liberar_fila(via->fila);

  if(via->vaga != NULL)
    {
    liberarAVL(get_raizAVL(via->vaga));
    free(via->vaga);
    }
  if(via->resto != NULL)
    {
    liberarAVL(get_raizAVL(via->resto));
    free(via->resto);
    }
  free(via);
  }

/*int remover_veiculo(struct estacionamento *via, int ident)
  {
  if(via == NULL || ident < 0){return(0);}

  struct veiculo *veiculo = buscarHash(via->hash, ident);
  if(veiculo == NULL)
    {
    printf("Veiculo ID %d nao encontrado.\n", ident);
    return(0);
    }
  if(veiculo->estado == 1)
    {
    int tamanho = veiculo->tamanho;
    int posicao = veiculo->posicao_inicial;

    remover_arvoreAVL(via->resto, tamanho, posicao);
    set_raizAVL(via->vaga, NULL, posicao, tamanho);
    set_raizAVL(via->resto, NULL, posicao, tamanho);
    
    via->tamanho_ocupado -= tamanho;
    if(via->tamanho_ocupado < 0){via->tamanho_ocupado = 0;}
    
    if(remover_Hash(via->hash, ident) != 1)
      {
      printf("Erro ao remover o veiculo ID %d da tabela Hash.\n", ident);
      return(0);
      }
    printf("Veiculo ID %d removido da via.\n", ident);
    return(1);
    }
  else
    {
    printf("Veiculo ID %d nao esta estacionado.\n", ident);
    return(0);
    }
  }
*/