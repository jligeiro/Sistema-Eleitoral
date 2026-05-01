#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <ctype.h>
#include <time.h>
#include "ExameTAD.h"

/* Estrutura para armazenar data e hora */
typedef struct tempo {
    int dia;
    int mes;
    int ano;
    int hora;
    int min;
    int seg;
}Tempo;

/* Estrutura de no para lista encadeada (usada para Candidatos e Eleitores) */
typedef struct no {
    int ID;
    char nome[100];
    int estado;
    struct no *prox;
}Lista;

/* Estrutura de no para a pilha (armazena cada voto) */
typedef struct nopilha {
    int ideleitor;
    int idcandidato;
    char nome[100];
    char nomecandidato[100];
    int URNA;
    Tempo data_hora;
    struct nopilha *prox;
}NoPilha;

/* Estrutura da pilha (LIFO) para armazenar votos de uma urna */
typedef struct pilha {
    NoPilha *topo;
}Pilha;

/* Estrutura da fila (FIFO) para gerenciar eleitores em espera para votar */
typedef struct fila {
    Lista *inicio;
    Lista *fim;
} Fila;

// ------------------------------------------------------------
// OPERAÇÕES DE FILA
// ------------------------------------------------------------

// Cria uma nova fila vazia.
Fila *criarfila() {
    Fila *novo = (Fila *)malloc(sizeof(Fila));
    if (novo != NULL) {
        novo->inicio = novo->fim = NULL;
    }
    else {
        erro();
        free(novo);
        return NULL;
    }
    return novo;
}

// Insere um eleitor no final da fila.
void inserirEleitorfila(Fila *Eleitoresfila, Lista *aux) {
    if (aux == NULL) {
        vazia();
        return;
    }
    if (Eleitoresfila->inicio == NULL) {
        Eleitoresfila->inicio = aux;
        Eleitoresfila->fim = aux;
    }
    else {
        Eleitoresfila->fim->prox = aux;
        Eleitoresfila->fim = aux;
    }
}

// Imprime todos os eleitores de uma fila.
void imprimirFila(Fila *Eleitoresfila) {
    if (Eleitoresfila->inicio == NULL) {
        vaziafila();
        return;
    }
    Lista *aux = Eleitoresfila->inicio;
    while (aux != NULL) {
        printf("ID: %d |Nome: %s \t | Votou: %s \t|", aux->ID, aux->nome, ((aux->estado) ? "Sim" : "Não"));
        if (aux->prox != NULL) {
            printf(" -> ");
        }
        aux = aux->prox;
    }
    printf("\n");
}

// Imprime todas as filas existentes.
void imprimirTodasFilas(Fila **Eleitoresfila, int limite) {
    int alcance;
    for (alcance = 0; alcance < limite; alcance++) {
        printf("Fila %d -> ", alcance + 1);
        imprimirFila(Eleitoresfila[alcance]);
    }
}

// Imprime o tamanho de cada fila.
void imprimirTamanhoFilas(Fila **Eleitoresfila, int limite) {
    int alcance, tamanho;
    for (alcance = 0; alcance < limite; alcance++) {
        tamanho = tamanhoFila(Eleitoresfila[alcance]);
        printf("A Fila %d tem -> %d ", alcance + 1, tamanho);
        printf("%s\n", (tamanho == 0) || (tamanho > 1) ? "Eleitores" : "Eleitor");
    }
}

// Calcula o número de eleitores em uma fila.
int tamanhoFila(Fila *Eleitoresfila) {
    if (Eleitoresfila->inicio == NULL) {
        return 0;
    }
    int tamanho = 0;
    Lista *aux = Eleitoresfila->inicio;
    while (aux != NULL) {
        tamanho++;
        aux = aux->prox;
    }
    return tamanho;
}

//Move o primeiro eleitor da lista principal para uma fila.
Lista *inicializarVotacao(Lista *Eleitores, Fila *Eleitoresfila) {
    if (Eleitores == NULL) {
        vazia();
        return Eleitores;
    }
    
    Lista *aux = Eleitores;
    Eleitores = aux->prox;
    aux->prox = NULL;
    inserirEleitorfila(Eleitoresfila, aux);
    
    return Eleitores;
}

