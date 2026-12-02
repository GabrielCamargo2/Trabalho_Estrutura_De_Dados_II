#include <stdio.h>
#include <stdlib.h>
#include "arvores.h"
#include "estacionamento.h"

static void imprimir_menu(void)
  {
  printf("\n=== MENU DO ESTACIONAMENTO ===\n");
  printf("1 - Enfileirar veiculo\n");
  printf("2 - Desenfileirar veiculo\n");
  printf("3 - Listar fila (list)\n");
  printf("4 - Inserir veiculo na AVL\n");
  printf("5 - Remover chave da AVL\n");
  printf("6 - Mostrar altura e fator de balanceamento da raiz\n");
  printf("7 - Rodar bateria automatica de testes (LL, RR, LR, RL + Fila)\n");
  printf("0 - Sair\n");
  printf("Escolha: ");
  }

static void rodar_testes_automaticos(struct filaVeiculos *fila, struct No **raiz)
  {
  printf("\n--- Rodando testes automaticos ---\n");

  // Teste 1: Fila (enqueue, list, dequeue ate esvaziar e dequeue em vazia)
  struct veiculo *v1 = criar_veiculo(10, 4, 0, 1);
  struct veiculo *v2 = criar_veiculo(20, 4, 5, 1);
  struct veiculo *v3 = criar_veiculo(30, 5, 10, 1);

  enqueue(fila, v1);
  enqueue(fila, v2);
  enqueue(fila, v3);
  printf("Fila apos 3 enqueue:\n");
  list(fila);

  dequeue(fila);
  dequeue(fila);
  dequeue(fila);
  printf("Fila apos 3 dequeue (deve estar vazia):\n");
  list(fila);
  printf("Dequeue em fila vazia (esperado 0): %d\n", dequeue(fila));

  // Teste 2: AVL com insercoes que forcam rotacoes e remocao com sucessor
  int chaves[] = {50, 30, 70, 20, 40, 10, 80, 90, 35, 37};
  int qtd = (int)(sizeof(chaves) / sizeof(chaves[0]));

  for(int i = 0; i < qtd; i++)
    {
    struct veiculo *v = criar_veiculo(chaves[i], 4, i * 5, 1);
    *raiz = inserir_naAVL(*raiz, v);
    }

  printf("Apos %d insercoes -> altura da raiz: %d | FB: %d\n",
         qtd, altura(*raiz), fatorBalanceamento(*raiz));

  *raiz = remover_naAVL(*raiz, 30); // no com 2 filhos -> usa minimoAVL
  *raiz = remover_naAVL(*raiz, 90);
  printf("Apos remocoes (30 e 90) -> altura da raiz: %d | FB: %d\n",
         altura(*raiz), fatorBalanceamento(*raiz));
  printf("--- Fim dos testes ---\n");
  }

int main(void)
  {
  struct filaVeiculos *fila = inicializar_fila();
  struct No *raiz = NULL;
  int opcao = -1;

  if(fila == NULL)
    {
    return(1);
    }

  do
    {
    imprimir_menu();
    if(scanf("%d", &opcao) != 1)
      {
      int c;
      while((c = getchar()) != '\n' && c != EOF) {}
      opcao = -1;
      continue;
      }

    switch(opcao)
      {
      case 1:
        {
        int id, tam, pos, est;
        printf("ID do veiculo: ");
        scanf("%d", &id);
        printf("Tamanho: ");
        scanf("%d", &tam);
        printf("Posicao inicial: ");
        scanf("%d", &pos);
        printf("Estado: ");
        scanf("%d", &est);

        struct veiculo *v = criar_veiculo(id, tam, pos, est);
        if(enqueue(fila, v))
          {
          printf("Veiculo %d enfileirado.\n", id);
          }
        else
          {
          printf("Falha ao enfileirar.\n");
          free(v);
          }
        break;
        }

      case 2:
        {
        if(dequeue(fila))
          {
          printf("Primeiro veiculo removido da fila.\n");
          }
        else
          {
          printf("Fila vazia ou invalida.\n");
          }
        break;
        }

      case 3:
        {
        printf("\n--- Veiculos na fila ---\n");
        list(fila);
        break;
        }

      case 4:
        {
        int id, tam, pos, est;
        printf("ID (chave) do veiculo para AVL: ");
        scanf("%d", &id);
        printf("Tamanho: ");
        scanf("%d", &tam);
        printf("Posicao inicial: ");
        scanf("%d", &pos);
        printf("Estado: ");
        scanf("%d", &est);

        struct veiculo *v = criar_veiculo(id, tam, pos, est);
        raiz = inserir_naAVL(raiz, v);
        printf("Insercao na AVL concluida. Altura da raiz: %d\n", altura(raiz));
        break;
        }

      case 5:
        {
        int chave;
        printf("Chave a remover da AVL: ");
        scanf("%d", &chave);
        raiz = remover_naAVL(raiz, chave);
        printf("Remocao processada. Altura da raiz: %d\n", altura(raiz));
        break;
        }

      case 6:
        {
        if(raiz == NULL)
          {
          printf("AVL vazia.\n");
          }
        else
          {
          printf("Altura da raiz: %d | Fator de balanceamento: %d\n",
                 altura(raiz), fatorBalanceamento(raiz));
          }
        break;
        }

      case 7:
        {
        rodar_testes_automaticos(fila, &raiz);
        break;
        }

      case 0:
        printf("Encerrando...\n");
        break;

      default:
        printf("Opcao invalida.\n");
        break;
      }
    } while(opcao != 0);

  return(0);
  }