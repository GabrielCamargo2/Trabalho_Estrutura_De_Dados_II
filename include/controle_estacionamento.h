#ifndef CONTROLE_ESTACIONAMENTO
#define CONTROLE_ESTACIONAMENTO

#include "estacionamento.h"
#include "hash.h"

int estacionar_veiculo(struct estacionamento *via, int id, int tamanho_veiculo);
int get_tamanhoVia(const struct estacionamento *via);
int get_tamanhoVeiculo(const struct veiculo *veiculo);

struct veiculo *get_veiculo(const struct veiculo *veiculo);
struct Tabela_Hash *get_hash(const struct estacionamento *via);
struct No *buscar_vaga(struct No *raiz, int tamanho_veiculo);

#endif