// Remove o primeiro eleitor da fila (desistência de votar).
Lista *desistirDeVotar(Fila *Eleitoresfila) {
    if (Eleitoresfila->inicio == NULL) {
        vaziafila();
        return (Eleitoresfila->inicio);
    }
    
    Lista *atual = Eleitoresfila->inicio;
    
    if (Eleitoresfila->inicio == Eleitoresfila->fim) {
        Eleitoresfila->inicio = Eleitoresfila->fim->prox;
        Eleitoresfila->fim = NULL;
    }
    if (Eleitoresfila->inicio != Eleitoresfila->fim) {
        Eleitoresfila->inicio = atual->prox;
        atual->prox = NULL;
    }
    
    return atual;
}

// ------------------------------------------------------------
// OPERAÇÕES DE LISTA
// ------------------------------------------------------------

// Cria um novo nó com dados de ID, nome e estado.
Lista *registrar(int ID, const char *nome, int estado) {
    Lista *novo = (Lista *)malloc(sizeof(Lista));
    if (novo) {
        novo->ID = ID;
        strcpy(novo->nome, nome);
        novo->estado = estado;
        novo->prox = NULL;
    }
    else {
        erro();
        free(novo);
        return NULL;
    }
    return novo;
}

// Insere um novo candidato na lista de candidatos.
Lista *inserirCandidato(Lista *Candidatos, int ID, const char *nome, int estado) {
    Lista *novo = registrar(ID, nome, estado);
    if (novo) {
        if (Candidatos == NULL) {
            Candidatos = novo;
        }
        else {
            Lista *aux = Candidatos;
            while (aux->prox != NULL) {
                aux = aux->prox;
            }
            aux->prox = novo;
        }
    }
    return Candidatos;
}

// Insere um novo eleitor na lista de eleitores.
Lista *inserirEleitor(Lista *Eleitores, int ID, const char *nome, int estado) {
    Lista *novo = registrar(ID, nome, estado);
    if (novo) {
        if (Eleitores == NULL) {
            Eleitores = novo;
        }
        else {
            Lista *aux = Eleitores;
            while (aux->prox != NULL) {
                aux = aux->prox;
            }
            aux->prox = novo;
        }
    }
    return Eleitores;
}

// Carrega dados de ficheiros para as listas de eleitores ou candidatos.

Lista *CarregarFicheiro(Lista *Eleitores, Lista *Candidatos, int *troca) {
    FILE *eleitores = fopen("C:\\Users\\1\\Documents\\Coding Projects\\C projects\\Exame_T1_G02\\Projeto\\eleitores.txt", "r");
    FILE *candidatos = fopen("C:\\Users\\1\\Documents\\Coding Projects\\C projects\\Exame_T1_G02\\Projeto\\candidatos.txt", "r");
    
    Lista *aux = NULL;
    Lista *aux2 = NULL;
    int tamanho;
    int ID, estado;
    char nome[100];
    
    if (*troca == 1) {
        if (eleitores == NULL) {
            printf("Erro ao abrir o ficheiro.\n");
            return Eleitores;
        }
        
        while (fscanf(eleitores, "%d %99s %d", &ID, nome, &estado) == 3) {
            if (verificarID(Eleitores, Candidatos, ID) == 1) {
                Eleitores = inserirEleitor(Eleitores, ID, nome, estado);
                aux2 = inserirEleitor(aux2, ID, nome, estado);
            }
            else if (verificarID(Eleitores, Candidatos, ID) == 0) {
                printf("ID: %d já existente\n", ID);
                *troca = 3;
            }
        }
        aux = Eleitores;
        
        if (aux2 != NULL) {
            *troca = 1;
        }
        else if (*troca == 3) {
            return aux;
        }
        else if (aux2 == NULL) {
            *troca = 0;
        }
        
        fclose(eleitores);
    }
    else if (*troca == 2) {
        if (candidatos == NULL) {
            printf("Erro ao abrir o ficheiro.\n");
            return Candidatos;
        }
        while (fscanf(candidatos, "%d %99s %d", &ID, nome, &estado) == 3) {
        	tamanho = contarPessoas(Candidatos);
            if (verificarID(Eleitores, Candidatos, ID) == 1) {
            	if(tamanho<3){
            		Candidatos = inserirCandidato(Candidatos, ID, nome, estado);
                	aux2 = inserirCandidato(aux2, ID, nome, estado);
				}
				else if(tamanho==3){
					printf("Atingiu o limite de candidatos!\n");
					break;
				}
            }
            else if (verificarID(Eleitores, Candidatos, ID) == 0) {
                printf("ID: %d já existente\n", ID);
                *troca = 3;
            }
        }
        aux = Candidatos;
        
        if (aux2 != NULL) {
            *troca = 2;
        }
        else if (*troca == 3) {
            return aux;
        }
        else if (aux2 == NULL) {
            *troca = 0;
        }
        
        fclose(candidatos);
    }
    return aux;
}

