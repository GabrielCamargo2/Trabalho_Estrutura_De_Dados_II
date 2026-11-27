#ifndef ARVORES_H
#define ARVORES_H

struct No;

struct No *criarNo(int chave);

int altura(struct No *n);
int maior(int a, int b);
int fatorBalanceamento(struct No *n);

void atualizarAltura(struct No *n);


#endif