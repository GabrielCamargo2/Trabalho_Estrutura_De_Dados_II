#ifndef ESTACIONAMENTO_H 
#define ESTACIONAMENTO_H

struct estacionamento;
struct veiculo;
struct noFila;
struct filaVeiculos;

int converter_metros(double metros);
int enqueue(struct filaVeiculos *sequencia, struct veiculo *veiculo);
int dequeue(struct filaVeiculos *sequencia);
int get_identVeiculo(const struct veiculo *v);
int calcular_vagaVeiculo(struct estacionamento *estacionamento, struct veiculo *veiculo);

struct estacionamento *criarVia(int tamanho_vias, int estado, int ident, struct veiculo *veiculo);
struct veiculo *criar_veiculo(int ident, int tam, int posicao_inicial, int estado);
struct filaVeiculos *inicializar_fila();

void list(struct filaVeiculos *sequencia);

#endif