// Atualiza o nome de um eleitor na lista.
Lista *Atualizar(Lista *Eleitores) {
    if (Eleitores == NULL) {
        printf("N�o h� eleitores para atualizar\n");
        return Eleitores;
    }
    int idgeral;
    
    printf("ID do Eleitor:  ");
    scanf("%d", &idgeral);
    
    Lista *aux = Eleitores;
    
    while (aux != NULL) {
        if (idgeral == aux->ID) {
            printf("\nEleitor Identificado\n");
            printf("ID: %d |Nome: %s \t | Votou: %d\n", aux->ID, aux->nome, aux->estado);
            break;
        }
        aux = aux->prox;
    }
    if (aux == NULL) {
        printf("Eleitor n�o Identificado\n");
        return Eleitores;
    }
    
    limparbuffer();
    printf("\nNovo nome do Eleitor:  ");
    fgets(aux->nome, sizeof(aux->nome), stdin);
    aux->nome[strcspn(aux->nome, "\n")] = '\0';
    
    printf("ID: %d |Nome: %s \t | Votou: %d\n\nAtualiza��o Feita Com Sucesso\n", aux->ID, aux->nome, aux->estado);
    
    return Eleitores;
}

// Remove um candidato da lista de candidatos.
Lista *removerCandidato(Lista *Candidatos) {
    if (Candidatos == NULL) {
        vazia();
        return Candidatos;
    }
    
    Lista *aux = Candidatos;
    Lista *ant = NULL;
    
    int idlocalizar;
    printf("ID Candidato: ");
    scanf("%d", &idlocalizar);
    
    while (aux != NULL) {
        if (idlocalizar == aux->ID) {
            break;
        }
        ant = aux;
        aux = aux->prox;
    }
    
    if (aux == NULL) {
        printf("Candidato n�o encontrado\n");
        return Candidatos;
    }
    
    if (aux->ID == idlocalizar) {
        printf("Candidato Eliminado\n");
        
        if (Candidatos == aux) {
            Candidatos = aux->prox;
        }
        else {
            ant->prox = aux->prox;
        }
    }
    
    free(aux);
    return Candidatos;
}

// Copia uma lista de eleitores para outra lista.
Lista *Copiarlista(Lista *aux, Lista *Eleitores) {
    Lista *aux2 = Eleitores;
    while (aux2 != NULL) {
        Lista *novo = registrar(aux2->ID, aux2->nome, aux2->estado);
        aux = inserirEleitor(aux, novo->ID, novo->nome, novo->estado);
        aux2 = aux2->prox;
    }
    return aux;
}

// Atualiza o estado de um eleitor para "votou" após votar.
Lista *votou(Lista *Eleitores, Lista *aux) {
    Lista *auxEleitor = Eleitores;
    while (auxEleitor != NULL) {
        if (auxEleitor->ID == aux->ID) {
            auxEleitor->estado = 1;
        }
        auxEleitor = auxEleitor->prox;
    }
    return Eleitores;
}

