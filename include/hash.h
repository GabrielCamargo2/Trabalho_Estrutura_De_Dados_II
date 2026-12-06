#ifndef HASH_H
#define HASH_H

#include <stdio.h>
#include "arvores.h"
#include "estacionamento.h"

struct no_hash;
struct Tabela_Hash;

struct Tabela_Hash *criarTabela(int TABLE_SIZE);
struct veiculo *buscarHash(const struct Tabela_Hash *hash, int ident);

int inserir_Hash(struct Tabela_Hash *hash, struct veiculo *veiculo);
int remover_Hash(struct Tabela_Hash *hash, int ident);
static int hash_indice(int ident, int TABLE_SIZE);

double fator_Carga(const struct Tabela_Hash *hash);

void imprimir_Hash(const struct Tabela_Hash *hash);
void liberar_Hash(struct Tabela_Hash *hash);


#endif