#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura do Nó (Cômodo)
typedef struct NoComodo {
    char nome[50];
    struct NoComodo *esquerda; // Ex: Porta para a Esquerda/Norte
    struct NoComodo *direita;  // Ex: Porta para a Direita/Sul
} NoComodo;

// Cria um novo cômodo (nó)
NoComodo* criarComodo(const char* nome) {
    NoComodo* novo = (NoComodo*)malloc(sizeof(NoComodo));
    if (novo == NULL) {
        perror("Erro ao alocar memória para o cômodo");
        exit(EXIT_FAILURE);
    }
    strcpy(novo->nome, nome);
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

// Travessia (Simula a exploração do detetive)
void explorarMansao(NoComodo* comodo) {
    if (comodo == NULL) return;

    printf("Visitando: %s\n", comodo->nome);
    
    // Condicionais para mostrar as portas disponíveis
    if (comodo->esquerda != NULL) {
        printf("  -> Porta para a esquerda/norte leva a: %s\n", comodo->esquerda->nome);
    }
    if (comodo->direita != NULL) {
        printf("  -> Porta para a direita/sul leva a: %s\n", comodo->direita->nome);
    }

    // Exploração recursiva
    explorarMansao(comodo->esquerda);
    explorarMansao(comodo->direita);
}

// Estrutura da Pista
typedef struct Pista {
    int id_categoria; // Chave de busca (Ex: 1=Arma, 2=Motivo, 3=Álibi)
    char descricao[100];
    struct Pista *esquerda;
    struct Pista *direita;
} Pista;

// Cria uma nova pista (nó)
Pista* criarPista(int id, const char* desc) {
    Pista* nova = (Pista*)malloc(sizeof(Pista));
    if (nova == NULL) {
        perror("Erro ao alocar memória para a pista");
        exit(EXIT_FAILURE);
    }
    nova->id_categoria = id;
    strcpy(nova->descricao, desc);
    nova->esquerda = NULL;
    nova->direita = NULL;
    return nova;
}

// Inserção em uma ABB
Pista* inserirPista(Pista* raiz, int id, const char* desc) {
    if (raiz == NULL) {
        return criarPista(id, desc);
    }

    // Condicionais e Operadores para a lógica de busca
    if (id < raiz->id_categoria) {
        raiz->esquerda = inserirPista(raiz->esquerda, id, desc);
    } else if (id >= raiz->id_categoria) { // Permite duplicatas ou maior ir para a direita
        raiz->direita = inserirPista(raiz->direita, id, desc);
    }
    return raiz;
}

// Busca por ID de Categoria (Simula a exibição de todas as pistas de uma categoria)
void buscarPistasPorCategoria(Pista* raiz, int id_alvo) {
    if (raiz == NULL) return;

    // Travessia e busca recursiva
    buscarPistasPorCategoria(raiz->esquerda, id_alvo);

    if (raiz->id_categoria == id_alvo) {
        printf("  [ID %d] %s\n", raiz->id_categoria, raiz->descricao);
    }

    buscarPistasPorCategoria(raiz->direita, id_alvo);
}

// Definição do tamanho da tabela Hash
#define TAMANHO_HASH 10

// Estrutura aninhada: Nó da Lista Encadeada (Bucket/Slot)
typedef struct EntradaHash {
    char pista[50]; // Chave (Ex: Pista do Lenço)
    char suspeito[50]; // Valor (Ex: Sr. Green)
    struct EntradaHash *proximo;
} EntradaHash;

// Estrutura da Tabela Hash
typedef struct {
    EntradaHash *tabela[TAMANHO_HASH];
} TabelaHash;

// Função Hash Simples
int calcularHash(const char* chave) {
    int soma = 0;
    for (int i = 0; chave[i] != '\0'; i++) {
        soma += chave[i];
    }
    return soma % TAMANHO_HASH; // Operador Módulo (%) para mapear ao índice
}

// Inserir na Tabela Hash
void inserirHash(TabelaHash* th, const char* pista, const char* suspeito) {
    int indice = calcularHash(pista);

    // Cria a nova entrada
    EntradaHash* novo = (EntradaHash*)malloc(sizeof(EntradaHash));
    if (novo == NULL) {
        perror("Erro ao alocar memória para hash");
        exit(EXIT_FAILURE);
    }
    strcpy(novo->pista, pista);
    strcpy(novo->suspeito, suspeito);

    // Encadeamento (Insere no início do bucket)
    novo->proximo = th->tabela[indice];
    th->tabela[indice] = novo;
    printf("HASH: Pista '%s' vinculada a '%s' no índice %d.\n", pista, suspeito, indice);
}

// Buscar na Tabela Hash
const char* buscarSuspeito(TabelaHash* th, const char* pista) {
    int indice = calcularHash(pista);
    EntradaHash* atual = th->tabela[indice];

    // Travessia da lista encadeada no bucket
    while (atual != NULL) {
        // Condicional para encontrar a chave
        if (strcmp(atual->pista, pista) == 0) {
            return atual->suspeito;
        }
        atual = atual->proximo;
    }
    return "Suspeito Desconhecido";
}

// Função principal para teste
int main() {
    // ----------------------------------------------------
    // TESTE 1: ÁRVORE BINÁRIA (MAPA DA MANSÃO)
    printf("## 1. MAPA DA MANSÃO (Árvore Binária) ##\n");
    NoComodo* sala = criarComodo("Sala de Estar");
    sala->esquerda = criarComodo("Biblioteca");
    sala->direita = criarComodo("Cozinha");
    sala->esquerda->direita = criarComodo("Quarto Principal");

    explorarMansao(sala);
    printf("\n");

    // ----------------------------------------------------
    // TESTE 2: ÁRVORE BINÁRIA DE BUSCA (PISTAS)
    printf("## 2. PISTAS (Árvore Binária de Busca) ##\n");
    Pista* raizaPista = NULL;
    
    // Inserções com diferentes IDs de categoria
    raizaPista = inserirPista(raizaPista, 2, "Relógio quebrado (Motivo)");
    raizaPista = inserirPista(raizaPista, 1, "Faca de cozinha (Arma)");
    raizaPista = inserirPista(raizaPista, 3, "Bilhete de cinema (Álibi)");
    raizaPista = inserirPista(raizaPista, 1, "Pistola de bolso (Arma)");

    // Busca e exibição das pistas da Categoria 1
    printf("\n> Pistas da Categoria 1 (Arma):\n");
    buscarPistasPorCategoria(raizaPista, 1);
    printf("\n");

    // ----------------------------------------------------
    // TESTE 3: TABELA HASH (VINCULAÇÃO PISTA-SUSPEITO)
    printf("## 3. VINCULAÇÃO PISTA-SUSPEITO (Tabela Hash) ##\n");
    TabelaHash th;
    for(int i = 0; i < TAMANHO_HASH; i++) {
        th.tabela[i] = NULL; // Inicializa a tabela
    }

    inserirHash(&th, "Lenço Azul", "Sra. Peacock");
    inserirHash(&th, "Chave Inglesa", "Coronel Mustard");

    // Busca de evidências finais
    printf("\n> Verificação de Suspeitos:\n");
    const char* suspeito1 = buscarSuspeito(&th, "Lenço Azul");
    printf("  A Pista 'Lenço Azul' aponta para: %s\n", suspeito1);

    const char* suspeito2 = buscarSuspeito(&th, "Chave Inglesa");
    printf("  A Pista 'Chave Inglesa' aponta para: %s\n", suspeito2);
    
    // Simula a busca de uma pista não existente
    const char* suspeito3 = buscarSuspeito(&th, "Cachimbo");
    printf("  A Pista 'Cachimbo' aponta para: %s\n", suspeito3);

    // *A liberação de memória foi omitida para simplificar o exemplo, mas seria crucial em um projeto real.*
    return 0;
}