// Ordena candidatos por número de votos (decrescente).
Lista *OrdenarPorVotos(Lista *Candidatos) {
    Lista *aux = NULL;
    Lista *aux2 = NULL;
    
    int id_temp, estado_temp;
    char nome_temp[100];
    
    for (aux = Candidatos; aux != NULL; aux = aux->prox) {
        for (aux2 = aux->prox; aux2 != NULL; aux2 = aux2->prox) {
            if (aux->estado < aux2->estado) {
                // Troca ID
                id_temp = aux->ID;
                aux->ID = aux2->ID;
                aux2->ID = id_temp;
                // Troca Votos
                estado_temp = aux->estado;
                aux->estado = aux2->estado;
                aux2->estado = estado_temp;
                // Troca Nome
                strcpy(nome_temp, aux->nome);
                strcpy(aux->nome, aux2->nome);
                strcpy(aux2->nome, nome_temp);
            }
        }
    }
    return Candidatos;
}

// Imprime todos os eleitores da lista.
void imprimirListaEleitores(Lista *Eleitores) {
    if (Eleitores == NULL) {
        vazia();
        return;
    }
    Lista *aux = Eleitores;
    while (aux != NULL) {
        printf("ID: %d |Nome: %s \t| Votou: %s\n", aux->ID, aux->nome, ((aux->estado) ? "Sim" : "N�o"));
        aux = aux->prox;
    }
}

//Mostra os 3 candidatos mais votados.
void MostrarVotos(Lista *Candidatos) {
    if (Candidatos == NULL) {
        vazia();
        return;
    }
    Candidatos = OrdenarPorVotos(Candidatos);
    Lista *aux = Candidatos;
    int pos;
    for (pos = 1; pos <= 3; pos++) {
        printf("%d� - ID: %d |Candidato: %s \t| Votos: %d\n", pos, aux->ID, aux->nome, aux->estado);
        aux = aux->prox;
    }
}

// ------------------------------------------------------------
// OPERAÇÕES DE PILHA
// ------------------------------------------------------------

// Cria uma nova pilha vazia.
Pilha *criapilha() {
    Pilha *novo = (Pilha *)malloc(sizeof(Pilha));
    if (novo != NULL) {
        novo->topo = NULL;
    }
    else {
        erro();
        free(novo);
        return NULL;
    }
    return novo;
}

// Cria um novo nó de voto com os dados fornecidos.
NoPilha *registrarVoto(int ID, const char *nome, int Urna_n, int idcandidato, const char *nomecandidato) {
    NoPilha *novo_voto = (NoPilha *)malloc(sizeof(NoPilha));
    if (novo_voto) {
        novo_voto->ideleitor = ID;
        strcpy(novo_voto->nome, nome);
        strcpy(novo_voto->nomecandidato, nomecandidato);
        novo_voto->URNA = Urna_n;
        novo_voto->idcandidato = idcandidato;
        novo_voto->data_hora = guardarTempo(novo_voto->data_hora);
        novo_voto->prox = NULL;
    }
    else {
        erro();
        free(novo_voto);
        return NULL;
    }
    return novo_voto;
}

/**
 * Empilha um voto na urna (push).
 */
Pilha *push(Pilha *Urna, Fila *Eleitoresfila, int Urna_n, int idcandidato, const char *nomecandidato) {
    if (Eleitoresfila->inicio == NULL) {
        vaziafila();
        return Urna;
    }
    
    Lista *aux = Eleitoresfila->inicio;
    NoPilha *voto = registrarVoto(aux->ID, aux->nome, Urna_n, idcandidato, nomecandidato);
    
    if (voto) {
        if (Urna->topo == NULL) {
            Urna->topo = voto;
        }
        else {
            voto->prox = Urna->topo;
            Urna->topo = voto;
        }
    }
    return Urna;
}

/**
 * Processa o voto de um eleitor e registra na urna.
 */
