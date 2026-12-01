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
    return(0);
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
  struct noFila *antigo_elemento;
  if(sequencia->tamanho == 0){return(0);}
  
  antigo_elemento = sequencia->inicio;
  sequencia->inicio = sequencia->inicio->proximo;
  free(antigo_elemento->veiculo);
  free(antigo_elemento);
  sequencia->tamanho--;
  return(0);
  }

void list(struct filaVeiculos *sequencia)
  {
  struct noFila *atual;
  atual = sequencia->inicio;

  for(int i = 0; i<sequencia->tamanho; i++)
    {
    printf("Veiculo: %d", atual->veiculo->ident);
    atual = atual->proximo;
    }
  }

int converter_metros(int centimetros)
  {
  centimetros = (centimetros * 100) + 50;
  return(centimetros); 
  }

