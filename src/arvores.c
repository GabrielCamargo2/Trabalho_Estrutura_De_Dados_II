#include <stdio.h>
#include <stdlib.h>
#include "arvores.h"
#include "estacionamento.h"
struct No{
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

struct No *criarNo(struct veiculo *veiculo, int posicao_no, int tamanho_no)
  {
  if(tamanho_no <= 0 || posicao_no < 0){return(NULL);}

  struct No *novo = (struct No*) malloc(sizeof(struct No));

  if(novo == NULL)
    {
    printf("Erro ao alocar memória.\n");
    return(NULL);
    }

  novo->posicao_no = posicao_no;
  novo->tamanho_no = tamanho_no;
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

int compararNo(int criterio, int tamanho_A, int posicao_A, int tamanho_B, int posicao_B)
  {
  if(criterio == 0)
    {
    if(tamanho_A != tamanho_B) 
      {
      return(tamanho_A < tamanho_B ? -1:1);
      }
    if(posicao_A != posicao_B)
      {
      return(posicao_A < posicao_B ? -1:1);
      }
    return(0);
    }
  if(posicao_A != posicao_B)
    {
    return(posicao_A < posicao_B ? -1:1);
    }
  return(0);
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

struct No *melhor_vaga(struct AVL *vagas, int tamanho_veiculo)
  {
  if(vagas == NULL || vagas->raiz == NULL){return(NULL);}

  struct No *atual = vagas->raiz;
  struct No *melhor_vaga = NULL;

  while(atual != NULL)
    {
    if(atual->tamanho_no >= tamanho_veiculo)
      {
      melhor_vaga = atual;
      atual = atual->esq;
      }
    else
      {
      atual = atual->dir;
      }
    }
  return(melhor_vaga);
  }

struct No *inserir_naAVL(struct No *no, int criterio, struct veiculo *veiculo, int posicao_no, int tamanho_no)
  { 
  if(tamanho_no <= 0 || posicao_no < 0){return(no);}

  if(no == NULL){return(criarNo(veiculo, posicao_no, tamanho_no));}
  
  int comp = compararNo(criterio, tamanho_no, posicao_no, no->tamanho_no, no->posicao_no);

  if(comp < 0)
    {
    no->esq = inserir_naAVL(no->esq, criterio, veiculo, posicao_no, tamanho_no);
    }
  else if(comp > 0)
    {
    no->dir = inserir_naAVL(no->dir, criterio, veiculo, posicao_no, tamanho_no);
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

struct No *remover_naAVL(struct No *no, int criterio, int tamanho_no, int posicao_no)
  {
  if(no == NULL){return(NULL);}

  int comp = compararNo(criterio, tamanho_no, posicao_no, no->tamanho_no, no->posicao_no);

  if(comp < 0){no->esq = remover_naAVL(no->esq, criterio, tamanho_no, posicao_no);}

  else if(comp > 0){no->dir = remover_naAVL(no->dir, criterio, tamanho_no, posicao_no);}

  else
    {
    if(no->esq == NULL || no->dir == NULL)
      {
      struct No *filho = no->esq ? no->esq : no->dir;
      free(no);
      return(filho);
      }

    struct No *suc = minimoAVL(no->dir);
    no->tamanho_no = suc->tamanho_no;
    no->posicao_no = suc->posicao_no;
    no->veiculo = suc->veiculo;
    no->dir = remover_naAVL(no->dir, criterio, suc->tamanho_no, suc->posicao_no);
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

void liberarAVL(struct No *raiz)
  {
  if(raiz == NULL){return;}
  liberarAVL(raiz->esq);
  liberarAVL(raiz->dir);
  free(raiz);
  }

int get_posicaoNo(const struct No *no)
  {
  if(no == NULL){return(0);}
  return(no->posicao_no);
  }

int get_tamanhoNo(const struct No *no)
  {
  if(no == NULL){return(0);}
  return(no->tamanho_no);
  }

struct No *get_raizAVL(const struct AVL *avl)
  {
  if(avl == NULL){return(NULL);}
  return(avl->raiz);
  }

void set_raizAVL(struct AVL *avl, struct veiculo *veiculo, int posicao_no, int tamanho_no)
  {
  if(avl == NULL){return;}
  avl->raiz = inserir_naAVL(avl->raiz, avl->criterio, veiculo, posicao_no, tamanho_no);
  return;
  }

void remover_arvoreAVL(struct AVL *avl, int tamanho_no, int posicao_no)
  {
  if(avl == NULL){return;}
  avl->raiz = remover_naAVL(avl->raiz, avl->criterio, tamanho_no, posicao_no);
  return;
  }

static void imprimir_noAVL(const struct No *no)
  {
  if(no == NULL){return;}

  imprimir_noAVL(no->esq);
  printf("Posicao: %.2f | Tamanho: %.2f\n", converter_centimetros(no->posicao_no), converter_centimetros(no->tamanho_no));
  imprimir_noAVL(no->dir);
  }

void imprimir_arvoreAVL(const struct AVL *avl)
  {
  if(avl == NULL || avl->raiz == NULL)
    {
    printf("Arvore vazia.\n");
    return;
    }
  imprimir_noAVL(avl->raiz);
  }