Pilha *votar(Pilha *Urna, Fila *Eleitoresfila, Lista *Eleitores, Lista *Candidatos, int Urna_n, int idcandidato, int *votos_em_branco, int *votos_nulos) {
    Lista *candidato_encontrado = Candidatos;
    
    while (candidato_encontrado != NULL) {
        if (idcandidato == 0) {
            break;
        }
        if (candidato_encontrado->ID == idcandidato) {
            if (Eleitoresfila->inicio->estado == 0) {
                candidato_encontrado->estado++;
            }
            break;
        }
        candidato_encontrado = candidato_encontrado->prox;
    }
    
    if (idcandidato == 0) {
        Urna = push(Urna, Eleitoresfila, Urna_n, idcandidato, "N�o Identificado");
        Lista *aux = desistirDeVotar(Eleitoresfila);
        
        if (aux != NULL) {
        	
        	if(aux->estado == 0){
				*(votos_em_branco) = *(votos_em_branco) + 1;
				// Marca eleitor como "j� votou"
				Eleitores = votou(Eleitores, aux);
				
	            printf("Voto Em Branco\n\n");
			}
        	else if(aux->estado == 1){
        		*(votos_nulos) = *(votos_nulos) + 1;
        		printf("Eleitor j� votou! Voto ser� considerado nulo.\n\n");
        		
			}
            free(aux);
        }
        return Urna;
    }
    
    if (candidato_encontrado == NULL) {
        Urna = push(Urna, Eleitoresfila, Urna_n, idcandidato, "N�o Registrado");
        Lista *aux = desistirDeVotar(Eleitoresfila);
        
        if (aux != NULL) {
            *(votos_nulos) = *(votos_nulos) + 1;
            // Marca eleitor como "j� votou"
			Eleitores = votou(Eleitores, aux);
			
            printf("ID de candidato inv�lido! Voto ser� considerado nulo.\n\n");
            free(aux);
        }
        return Urna;
    }
    
    if (candidato_encontrado != NULL) {
    	
        Urna = push(Urna, Eleitoresfila, Urna_n, idcandidato, candidato_encontrado->nome);
        Lista *aux = desistirDeVotar(Eleitoresfila);
        
        if (aux != NULL) {
        	if(aux->estado == 0){
				// Marca eleitor como "j� votou"
				Eleitores = votou(Eleitores, aux);
				
				printf("Eleitor %s acabou de votar\n\n", aux->nome);
			}
        	else if(aux->estado == 1){
        		*(votos_nulos) = *(votos_nulos) + 1;
        		printf("Eleitor j� votou! Voto ser� considerado nulo.\n\n");
			}
            free(aux);
        }
    }
    
    return Urna;
}

/**
 * Imprime todos os votos registrados em uma urna.
 */
void imprimirPilha(Pilha *Urna) {
    if (Urna->topo == NULL) {
        vaziapilha();
        return;
    }
    NoPilha *aux = Urna->topo;
    while (aux != NULL) {
        printf("ID Eleitor: %d\t|Nome: %s\t|ID Candidato: %d\t|Nome Candidato: %s\t|Urna: %d|Data: %02d/%02d/%04d|Hora do voto: %02d:%02d:%02d\n", aux->ideleitor, aux->nome, aux->idcandidato, aux->nomecandidato, aux->URNA,
               aux->data_hora.dia, aux->data_hora.mes, aux->data_hora.ano, aux->data_hora.hora, aux->data_hora.min, aux->data_hora.seg);
        aux = aux->prox;
    }
}

// ------------------------------------------------------------
// RESULTADOS
// ------------------------------------------------------------

/**
 * Mostra os resultados finais da eleição.
 */
void MostrarResultados(Lista *Eleitores, Lista *Candidatos, int votos_em_branco, int votos_nulos) {
    Candidatos = OrdenarPorVotos(Candidatos);
    int total_eleitores = contarPessoas(Eleitores);
    int total_de_votos = totalDeVotos(Candidatos);
    int verificar_votos = verificaVotos(Candidatos);
    printf("|Número Total de Eleitores: %d \n|Votos Válidos: %d \n|Votos Nulos: %d \n|Votos em Branco: %d \n\n", total_eleitores, total_de_votos, votos_nulos, votos_em_branco);
    if(verificar_votos == 0){
    	printf("PARABÉNS AO CANDIDATO VENCEDOR!\n");
    	printf("O vencedor é o candidato %s com um total de %d votos\n", Candidatos->nome, Candidatos->estado);
	}
	else if(verificar_votos == 2){
    	printf("Há um empate entre os candidatos %s e %s com um total de %d votos\n", Candidatos->nome, Candidatos->prox->nome, Candidatos->estado);
	}
    else if(verificar_votos == 1){
    	printf("Há um empate entre os três candidatos com um total de %d votos\n", Candidatos->estado);
	}
}

