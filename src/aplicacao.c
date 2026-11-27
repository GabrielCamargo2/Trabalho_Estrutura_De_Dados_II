#include <stdio.h>
#include <stdlib.h>
#include "estacionamento.h"
#include "arvores.h"

struct veiculo
  {
  int ident;
  int m;
  } veiculo;

struct estacionamento
  {
  int tamanho_vias;
  struct veiculo *veiculo;
  } estacionamento;

struct No{
  int chave;
  struct No *esq;
  struct No *dir;
  int altura;
} No;

struct No *criarNo(int chave)
  {
  struct No *novo = (struct No*) malloc(sizeof(struct No));
  if(novo == NULL)
    {
    printf("Erro ao alocar memória.");
    return(0);
    }
  novo -> chave = chave;
  novo -> esq = NULL;
  novo -> dir = NULL;
  novo -> altura = 0; 
  
  return(novo);
  }

int altura(struct No *n)
  {
  if(n == NULL){return(1);}
  return(n->altura);
  }

int maior(int a, int b)
  {
  return(a > b) ? a:b;
  }

void atualizarAltura(struct No *n)
  {
  if(n == NULL){return;}
  n -> altura = 1 + maior(altura(n->esq), altura(n->dir));
  }

int fatorBalanceamento(struct No *n)
  {
  if(n == NULL){return(0);}
  return(altura(n->esq) - altura(n->dir));
  }


