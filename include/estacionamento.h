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
int calcular_tamanhoVia(struct estacionamento *estacionamento);
int estacionar_veiculo(struct estacionamento *via, struct veiculo *veiculo);
int verificar_estacionar(struct estacionamento *via, struct veiculo *veiculo);
int calcular_espaco_livre(const struct estacionamento *estacionamento);
int get_tamanhoVeiculo(const struct veiculo *v);
int get_posicaoVeiculo(const struct veiculo *v);
int get_estadoVeiculo(const struct veiculo *v);

//int remover_veiculo(struct estacionamento *via, int ident);

float converter_centimetros(int centimetros);

struct estacionamento *criarVia(int tamanho_via, int tamanho_hash);
struct veiculo *criar_veiculo(int ident, int tam, int posicao_inicial, int estado);
struct filaVeiculos *inicializar_fila();
struct filaVeiculos *get_fila(const struct estacionamento *via);

void list(struct filaVeiculos *sequencia);
void liberar_fila(struct filaVeiculos *fila);
void imprimir_arvores_via(const struct estacionamento *via);
void liberar_via(struct estacionamento *via);

#endif