// ------------------------------------------------------------
// VERIFICAÇÕES
// ------------------------------------------------------------

/**
 * Calcula o total de votos recebidos por todos os candidatos.
 */
int totalDeVotos(Lista *Candidatos) {
    int total_de_votos = 0;
    Lista *aux = Candidatos;
    while (aux != NULL) {
        total_de_votos = total_de_votos + aux->estado;
        aux = aux->prox;
    }
    return total_de_votos;
}

/**
 * Conta o número total de eleitores registrados.
 */
int contarPessoas(Lista *Pessoas) {
    if (Pessoas == NULL) {
        return 0;
    }
    int tamanho = 0;
    Lista *aux = Pessoas;
    while (aux != NULL) {
        tamanho++;
        aux = aux->prox;
    }
    return tamanho;
}

/**
 * Verifica se um ID já existe nas listas de eleitores ou candidatos.
 */
int verificarID(Lista *Eleitores, Lista *Candidatos, int idverifica) {
    Lista *aux = Eleitores;
    Lista *aux2 = Candidatos;
    
    while (aux != NULL) {
        if (idverifica == aux->ID) {
            return 0;
        }
        aux = aux->prox;
    }
    
    while (aux2 != NULL) {
        if (idverifica == aux2->ID) {
            return 0;
        }
        aux2 = aux2->prox;
    }
    
    return 1;
}

/**
 * Verifica se uma string contém apenas dígitos inteiros.
 */
int verificarinteiro(const char *string) {
    int verificacao = 0;
    if (string[0] == '-') {
        verificacao = 1;
        if (string[0] != '\0') {
            return 0;
        }
    }
    for (; string[verificacao] != '\0'; verificacao++) {
        if (!isdigit(string[verificacao])) {
            return 0;
        }
    }
    return 1;
}

/**
 * Solicita e valida a entrada de uma opção numérica do usuário.
 */
int escolherOpcao() {
    int opcaoretorno;
    char opcaostr[10];
    
    do {
        scanf("%s", opcaostr);
        if (verificarinteiro(opcaostr) == 1) {
            opcaoretorno = atoi(opcaostr);
        }
        else {
            printf("Introduza apenas n�meros positivos (Ex.: 123): ");
        }
    } while (verificarinteiro(opcaostr) != 1);
    
    return opcaoretorno;
}

/**
 * Verifica se existem eleitores para iniciar a votação.
 */
int verificarInciarVoto(Lista *Eleitores) {
    if (Eleitores == NULL) { return 0; }
    return 1;
}

/**
 * Verifica se alguma fila de eleitores não está vazia.
 */
int verificarTodasFila(Fila **Eleitoresfila) {
    int alcance;
    
    for (alcance = 0; alcance < 3; alcance++) {
        if (verificarFila(Eleitoresfila[alcance]) == 1) {
            return 1;
        }
    }
    return 0;
}

/**
 * Verifica se uma fila específica não está vazia.
 */
int verificarFila(Fila *Eleitoresfila) {
    if (Eleitoresfila->inicio == NULL) {
        return 0;
    }
    return 1;
}

/**
 * Verifica se há um empate nos votos.
 */
int verificaVotos(Lista *Candidatos){
	Lista *auxCandidato = Candidatos;
	if(auxCandidato->estado == auxCandidato->prox->estado && auxCandidato->estado == auxCandidato->prox->prox->estado){
		return 1;
	}
	else if(auxCandidato->estado == auxCandidato->prox->estado){
		return 2;
	}
	
	return 0;
}
/**
 * Imprime os dados de um eleitor que desistiu de votar.
 */
void removerEleitor(Lista *Eleitor) {
    printf("Eleitor \n\nID: %d\nNome: %s\n\nDesistiu de votar\n", Eleitor->ID, Eleitor->nome);
}

