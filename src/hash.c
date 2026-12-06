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

struct veiculo *buscarHash(const struct Tabela_Hash *hash, int ident)
  {
  if(hash == NULL || hash->TABLE_SIZE <= 0 || ident < 0){return(NULL);}

  int i = hash_indice(ident, hash->TABLE_SIZE);

  struct no_hash *atual = hash->itens[i]; 

  while(atual != NULL)
    {
    if(get_identVeiculo(atual->veiculo) == ident){return(atual->veiculo);}
    atual = atual->próximo;
    }
  return(NULL);
  }

int inserir_Hash(struct Tabela_Hash *hash, struct veiculo *veiculo)
  {
  if(hash == NULL || hash->TABLE_SIZE <= 0 || veiculo == NULL){return(-1);}

  int ident = get_identVeiculo(veiculo);
  if(ident < 0){return(-1);}

  if(buscarHash(hash, ident) != NULL){return(0);}
  
  struct no_hash *novo = (struct no_hash*)malloc(sizeof(struct no_hash));
  if(novo == NULL)
    {
    printf("Erro ao alocar memória.\n");
    return(-1);
    }
  int i = hash_indice(ident, hash->TABLE_SIZE);
  novo->veiculo = veiculo;
  novo->próximo = hash->itens[i];
  hash->itens[i] = novo;
  hash->total_itens++;
  
  return(1);
  }

int remover_Hash(struct Tabela_Hash *hash, int ident)
  {
  if(hash == NULL || hash->TABLE_SIZE <= 0 || ident < 0){return(0);}

  int i = hash_indice(ident, hash->TABLE_SIZE);
  struct no_hash *atual = hash->itens[i];
  struct no_hash *anterior = NULL;

  while(atual != NULL)
    {
    if(get_identVeiculo(atual->veiculo) == ident)
      {
      if(anterior == NULL)
        {
        hash->itens[i] = atual->próximo;
        }
      else
        {
        anterior->próximo = atual->próximo;
        }
      free(atual->veiculo);
      free(atual);
      hash->total_itens--;
      return(1);
      }
    anterior = atual;
    atual = atual->próximo;
    }
  return(0);
  }

double fator_Carga(const struct Tabela_Hash *hash)
  {
  if(hash == NULL || hash->TABLE_SIZE <= 0){return(0.0);}
  return(double)(hash->total_itens)/(double)(hash->TABLE_SIZE);
  }

void imprimir_Hash(const struct Tabela_Hash *hash)
  {
  if(hash == NULL){return;}
  
  printf("\n=== Tabela Hash (m = %d | fator de carga = %.2f) ===\n", hash->TABLE_SIZE, fator_Carga(hash));

  for(int i = 0; i < hash->TABLE_SIZE; i++)
    {
    printf("[%d]: ", i);
    struct no_hash *atual = hash->itens[i];
    if(atual == NULL)
      {
      printf("NULL\n");
      continue;
      }
    while(atual != NULL)
      {
      printf("[id: %d] -> ", get_identVeiculo(atual->veiculo));
      atual = atual->próximo;
      }
    printf("NULL\n");
    }
  }

void liberaHash(struct Tabela_Hash *hash)
  {
  if(hash == NULL){return;}

  for(int i = 0; i < hash->TABLE_SIZE; i++)
    {
    struct no_hash *atual = hash->itens[i];
    while(atual != NULL)
      { 
      struct no_hash *proximo = atual->próximo;
      free(atual->próximo);
      free(atual);
      atual = proximo;
      }
    }
  free(hash->itens);
  free(hash);
  return;
  }


