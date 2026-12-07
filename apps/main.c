#include <stdio.h>
#include <stdlib.h>
#include "estacionamento.h"
#include "arvores.h"
#include "hash.h"

int main(void)
  {
  double metros_via = 0.0;
  int tamanho_hash = 7;
  int opcao = -1;

  printf("Informe o comprimento da via em metros: ");
  if(scanf("%lf", &metros_via) != 1 || metros_via <= 0.0)
    {
    printf("Tamanho de via invalido.\n");
    return(1);
    }

  printf("Informe o tamanho da tabela hash (numero primo recomendado, ex.: 7): ");
  if(scanf("%d", &tamanho_hash) != 1 || tamanho_hash <= 0)
    {
    tamanho_hash = 7;
    }

  int tam_via_cm = converter_metros(metros_via);
  struct estacionamento *via = criarVia(tam_via_cm, tamanho_hash);
  if(via == NULL)
    {
    printf("Falha ao criar a via.\n");
    return(1);
    }

  while(opcao != 0)
    {
    printf("\n--- MENU ---\n");
    printf("1 - Estacionar veiculo\n");
    printf("2 - Imprimir tabela hash\n");
    printf("3 - Imprimir fila\n");
    printf("4 - Remover veiculo da fila\n");
    printf("5 - Imprimir arvores AVL\n");
    printf("6 - Tamanho/ocupacao da via\n");
    printf("7 - Buscar veiculo na tabela hash\n");
    printf("8 - Remover veiculo da via\n");
    printf("0 - Sair\n");
    printf("Escolha: ");

    if(scanf("%d", &opcao) != 1)
      {
      printf("Entrada invalida.\n");
      break;
      }

    if(opcao == 1)
      {
      int id = 0;
      double metros_veiculo = 0.0;

      printf("ID do veiculo: ");
      if(scanf("%d", &id) != 1 || id < 0)
        {
        printf("ID invalido.\n");
        continue;
        }

      printf("Tamanho do veiculo em metros: ");
      if(scanf("%lf", &metros_veiculo) != 1 || metros_veiculo <= 0.0)
        {
        printf("Tamanho invalido.\n");
        continue;
        }

      int tam_veiculo_cm = converter_metros(metros_veiculo);
      struct veiculo *v = criar_veiculo(id, tam_veiculo_cm, 0, 0);
      if(v == NULL)
        {
        printf("Erro ao criar veiculo.\n");
        continue;
        }

      if(estacionar_veiculo(via, v) != 1)
        {
        free(v);
        }
      }
    else if(opcao == 2)
      {
      imprimir_Hash(get_hash(via));
      }
    else if(opcao == 3)
      {
      struct filaVeiculos *fila = get_fila(via);
      if(fila == NULL)
        {
        printf("Fila vazia.\n");
        }
      else
        {
        list(fila);
        }
      }
    else if(opcao == 4)
      {
      struct filaVeiculos *fila = get_fila(via);
      if(dequeue(fila) == 1)
        {
        printf("Primeiro veiculo removido da fila.\n");
        }
      else
        {
        printf("Fila vazia ou erro ao remover.\n");
        }
      }
    else if(opcao == 5)
      {
      imprimir_arvores_via(via);
      }
    else if(opcao == 6)
      {
      printf("Tamanho/ocupacao da via: %.2f\n", converter_centimetros(calcular_tamanhoVia(via)));
      printf("Espaco livre na via: %.2f\n", converter_centimetros(calcular_espaco_livre(via)));
      }
    else if(opcao == 7)
      {
      int id_busca = 0;
      printf("Informe o ID do veiculo a buscar: ");
      if(scanf("%d", &id_busca) != 1 || id_busca < 0)
        {
        printf("ID invalido.\n");
        continue;
        }
      struct veiculo *v_encontrado = buscarHash(get_hash(via), id_busca);
      if(v_encontrado == NULL)
        {
        printf("Veiculo ID %d nao encontrado.\n", id_busca);
        continue;
        }
      else
        {
        int estado = get_estadoVeiculo(v_encontrado);
        printf("ID: %d | Tamanho: %.2f | Status: %s", 
          get_identVeiculo(v_encontrado),
          converter_centimetros(get_tamanhoVeiculo(v_encontrado)),
          estado == 1 ? "Estacionado" : "Na fila");
        if(estado == 1)
        {
        printf(" | Posicao: %.2f\n", converter_centimetros(get_posicaoVeiculo(v_encontrado)));
        }
        }
      printf("\n");
      }
    else if(opcao == 0)
      {
      printf("Encerrando...\n");
      }
    else
      {
      printf("Opcao invalida.\n");
      }
    }
  liberar_via(via);
  return(0);
  }