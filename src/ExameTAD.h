typedef struct tempo Tempo;
typedef struct no Lista;
typedef struct nopilha NoPilha;
typedef struct pilha Pilha; 
typedef struct fila Fila;

//                Opera��esde fila                //

Fila *criarfila();
void inserirEleitorfila(Fila *Eleitoresfila, Lista *Eleitores);
void imprimirTodasFilas(Fila **Eleitoresfila, int limite);
void imprimirFila(Fila *Eleitoresfila);
void imprimirTamanhoFilas(Fila **Eleitoresfila, int limite);
int tamanhoFila(Fila *Eleitoresfila);
Lista *inicializarVotacao(Lista *Eleitores, Fila *Eleitoresfila);
Lista *desistirDeVotar(Fila *Eleitoresfila);

//                Opera��es de lista              //

Lista *registrar(int ID, const char *nome, int estado);
Lista *inserirCandidato(Lista *Candidatos, int ID, const char *nome, int estado);
Lista *inserirEleitor(Lista *Eleitores, int ID, const char *nome, int estado);
Lista *CarregarFicheiro(Lista *Eleitores, Lista *Candidatos, int *troca);
Lista *Atualizar(Lista *Eleitores);
Lista *removerCandidato(Lista *Candidatos);
Lista *Copiarlista(Lista *aux, Lista *Eleitores);
Lista *votou(Lista *Eleitores, Lista *aux);
Lista *OrdenarPorVotos(Lista *Candidatos);
void imprimirListaEleitores(Lista *Eleitores);
void MostrarVotos(Lista *Candidatos);

//                Opera��es de pilha               //

Pilha *criapilha();
NoPilha *registrarVoto (int ID, const char *nome, int Urna_n, int idcandidato, const char *nomecandidato);
Pilha *push(Pilha *Urna, Fila *Eleitoresfila, int Urna_n, int idcandidato, const char *nomecandidato);
Pilha *votar(Pilha *Urna, Fila *Eleitoresfila, Lista *Eleitores, Lista *Candidatos, int Urna_n, int idcandidato, int *votos_em_branco, int *votos_nulos);
void imprimirPilha(Pilha *Urna);

//                   Resultados                   //

void MostrarResultados(Lista *Eleitores, Lista *Candidatos, int votos_em_branco, int votos_nulos);

//                  Verifica��es                  //

int totalDeVotos(Lista *Candidatos);
int contarPessoas (Lista *Pessoas);
int verificarID(Lista *Eleitores, Lista *Candidatos, int idverifica);
int escolherOpcao();
int verificarinteiro(const char *string);
int verificarInciarVoto(Lista *Eleitores);
int verificarTodasFila(Fila **Eleitoresfila);
int verificarFila(Fila *Eleitoresfila);
int verificaVotos(Lista *Candidatos);
void removerEleitor(Lista *Eleitor);
void erro();
void vazia();
void vaziafila();
void vaziapilha();
void limparbuffer();
void reiniciarVotacao(Lista *Eleitores, Lista *Candidatos, Pilha **Urna, Fila **Eleitoresfila, int n_filas, int *votos_em_branco, int *votos_nulos);
void liberarMemoria(Lista *Eleitores, Lista *Candidatos, Pilha **Urna, Fila **Eleitoresfila, int n_filas);
Tempo guardarTempo(Tempo data_hora);
