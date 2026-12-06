#include <stdio.h>
#include <stdlib.h>
#include "hash.h"
#include "arvores.h"
#include "estacionamento.h"

struct HASH
  {
  int qntd, TABLE_SIZE;
  struct veiculo **itens;
  };

struct HASH *criarHash(int TABLE_SIZE)
  {
  struct HASH *hash = (struct HASH*)malloc(sizeof(struct HASH));
  if(hash == NULL)
    {
    printf("Erro ao alocar memória.\n");
    return(NULL);
    }
  hash->TABLE_SIZE = TABLE_SIZE;
  hash->itens = (struct veiculo**)malloc(TABLE_SIZE * sizeof(struct veiculo*));
  if(hash->itens == NULL)
    {
    printf("Erro ao alocar memória.\n");
    free(hash);
    return(NULL);
    }
  hash->qntd = 0;
  for(int i = 0; i < hash->TABLE_SIZE; i++)
    {
    hash->itens[i] = NULL;
    }
  return(hash);
  }

void liberaHash(struct HASH *hash)
  {
  if(hash == NULL){return;}
  for(int i = 0; i < hash->TABLE_SIZE; i++)
    {
    if(hash->itens[i] != NULL)
      {
      free(hash->itens[i]);
      }
    free(hash->itens);
    free(hash);
    }
  return;
  }

