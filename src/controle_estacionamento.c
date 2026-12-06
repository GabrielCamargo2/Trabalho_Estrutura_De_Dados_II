#include <stdio.h>
#include <stdlib.h>
#include "controle_estacionamento.h"
#include "arvores.h"
#include "estacionamento.h"
#include "hash.h"

int estacionar_veiculo(struct estacionamento *via, int id, int tamanho_veiculo)
  {
  if(via == NULL){return(0);}
  if(buscarHash(get_hash(via), id) != NULL)
    {
    printf("Já existe um veiculo com o ID %d.\n", id);
    return(0);
    }
  
  if(tamanho_veiculo > get_tamanhoVia(via))
    {
    printf("Tamanho do veiculo maior que a via. Não é possível estacionar.\n");
    return(0);
    }
  return(1);
  }

struct No *buscar_vaga(struct No *raiz, int tamanho)
  {
  if(raiz == NULL){return(NULL);}
  
  struct No *atual = raiz;
  struct No *melhor_vaga = NULL;

  while(atual != NULL)
    {
    
    }
  return(atual);
  }
