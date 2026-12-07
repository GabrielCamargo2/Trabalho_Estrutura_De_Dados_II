# Gerenciamento de Estacionamento em uma Via (AVL + Tabela Hash + Fila)

**Autor:** João Gabriel Viana Camargo  
**Curso:** Engenharia da Computação  
**Disciplina:** Estrutura de Dados  

---

## Sobre o Projeto

Este projeto implementa um sistema em **C** para gerenciar o estacionamento linear de veículos em uma via de comprimento $M$ (convertido para centímetros inteiros internamente para evitar problemas de precisão com ponto flutuante), utilizando:

- **Duas Árvores AVL:** uma voltada às vagas disponíveis (critério por tamanho e, em caso de empate, posição inicial) e outra aos trechos da via (critério por posição inicial).
- **Tabela Hash:** indexada pelo identificador único do veículo com encadeamento separado e função de dispersão modular ($h(k) = k \bmod m$).
- **Fila de Espera:** para veículos que não encontram vaga disponível no momento da chegada, mas cabem no tamanho total da via.

> **Nota de transparência e autoria:** O menu interativo no `main.c` e algumas funções auxiliares de integração/exibição foram desenvolvidos com apoio de Inteligência Artificial (IA).

---

## Funcionalidades Implementadas

- Criação da via em metros (convertida para centímetros) e inicialização das estruturas (árvores AVL, tabela hash e fila).
- Estacionamento de veículos na menor vaga compatível (com divisão do espaço restante quando aplicável) ou encaminhamento para a fila caso não haja vaga no momento.
- Impressão da tabela hash com fator de carga e listas de encadeamento.
- Impressão da fila de veículos aguardando e remoção do primeiro elemento da fila.
- Impressão das árvores AVL (vagas e trechos/resto).
- Consulta de ocupação e espaço livre atual da via.
- Busca de veículo por ID na tabela hash, exibindo tamanho, status e posição (quando estacionado).
- Rotina de encerramento e liberação de memória na saída.

---

## Onde Faltou Mexer e o que Precisaria Melhorar

Por limitações de tempo e escopo atingido até a entrega, alguns pontos do enunciado ficaram incompletos ou merecem ajustes:

- **Saída de veículo da via e mescla de vagas adjacentes:** a remoção de um veículo estacionado com atualização das árvores AVL e mescla com vagas vizinhas (antecessor e sucessor na árvore de posições) não foi concluída de forma completa.
- **Fluxo automático/interativo ao liberar espaço:** ao sair um veículo ou liberar espaço, o sistema não verifica/pergunta de forma completa se o veículo na fila agora pode ser estacionado.
- **Gerenciamento de memória em remoções e encerramento (`double free` / *leaks*):** há pontos sensíveis no ciclo de vida dos ponteiros `struct veiculo` compartilhados entre fila, árvores e tabela hash (especialmente ao remover da fila com `dequeue` e depois liberar a hash ou encerrar o programa), exigindo revisão cuidadosa para garantir zero vazamento ou liberação duplicada.
- **Exibição detalhada exigida no enunciado:** alguns formatos visuais pedidos na especificação — como o mapa linear completo em ordem de posição, altura e fator de balanceamento exibidos explicitamente nó a nó na impressão da AVL, e o tratamento completo de entradas inválidas no `scanf` — ficaram parciais ou simplificados.
- **Item extra:** o redimensionamento dinâmico da tabela hash quando o fator de carga ultrapassa `0,75` não foi implementado.

---

## Limitações Atuais e Pontos que Exigiriam Mais Aprofundamento

Algumas partes do problema — como a remoção rebalanceada em duas árvores sincronizadas com mescla de trechos adjacentes (antecessor/sucessor) e o controle rigoroso de memória compartilhada entre múltiplas estruturas — extrapolam o que consegui consolidar com segurança com o meu conhecimento atual dentro do prazo. Em etapas futuras ou estudos complementares, essas partes poderiam ser aprofundadas com mais calma, inclusive com apoio de recursos de IA para depuração, visualização passo a passo das rotações e testes de memória.

---

## Compilação e Execução

O projeto utiliza um `Makefile` configurado com `gcc` e as flags `-Wall -Wextra -pedantic -std=c11 -I./include`, organizando os arquivos-fonte em `src/` e `apps/`, os headers em `include/`, os objetos em `obj/` e os binários finais em `bin/`.

Para compilar todos os alvos:

```bash
make all
```

Para executar o binário gerado (substitua `<nome_do_main>` pelo nome do arquivo `.c` dentro de `apps/`, sem a extensão):

```bash
./bin/<nome_do_main>
```

Para limpar os arquivos objeto e binários gerados:

```bash
make clean
```