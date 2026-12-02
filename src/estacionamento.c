#include <stdio.h>
#include <stdlib.h>
#include "estacionamento.h"

struct veiculo
  {
  int ident;
  int tamanho;
  int posicao_inicial;
  int estado;
  };

struct estacionamento
  {
  int posicao_inicial;
  int tamanho_vias;
  int estado;
  int ident;
  struct veiculo *veiculo;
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

struct estacionamento *criarVia(int tamanho_vias, int estado, int ident, struct veiculo *veiculo)
  {
  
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

void list(struct filaVeiculos *sequencia)
  {
  if(sequencia == NULL || sequencia->inicio == NULL){return;}

  struct noFila *atual;
  atual = sequencia->inicio;

  for(int i = 0; i < sequencia->tamanho; i++)
    {
    printf("Veiculo: %d\n", atual->veiculo->ident);
    atual = atual->proximo;
    }
  return;
  }

int converter_metros(double metros)
  {
  int centimetros = (metros * 100) + 50;
  return(centimetros); 
  }

int get_identVeiculo(const struct veiculo *v)
  {
  if(v == NULL){return(0);}
  return(v->ident);
  }

int calcular_tamanhoVia(struct estacionamento *estacionamento, struct veiculo *veiculo)
  {
  if(veiculo == NULL){return(NULL);}

  estacionamento->tamanho_vias = (estacionamento->tamanho_vias - veiculo->tamanho);
  return(estacionamento->tamanho_vias);
  }