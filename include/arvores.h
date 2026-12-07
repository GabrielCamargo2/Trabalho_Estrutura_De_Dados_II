#ifndef ARVORES_H
#define ARVORES_H

#include "estacionamento.h"

struct No;
struct AVL;

struct AVL *inicializarAVL(int criterio);
struct No *criarNo(struct veiculo *veiculo, int posicao_no, int tamanho_no);
struct No *rotacaoDireita(struct No *y);
struct No *rotacaoEsquerda(struct No *x);
struct No *inserir_naAVL(struct No *no, int criterio,  struct veiculo *veiculo, int posicao_no, int tamanho_no);
struct No *remover_naAVL(struct No *no, int criterio, int tamanho_no, int posicao_no);
struct No *minimoAVL(struct No *no);
struct No *melhor_vaga(struct AVL *vagas, int tamanho_veiculo);
struct No *get_raizAVL(const struct AVL *avl);

int altura(struct No *n);
int maior(int a, int b);
int fatorBalanceamento(struct No *n);
int compararNo(int criterio, int tamanho_A, int posicao_A, int tamanho_B, int posicao_B);
int get_posicaoNo(const struct No *no);
int get_tamanhoNo(const struct No *no);

void atualizarAltura(struct No *n);
void liberarAVL(struct No *raiz);
void set_raizAVL(struct AVL *avl, struct veiculo *veiculo, int posicao_no, int tamanho_no);
void remover_arvoreAVL(struct AVL *avl, int tamanho_no, int posicao_no);
void imprimir_arvoreAVL(const struct AVL *avl);
#endif