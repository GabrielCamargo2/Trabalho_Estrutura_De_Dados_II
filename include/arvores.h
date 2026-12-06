#ifndef ARVORES_H
#define ARVORES_H

#include "estacionamento.h"

struct No;
struct AVL;

struct No *criarNo(struct veiculo *veiculo);
struct No *rotacaoDireita(struct No *y);
struct No *rotacaoEsquerda(struct No *x);
struct No *inserir_naAVL(struct No *no, struct veiculo *veiculo);
struct No *remover_naAVL(struct No *raiz, int chave);
struct No *minimoAVL(struct No *no);
struct AVL *inicializarAVL(int criterio);

int altura(struct No *n);
int maior(int a, int b);
int fatorBalanceamento(struct No *n);

void atualizarAltura(struct No *n);
void liberarAVL(struct No *raiz);

#endif