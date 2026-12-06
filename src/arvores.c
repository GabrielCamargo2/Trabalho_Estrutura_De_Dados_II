#include <stdio.h>
#include <stdlib.h>
#include "arvores.h"
#include "estacionamento.h"
#include "controle_estacionamento.h"
struct No{
  int chave;
  struct veiculo *veiculo;
  struct No *esq;
  struct No *dir;
  int tamanho_no;
  int posicao_no;
  int altura;
};

struct AVL
  {
  struct No *raiz;
  int criterio;
  };

struct AVL *inicializarAVL(int criterio)
  {
  struct AVL *avl = (struct AVL*)malloc(sizeof(struct AVL));
  if(avl == NULL)
    {
    printf("Erro ao alocar memória.\n");
    return(NULL);
    }
  avl->raiz = NULL;
  avl->criterio = criterio;
  return(avl);
  }

struct No *criarNo(struct veiculo *veiculo)
  {
  if(veiculo == NULL){return(NULL);}

  struct No *novo = (struct No*) malloc(sizeof(struct No));
  if(novo == NULL)
    {
    printf("Erro ao alocar memória.");
    return(NULL);
    }
  novo->chave = get_identVeiculo(veiculo);
  novo->veiculo = veiculo;
  novo->esq = NULL;
  novo->dir = NULL;
  novo->altura = 0; 
  
  return(novo);
  }

int altura(struct No *n)
  {
  if(n == NULL){return(-1);}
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
  return;
  }

int fatorBalanceamento(struct No *n)
  {
  if(n == NULL){return(0);}
  return(altura(n->esq) - altura(n->dir));
  }

struct No *rotacaoDireita(struct No *y)
  {
  struct No *x = y->esq;
  struct No *T2 = x->dir;

  x->dir = y;
  y->esq = T2;

  atualizarAltura(y);
  atualizarAltura(x);

  return(x);
  }

struct No *rotacaoEsquerda(struct No *x)
  {
  struct No *y = x->dir;
  struct No *T2 = y->esq;

  y->esq = x;
  x->dir = T2;

  atualizarAltura(x);
  atualizarAltura(y);

  return(y);
  }

struct No *minimoAVL(struct No *no)
  {
  if(no == NULL){return(NULL);}

  struct No *atual = no;
  while(atual->esq != NULL)
    {
    atual = atual->esq;
    }
  return(atual);
  }

struct No *inserir_naAVL(struct No *no, struct veiculo *veiculo)
  { 
  if(veiculo == NULL){return(no);}

  if(no == NULL){return(criarNo(veiculo));}
  
  int chave = get_identVeiculo(veiculo);
  if(chave < no->chave)
    {
    no->esq = inserir_naAVL(no->esq, veiculo);
    }
  else if(chave > no->chave)
    {
    no->dir = inserir_naAVL(no->dir, veiculo);
    }
  else
    {
    return(no);
    }

  atualizarAltura(no);

  int fb = fatorBalanceamento(no);

  //Caso LL
  if(fb > 1 && fatorBalanceamento(no->esq) >= 0){return rotacaoDireita(no);}

  //Caso RR
  if(fb < -1 && fatorBalanceamento(no->dir) <= 0){return rotacaoEsquerda(no);}

  //Caso LR
  if(fb > 1 && fatorBalanceamento(no->esq) < 0)
    {
    no->esq = rotacaoEsquerda(no->esq);
    return(rotacaoDireita(no));
    }
    
  //Caso RL
  if(fb < -1 && fatorBalanceamento(no->dir) > 0)
    {
    no->dir = rotacaoDireita(no->dir);
    return(rotacaoEsquerda(no));
    }
  return(no);
  }

struct No *remover_naAVL(struct No *raiz, int chave)
  {
  if(raiz == NULL){return(NULL);}

  if(chave < raiz->chave){raiz->esq = remover_naAVL(raiz->esq, chave);}

  else if(chave > raiz->chave){raiz->dir = remover_naAVL(raiz->dir, chave);}

  else
    {
    if(raiz->esq == NULL || raiz->dir == NULL)
      {
      struct No *filho = raiz->esq ? raiz->esq : raiz->dir;
      free(raiz);
      return(filho);
      }
    struct No *suc = minimoAVL(raiz->dir);
    raiz->chave = suc->chave;
    raiz->veiculo = suc->veiculo;
    raiz->dir = remover_naAVL(raiz->dir, suc->chave);
    }

  atualizarAltura(raiz);

  int fb = fatorBalanceamento(raiz);

  //Caso LL
  if(fb > 1 && fatorBalanceamento(raiz->esq) >= 0){return rotacaoDireita(raiz);}

  //Caso RR
  if(fb < -1 && fatorBalanceamento(raiz->dir) <= 0){return rotacaoEsquerda(raiz);}

  //Caso LR
  if(fb > 1 && fatorBalanceamento(raiz->esq) < 0)
    {
    raiz->esq = rotacaoEsquerda(raiz->esq);
    return(rotacaoDireita(raiz));
    }
    
  //Caso RL
  if(fb < -1 && fatorBalanceamento(raiz->dir) > 0)
    {
    raiz->dir = rotacaoDireita(raiz->dir);
    return(rotacaoEsquerda(raiz));
    }
    
  return(raiz);
  }

void liberarAVL(struct No *raiz)
  {
  if(raiz == NULL){return;}
  liberarAVL(raiz->esq);
  liberarAVL(raiz->dir);
  free(raiz);
  }