#ifndef HASH_H
#define HASH_H

#include <stdio.h>
#include "arvores.h"
#include "estacionamento.h"

struct HASH;

struct HASH *criarHash(int TABLE_SIZE);

void liberaHash(struct HASH *hash);

#endif