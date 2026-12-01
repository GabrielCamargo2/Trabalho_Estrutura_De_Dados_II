#include <stdio.h>
#include "estacionamento.h"
#include "arvores.h"

int main()
  {
  double metros;

  printf("Informe o comprimento da Via: ");
  scanf("%lf", &metros);
  converter_metros(metros);

  printf("Welcome: \n");
  printf("[1] Estacionamento");
  printf("[2] saida de veiculo");
  printf("[3] encerrar programa");
  }