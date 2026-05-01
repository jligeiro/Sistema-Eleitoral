#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <ctype.h>
#include <time.h>
#include "ExameTAD.h"

int main (){
    setlocale(LC_ALL,"");
    
    /**
     * VARI�VEIS DE CONTROLE E ESTADO DO SISTEMA
     * -----------------------------------------
     * opcaostr: Buffer para leitura de string da op��es do menu
     * opcao: Op��o num�rica selecionada no menu principal
     * opcaobusca: Op��o para submenus (autom�tico/manual)
     * idverifica: Flag para verificar disponibilidade de ID (0 = ocupado, 1 = dispon�vel)
     * troca: Controle para opera��es de carregamento de ficheiros
     * votacao_verifica: Verifica se h� eleitores para iniciar vota��o
     * votacao_iniciou: Estado da vota��o (0 = n�o iniciada, 5 = iniciada, 7 = terminada)
     * votos_em_branco: Contador de votos em branco
     * votos_nulos: Contador de votos nulos
     */
    int opcao, opcaobusca = 0, idverifica = 0, troca, votacao_verifica, votacao_iniciou = 0, votos_em_branco = 0, votos_nulos = 0, tamanho;
    
    /**
     * INICIALIZA��O DE ESTRUTURAS DE DADOS
     * ------------------------------------
     * n_filas: N�mero fixo de filas/urnas no sistema (3)
     * limite: Vari�vel auxiliar para loops e �ndices
     * verifica_fila: Flag para verificar estado das filas
     * 
     * Lista *Eleitores: Lista encadeada com todos os eleitores registrados
     * Lista *Candidatos: Lista encadeada com todos os candidatos registrados
     * Pilha **Urna: Array de ponteiros para pilhas (urnas de vota��o)
     * Fila **Eleitoresfila: Array de ponteiros para filas (eleitores aguardando)
     * 
     * Inicializa gerador de n�meros aleat�rios com base no tempo atual
     */
    int n_filas = 3, limite, verifica_fila;
    
    srand(time(NULL));
    Lista *Eleitores = NULL; 
    Lista *Candidatos = NULL;
    Pilha **Urna = (Pilha**)malloc(n_filas * sizeof(Pilha*));
    Fila **Eleitoresfila = (Fila**)malloc(n_filas * sizeof(Fila*));
    
    /**
     * CRIA��O DAS FILAS E URNAS
     * --------------------------
     * Cria 3 filas (para eleitores aguardando) e 3 urnas (pilhas para votos)
     * Cada fila e urna � inicializada atrav�s das fun��es criarfila() e criapilha()
     */
    for(limite = 0; limite < n_filas; limite++){
        Eleitoresfila[limite] = criarfila();
        Urna[limite] = criapilha();
    }
    
    /**
     * VARI�VEIS PARA DADOS DE ELEITORES E CANDIDATOS
     * ----------------------------------------------
     * nomeeleitor: Buffer para nome do eleitor (m�ximo 100 caracteres)
     * nomecandidato: Buffer para nome do candidato (m�ximo 100 caracteres)
     * idgeral: ID tempor�rio para leitura de entrada
     * estadogeral: Estado inicial (0 para n�o votou/zero votos)
     */
    char nomeeleitor[100], nomecandidato[100];
    int idgeral, estadogeral;
    
    /**
     * LOOP PRINCIPAL DO PROGRAMA - MENU INTERATIVO
     * --------------------------------------------
     * Exibe menu com 12 op��es e processa a sele��o do usu�rio
     * O loop continua at� o usu�rio selecionar a op��o 12 (Sair)
     * Cada op��o � tratada em um case espec�fico do switch
     */
    do{
        printf("==================MENU==================\n");
        printf("| 1 - Registar Eleitor                 |\n");
        printf("| 2 - Actulizar Eleitor                |\n");
        printf("| 3 - Registar Candidato               |\n");
        printf("| 4 - Eliminar Candidato               |\n");
        printf("| 5 - Iniciar Vota��o                  |\n");
        printf("| 6 - Desistir de Votar                |\n");
        printf("| 7 - Votar e imprimir Pilha           |\n");
        printf("| 8 - Imprimir Tamamho das Filas       |\n");
        printf("| 9 - Imprimir Filas de Eleitores      |\n");
        printf("| 10 - Resultados Parciais             |\n");
        printf("| 11 - Resultados Finais               |\n");
        printf("| 12 - Sair                            |\n");
        printf("========================================\n");
        printf(": ");
        opcao = escolherOpcao();  // Valida entrada num�rica
        printf("========================================\n");
        
        /**
         * ESTRUTURA SWITCH - PROCESSAMENTO DAS OP��ES
         * -------------------------------------------
         * Cada case corresponde a uma funcionalidade do sistema
         * Verifica��es de estado (votacao_iniciou) controlam o fluxo
         * Estados: 0 = vota��o n�o iniciada, 5 = vota��o em andamento, 7 = vota��o terminada
         */
        switch(opcao){
            case 1:  // REGISTAR ELEITOR
                /**
                 * Bloqueia registro se vota��o j� iniciou (5) ou terminou (7)
                 * Oferece duas formas de registro:
                 *   1. Autom�tico: Carrega de ficheiro "eleitores.txt"
                 *   2. Manual: Entrada interativa de dados
                 * Verifica unicidade de ID antes de registrar
                 */
                if(votacao_iniciou == 5){
                    printf("A vota��o j� foi inicializada\n");
                }
                else if(votacao_iniciou == 7){
                    printf("As elei��es terminaram!\n");
                }
                else{
                    printf("| 1 - Automaticamente                  |\n");
                    printf("| 2 - Manualmente                      |\n");
                    printf("========================================\n");
                    printf(": ");
                    opcaobusca = escolherOpcao();
                    printf("========================================\n");
                    
                    if(opcaobusca == 1){
                        troca = 1;  // Sinaliza carregamento de eleitores
                        Eleitores = CarregarFicheiro(Eleitores, Candidatos, &troca);
                        if(troca == 1){
                            printf("Eleitor/es registrado/os com sucesso\n");
                        }
                        else if(troca == 0){
                            printf("Introduza um ficheiro txt com os dados do eleitores devidamente ordenados\n");
                        }
                    }
                    else if(opcaobusca == 2){
                        while(!idverifica){
                            printf("ID do Eleitor:  ");
                            idgeral = escolherOpcao();
                            idverifica = verificarID(Eleitores, Candidatos, idgeral);
                            if(idverifica == 1){
                                limparbuffer();
                                printf("Nome do Eleitor:  ");
                                fgets(nomeeleitor, sizeof(nomeeleitor), stdin);
                                nomeeleitor[strcspn(nomeeleitor, "\n")] = '\0';
                                estadogeral = 0;
                                
                                Eleitores = inserirEleitor(Eleitores, idgeral, nomeeleitor, estadogeral);
                                printf("Eleitor registrado com sucesso\n");
                                idverifica = 0;
                                break;	
                            }
                            else{
                                printf("ID j� existente\n\n");
                            }
                        }
                    }
                    else{
                        printf("Op��o Inv�lida!\n");
                    }
                }
                break;
                
            case 2:  // ATUALIZAR ELEITOR
                /**
                 * Permite alterar dados de eleitor existente
                 * Bloqueado se vota��o iniciou ou terminou
                 * Solicita ID, localiza eleitor e permite alterar nome
                 */
                if(votacao_iniciou == 5){
                    printf("A vota��o j� foi inicializada\n");
                }
                else if(votacao_iniciou == 7){
                    printf("As elei��es terminaram!\n");
                }
                else{
                    Atualizar(Eleitores);
                }
                break;
                
            case 3:  // REGISTAR CANDIDATO
                /**
                 * Funcionalidade similar ao registro de eleitor
                 * Oferece op��o autom�tica (ficheiro) ou manual
                 * Verifica unicidade de ID em todo o sistema
                 */
                if(votacao_iniciou == 5){
                    printf("A vota��o j� foi inicializada\n");
                }
                else if(votacao_iniciou == 7){
                    printf("As elei��es terminaram!\n");
                }
                else{
                	tamanho = contarPessoas(Candidatos);
                	if(tamanho <3){
                		printf("| 1 - Automaticamente                  |\n");
	                    printf("| 2 - Manualmente                      |\n");
	                    printf("========================================\n");
	                    printf(": ");
	                    opcaobusca = escolherOpcao();
	                    printf("========================================\n");
	                    
	                    if(opcaobusca == 1){
	                        troca = 2;  // Sinaliza carregamento de candidatos
	                        Candidatos = CarregarFicheiro(Eleitores, Candidatos, &troca);
	                        if(troca == 2){
	                            printf("Candidato/os registrado/os com sucesso\n");
	                        }
	                        else if(troca == 0){
	                            printf("Introduza um ficheiro txt com os dados dos candidatos devidamente ordenados\n");
	                        }
	                    }
	                    else if(opcaobusca == 2){
	                        while(!idverifica){
	                            printf("ID do Candidato:  ");
	                            idgeral = escolherOpcao();
	                            idverifica = verificarID(Eleitores, Candidatos, idgeral);
	                            if(idverifica == 1){
	                                limparbuffer();
	                                printf("Nome do Candidato:  ");
	                                fgets(nomecandidato, sizeof(nomecandidato), stdin);
	                                nomecandidato[strcspn(nomecandidato,"\n")] = '\0';
	                                estadogeral = 0;
	                                
	                                Candidatos = inserirCandidato(Candidatos, idgeral, nomecandidato, estadogeral);
	                                printf("Candidato registrado com sucesso\n");
	                                idverifica = 0;
	                                break;	
	                            }
	                            else{
	                                printf("ID j� existente\n\n");
	                            }
	                        }
	                    }
	                    else{
	                        printf("Op��o Inv�lida!\n");
	                    }
					}
					else if(tamanho == 3){
	                	printf("Atingiu o limite de candidatos!\n");
					}
                }
                break;
                
            case 4:  // ELIMINAR CANDIDATO
                /**
                 * Remove candidato da lista por ID
                 * Bloqueado durante e ap��o vota��o
                 * Solicita ID, localiza e remove candidato
                 */
                if(votacao_iniciou == 5){
                    printf("A vota��o j� foi inicializada\n");
                }
                else if(votacao_iniciou == 7){
                    printf("As elei��es terminaram!\n");
                }
                else{
                    Candidatos = removerCandidato(Candidatos);
                }
                break;
                
            case 5:  // INICIAR VOTA��O
                /**
                 * FASE CR�TICA: Inicializa todo o processo de vota��o
                 * Pr�-condi��es:
                 *   1. Vota��o n�o iniciada anteriormente
                 *   2. Existem candidatos registrados
                 *   3. Existem eleitores registrados
                 * 
                 * Processo:
                 *   1. Define estado para "vota��o iniciada" (5)
                 *   2. Cria c�pia da lista de eleitores
                 *   3. Distribui eleitores aleatoriamente pelas 3 filas
                 */
                if(votacao_iniciou == 5){
                    printf("A vota��o j� foi inicializada\n");
                }
                else if(votacao_iniciou == 7){
                    printf("As elei��es terminaram!\n");
                }
                else if(votacao_iniciou != 5 && votacao_iniciou != 7){
                    if(Candidatos != NULL){
                        if((votacao_verifica = verificarInciarVoto(Eleitores)) == 0){
                            printf("N�o � poss�vel iniciar a vota��o\n");
                            break;
                        }
                        
                        votacao_iniciou = 5;  // Marca vota��o como iniciada
                        
                        Lista *lista_copia = NULL;
                        lista_copia = Copiarlista(lista_copia, Eleitores);  // Cria c�pia dos eleitores
                                    
                        while(lista_copia != NULL){
                            limite = rand() % 3 + 1;  // Gera n�mero aleat�rio (1-3)
                            
                            // Distribui eleitor para fila aleat�ria
                            lista_copia = inicializarVotacao(lista_copia, Eleitoresfila[n_filas - limite]);
                            limite--;
                            
                            if(limite == 0){
                                limite = 3;
                            }
                            if(lista_copia == NULL){
                                printf("Vota��o Inicializada\n");
                            }
                            
                        }
                    }
                    else{
                        printf("N�o h� candidatos para votar\n");
                        votacao_iniciou = 0;
                    }
                }
                break;
                
            case 6:  // DESISTIR DE VOTAR
                /**
                 * Permite que eleitor desista de votar ap�s entrar na fila
                 * S� dispon�vel durante vota��o ativa (estado 5)
                 * Processo:
                 *   1. Verifica filas, da �ltima para a primeira
                 *   2. Remove primeiro eleitor da primeira fila n�o vazia encontrada
                 *   3. Exibe mensagem informativa e libera mem�ria
                 */
                if(votacao_iniciou == 5){
                    Lista *removido = NULL;
                    limite = 3;
                    
                    do{
                        if((verifica_fila = verificarTodasFila(Eleitoresfila)) == 0){ 
                            printf("As filas est�o vazias\n");
                            break;
                        }
                        
                        if((verifica_fila = verificarFila(Eleitoresfila[n_filas - limite])) == 0){
                            limite--;
                        }
                        if((verifica_fila = verificarFila(Eleitoresfila[n_filas - limite])) == 1){
                            removido = desistirDeVotar(Eleitoresfila[n_filas - limite]);
                        }
                        if(removido){
                            removerEleitor(removido);
                            free(removido);
                            // Verifica se todas as filas est�o vazias (fim da vota��o)
	                        if((verifica_fila = verificarTodasFila(Eleitoresfila)) == 0){ 
	                            printf("As elei��es terminaram!\n");
	                            votacao_iniciou = 7;  // Marca vota��o como terminada
	                        }
                            break;
                        }
                    } while((verifica_fila = verificarFila(Eleitoresfila[n_filas - limite])) == 0);
                }
                else if(votacao_iniciou == 7){
                    printf("As elei��es terminaram!\n");
                }
                else{
                    printf("A vota��o ainda n�o foi inicializada\n");
                }
                break;
                
            case 7:  // VOTAR E IMPRIMIR PILHA
                /**
                 * FUNCIONALIDADE PRINCIPAL: Processa voto de um eleitor
                 * S� dispon�vel durante vota��o ativa (estado 5)
                 * Processo:
                 *   1. Verifica se h� filas n�o vazias
                 *   2. Encontra primeira fila n�o vazia (da �ltima para primeira)
                 *   3. Solicita ID do candidato
                 *   4. Atualiza estado do eleitor para "votou"
                 *   5. Processa voto na urna correspondente
                 *   6. Verifica se todas as filas est�o vazias (fim da vota��o)
                 */
                if(votacao_iniciou == 5){
                    if(Candidatos != NULL){
                        limite = 3;
                        
                        if((verifica_fila = verificarTodasFila(Eleitoresfila)) == 0){ 
                            printf("As filas est�o vazias\n");
                            break;
                        }
                        
                        do{
                            if((verifica_fila = verificarFila(Eleitoresfila[n_filas - limite])) == 0){
                                limite--;
                            }
                        } while((verifica_fila = verificarFila(Eleitoresfila[n_filas - limite])) == 0);
                            
                        if((verifica_fila = verificarFila(Eleitoresfila[n_filas - limite])) == 1){
                            printf("Identifique o candidato introduzindo o ID: ");
                            int idcandidato_escolha = escolherOpcao();
                            
                            // Processa voto na urna correspondente
                            Urna[n_filas - limite] = votar(Urna[n_filas - limite], Eleitoresfila[n_filas - limite], Eleitores, 
							Candidatos, n_filas - limite + 1, idcandidato_escolha, &votos_em_branco, &votos_nulos);
                            
                            // Verifica se todas as filas est�o vazias (fim da vota��o)
                            if((verifica_fila = verificarTodasFila(Eleitoresfila)) == 0){ 
                                printf("As elei��es terminaram!\n");
                                votacao_iniciou = 7;  // Marca vota��o como terminada
                            }
                            // Linha comentada: imprimirPilha(Urna[n_filas - limite]);
                        }
                    }
                    else{
                        printf("N�o h� candidatos para votar\n");
                    }
                }
                else if(votacao_iniciou == 7){
                    printf("As elei��es terminaram!\n");
                }
                else{
                    printf("A vota��o ainda n�o foi inicializada\n");
                }
                break;
                
            case 8:  // IMPRIMIR TAMANHO DAS FILAS
                /**
                 * Exibe n�mero de eleitores em cada fila
                 * S� dispon�vel durante vota��o ativa (estado 5)
                 */
                if(votacao_iniciou == 5){
                    imprimirTamanhoFilas(Eleitoresfila, n_filas);
                }
                else if(votacao_iniciou == 7){
                    printf("As elei��es terminaram!\n");
                }
                else{
                    printf("A vota��o ainda n�o foi inicializada\n");
                }
                break;
                
            case 9:  // IMPRIMIR FILAS DE ELEITORES
                /**
                 * Exibe detalhes de todos os eleitores em cada fila
                 * Mostra ID, nome e se j� votou
                 * S� dispon�vel durante vota��o ativa (estado 5)
                 */
                if(votacao_iniciou == 5){
                    imprimirTodasFilas(Eleitoresfila, n_filas);
                }
                else if(votacao_iniciou == 7){
                    printf("As elei��es terminaram!\n");
                }
                else{
                    printf("A vota��o ainda n�o foi inicializada\n");
                }
                break;
                
            case 10:  // RESULTADOS PARCIAIS
                /**
                 * Exibe os 3 candidatos mais votados at� o momento
                 * S� dispon�vel durante vota��o ativa (estado 5)
                 * Ap�s t�rmino, direciona para resultados finais
                 */
                if(votacao_iniciou == 5){
                    MostrarVotos(Candidatos);
                }
                else if(votacao_iniciou == 7){
                    printf("As elei��es terminaram!\nResultados finais disponiveis.\n");
                }
                else{
                    printf("A vota��o ainda n�o foi inicializada\n");
                }
                break;
                
            case 11:  // RESULTADOS FINAIS
                /**
                 * Exibe estat�sticas completas da elei��o
                 * S� dispon�vel ap�s t�rmino da vota��o (estado 7)
                 * Mostra:
                 *   - Total de eleitores
                 *   - Votos v�lidos, nulos e em branco
                 *   - Candidato vencedor
                 */
                if(votacao_iniciou == 5){
                    printf("As eleições ainda não terminaram!\n");
                }
                else if(votacao_iniciou == 7){
                    MostrarResultados(Eleitores, Candidatos, votos_em_branco, votos_nulos);
                    printf("========================================\n");
                    printf("Deseja iniciar um novo processo de eleição? (1 - SIM / 0 - NÃO)\n");
                    printf("========================================\n");
        			printf(": ");
                    opcaobusca = escolherOpcao();
                    if(opcaobusca == 1){
                    	reiniciarVotacao(Eleitores, Candidatos, Urna, Eleitoresfila, n_filas, &votos_em_branco, &votos_nulos);
                    	votacao_iniciou = 0;
					}
					else if (opcaobusca == 0){
						break;
					}
					else{
						printf("Opção Inválida!\n");
					}
                }
                else{
                    printf("A votação ainda não foi inicializada\n");
                }
                break;
                
            case 12:  // SAIR
                /**
                 * Encerra o programa
                 * Exibe mensagem de t�rmino
                 * Libera��o de mem�ria alocada (memory leak)
                 */
                printf("Programa Terminado!");
                if(Eleitores != NULL && Candidatos != NULL){
                	if((verifica_fila = verificarTodasFila(Eleitoresfila)) == 0){
                		liberarMemoria(Eleitores, Candidatos, Urna, Eleitoresfila, n_filas);
					}
				}
                break;
                
            default:  // OPÇÃO INVÁLIDA
                printf("Opção Inválida!\n");
        }
    } while(opcao != 12);  // Condição de saída do loop principal
    
    return 0;
}