/**
 * Exibe mensagem de erro de alocação de memória.
 */
void erro() {
    setlocale(LC_ALL, "");
    printf("Erro de aloca��o!\n");
}

/**
 * Exibe mensagem quando uma lista está vazia.
 */
void vazia() {
    setlocale(LC_ALL, "");
    printf("A lista est� vazia!\n");
}

/**
 * Exibe mensagem quando uma fila está vazia.
 */
void vaziafila() {
    setlocale(LC_ALL, "");
    printf("A fila est� vazia!\n");
}

/**
 * Exibe mensagem quando uma pilha (urna) está vazia.
 */
void vaziapilha() {
    setlocale(LC_ALL, "");
    printf("Urna vazia!\n");
}

/**
 * Limpa o buffer de entrada do teclado.
 */
void limparbuffer() {
    int caracter;
    while ((caracter = getchar()) != '\n' && caracter != EOF);
}

/**
 * Função para reiniciar o processo eleitoral
 * Mantém as estruturas, mas limpa todos os dados
 */
void reiniciarVotacao(Lista *Eleitores, Lista *Candidatos, Pilha **Urna, Fila **Eleitoresfila, int n_filas, int *votos_em_branco, int *votos_nulos){
	int alcance;
	
	Lista *auxEleitor = Eleitores;
	while(auxEleitor != NULL){
		auxEleitor->estado = 0;
		auxEleitor = auxEleitor->prox;
	}
	
	Lista *auxCandidato = Candidatos;
	while(auxCandidato != NULL){
		auxCandidato->estado = 0;
		auxCandidato = auxCandidato->prox;
	}
	
	for(alcance = 0; alcance < n_filas; alcance++){
		if(Urna[alcance] != NULL){
			NoPilha *auxPilha =  Urna[alcance]->topo;
			while(auxPilha != NULL){
				NoPilha *temp = auxPilha;
				auxPilha = auxPilha->prox;
				temp->prox = NULL;
				free(temp);
			}
		Urna[alcance]->topo = NULL;
		}
	}
	
	for(alcance = 0; alcance < n_filas; alcance++){
		if(Eleitoresfila[alcance] != NULL){
			Eleitoresfila[alcance]->inicio = Eleitoresfila[alcance]->fim = NULL;
		}
	}
	
	*(votos_em_branco) = 0; 
	*(votos_nulos) = 0;
	
	printf("========================================\n");
	printf("ELEI��O REINICIADA COM SUCESSO!\n");
}

/**
 * Função para liberar toda a memoria alocada.
 */
void liberarMemoria(Lista *Eleitores, Lista *Candidatos, Pilha **Urna, Fila **Eleitoresfila, int n_filas){
	int alcance;
	
	Lista *auxEleitor = Eleitores;
	while(auxEleitor != NULL){
		Lista *temp = auxEleitor;
		auxEleitor = auxEleitor->prox;
		free(temp);
	}
	
	Lista *auxCandidato = Candidatos;
	while(auxCandidato != NULL){
		Lista *temp = auxCandidato;
		auxCandidato = auxCandidato->prox;
		free(temp);
	}
	
	for(alcance = 0; alcance < n_filas; alcance++){
		NoPilha *auxPilha =  Urna[alcance]->topo;
		while(auxPilha != NULL){
			NoPilha *temp = auxPilha;
			auxPilha = auxPilha->prox;
			free(temp);
		}
		free(Urna[alcance]);
	}
	free(Urna);
	
	for(alcance = 0; alcance < n_filas; alcance++){
		free(Eleitoresfila[alcance]);
	}
	free(Eleitoresfila);
}

/**
 * Obtém a data e hora atual do sistema.
 */
Tempo guardarTempo(Tempo data_hora) {
    time_t agora = time(NULL);
    struct tm *data = localtime(&agora);
    
    data_hora.ano = data->tm_year + 1900;
    data_hora.mes = data->tm_mon + 1;
    data_hora.dia = data->tm_mday;
    
    data_hora.hora = data->tm_hour;
    data_hora.min = data->tm_min;
    data_hora.seg = data->tm_sec;
    
    return data_hora;
}
