#include <stdio.h>
#include <stdlib.h>
#include "hash.h"
#include "arvores.h"
#include "estacionamento.h"

struct no_hash
  {
  struct veiculo *veiculo;
  struct no_hash *próximo;
  };

struct Tabela_Hash
  {
  struct no_hash **itens;
  int TABLE_SIZE;
  int total_itens;
  };

static int hash_indice(int ident, int TABLE_SIZE)
  {
  return(ident % TABLE_SIZE);
  }

struct Tabela_Hash *criarHash(int TABLE_SIZE)
  {
  if(TABLE_SIZE <= 0){return(NULL);}

  struct Tabela_Hash *hash = (struct Tabela_Hash*)malloc(sizeof(struct Tabela_Hash));

  if(hash == NULL)
    {
    printf("Erro ao alocar memória.\n");
    return(NULL);
    }

  hash->TABLE_SIZE = TABLE_SIZE;
  hash->total_itens = 0;
  hash->itens = calloc((size_t)TABLE_SIZE, sizeof(struct no_hash*));

  if(hash->itens == NULL)
    {
    printf("Erro ao alocar memória.\n");
    free(hash);
    return(NULL);
    }
  return(hash);
  }

void liberaHash(struct Tabela_Hash *hash)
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

