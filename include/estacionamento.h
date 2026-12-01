#ifndef ESTACIONAMENTO_H 
#define ESTACIONAMENTO_H

struct estacionamento;
struct veiculo;
struct noFila;
struct filaVeiculos;

int converter_metros(int metros);
int enqueue(struct filaVeiculos *sequencia, struct veiculo *veiculo);
int dequeue(struct filaVeiculos *sequencia);

struct filaVeiculos *inicializar_fila();

void list(struct filaVeiculos *sequencia);

#endif