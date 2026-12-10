# 🐍 Jogo da Cobrinha em C (Snake Game)
> Projeto de estrutura de dados com o objetivo de Desenvolver o jogo da cobrinha  em linguagem C com a mecânica adicional de duas cabeças utilizando lista duplamente encadeada para representar o corpo da cobra e pra gerenciar o seu movimento e inversão do sentido.

Implementação clássica do **Jogo da Cobrinha** desenvolvida em linguagem C para terminal, utilizando **Lista Duplamente Encadeada** como estrutura de dados principal e suporte multiplataforma para **Linux** e **Windows**.

---

## 🎮 Funcionalidades e Mecânicas

- **Maçã comum (`@`):** Aumenta o tamanho da cobra em 1 segmento e soma **+10 pontos**.
- **Fruta Especial (`$`):** Aparece aleatoriamente no mapa por tempo limitado (50 movimentos). Ao ser coletada, soma **+25 pontos** e **inverte o sentido da cobra** instantaneamente — a cauda torna-se a nova cabeça (`0` ou `O`) e vice-versa, explorando os ponteiros `prox` e `ant` da lista duplamente encadeada sem realocar nós na memória.
- **Detecção de colisões:** Verifica impacto com as bordas do tabuleiro (`#`) e com o próprio corpo (`o`).

---

## 🕹️ Controles

| Tecla | Ação |
| :---: | :--- |
| **`Enter`** | Inicia a partida (versão Linux) |
| **`W`** | Mover para cima |
| **`S`** | Mover para baixo |
| **`A`** | Mover para a esquerda |
| **`D`** | Mover para a direita |

---

## 📁 Estrutura do Projeto

```text
Jogo-Da-Cobrinha-C/
├── Versao_Linux/
│   ├── Main.c       # Loop principal, renderização ANSI e leitura via termios.h
│   ├── Cobra.c      # Implementação da lista duplamente encadeada
│   └── Cobra.h      # Assinaturas das funções e structs da cobra
├── Versao_Windows/  # (ou arquivos Windows na raiz)
│   ├── Main.c       # Loop principal, renderização via windows.h e conio.h
│   ├── Cobra.c
│   └── Cobra.h
└── .gitignore       # Ignora binários compilados e executáveis (.exe)
