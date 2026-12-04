// funções básicas de entrada e saída, como printf() e scanf()
#include<stdio.h>
// oferece funções malloc() e free()
// malloc() para garantir espaço na memória para determinada variável
// free() para liberar a memória alocada pelo malloc()
#include<stdlib.h> 

// estrutura (struct) chamada 'no' e que define os atributos de um elemento de lista encadeada
// typedef utilizado para definir um aliase (apelido) a estrutura e facilitar seu uso
typedef struct no{
    int chave; // chave do tipo inteiro e que representa o valor de um elemento da lista
    struct no *prox; // ponteiro do tipo da própria estrutura e que guarda o endereço do próximo elemento da lista
} Lista;

// aloca espaço na heap para estrutura de lista encadeada
// necessário para que cada elemento da lista tenha seu espaço armazenado sem ser apagado durante a execução do programa
Lista* iniciarElemento(Lista* no){
    no = (Lista*)malloc(sizeof(Lista)); // define o espaço dedicado a um novo nó na heap considerando o tamanho em Bytes do tipo Lista
    return no;
}

// função para inserir valores em uma lista encadeada
Lista* inserirValor(Lista *lista, int chave){
    Lista *no; // novo elemento
    no = iniciarElemento(no);
    no->chave = chave; // sua chave
    no->prox = lista; // referência do próximo elemento em relação ao novo

    return no;
}

// percorre os elemento da lista e conta uma unidade a cada passagem pela lista
int tamanhoLista(Lista *lista){
    int contador = 0;
    while(lista!=NULL){ // enquanto a lista percorrida elemento a elemento tiver um valor válido, conta mais um
        contador++; 
        lista = lista->prox;
    }
    return contador;
}

// imprimir na telas os elementos da lista, demonstrando a cadeia com setas e representando a referência final com 'NULL'
void mostrarLista(Lista *lista){
    while(lista!=NULL){ // enquanto a lista não for nula, isto é, tiver uma chave válida do tipo int, imprime os elementos
        printf("%d -> ", lista->chave);
        lista = lista->prox; // percorre elemento a elemento da lista
    }
    printf("NULL\n");
}

// retorna o elemento do meio da lista
Lista* obterMeio(Lista *lista){
    Lista *aux1 = lista, *aux2 = lista;
    if(tamanhoLista(lista) % 2 != 0){ // se a quantidade de elementos é ímpar, retorna o valor do meio da lista
        while(aux2->prox){ // verifica se o próximo do auxiliar que pula de dois em dois é nulo, se sim, o auxiliar um está no meio
            aux1 = aux1->prox;
            aux2 = aux2->prox->prox;
        }
    } else{ // se a quantidade de elemento é par, retorna o valor da esquerda do meio da lista
        while(aux2->prox->prox){ // verifica o próximo do próximo do aux 2, isto porque a lógica do anterior iria travar o código, já que a quantidade par de valores faz que o aux 2 fique no último em algum momento e o próximo após o nulo causa erro
            aux1 = aux1->prox; 
            aux2 = aux2->prox->prox;
        }
    }
    return aux1;
}

// busca pela primeira aparição de um elemento na lista e retorna sua referência
Lista* buscarElemento(Lista *lista, int valor){
    while(lista!=NULL){
        if(lista->chave == valor){
            return lista;
        }
        lista = lista->prox;
    }
    return NULL;
}

Lista* excluirPrimeiro(Lista *lista, int valorExcluir){
    Lista *aux = lista, *ant = NULL;
    if(aux!=NULL){
        if(aux->chave == valorExcluir){
            lista = aux->prox;
            free(aux);

            return lista;
        }
        while(aux && aux->chave != valorExcluir){
            ant = aux;
            aux = aux->prox;
        }
        ant->prox = aux->prox;
        free(aux);
    }

    return lista;
}

Lista* excluirTodos(Lista *lista, int valorExcluir){
    Lista *aux = lista, *ant = NULL;
    if(aux->chave == valorExcluir){
        ant = aux->prox;
        free(aux);
        aux = ant;
    }
    while(buscarElemento(lista, valorExcluir)){
        if(aux->chave == valorExcluir){
    
        }
    }
    return lista;
}

// ordena em ordem crescente um determinada lista encadeada
Lista* ordenarLista(Lista *lista){
    // tranforma a estrutura de encadeada em uma array comum
    int tamanho = tamanhoLista(lista), listaComum[tamanho];
    for(int i = 0; i < tamanho; i++){
        listaComum[i] = lista->chave;
        lista = lista->prox;
// 1. Contar os nós com chaves pares
    }

    // ordena inversamente os valores que estão no array
    int contador = tamanho - 2, aux; // delimita até onde o for irá rodar, isso é para sempre ir até o penúltimo da rodada, já que a verificação entre qual é o maior ocorre entre um valor e seu vizinho
    while(contador >= 0){
        for(int i = 0; i <= contador; i++){
            if(listaComum[i] < listaComum[i + 1]){ // se  número vizinho é maior, eles trocam
                aux = listaComum[i];
                listaComum[i] = listaComum[i + 1];
                listaComum[i + 1] = aux;
            }
        }
        contador--; // cada rodada subtrai um para controlar o for, isto porque cada rodada garante que o menor valor esteja no fim do array, cabendo a verificação do menor de cada rodada
    }

    // criando a lista encadeada a partir d alista comum ordenada invertida
    Lista *listaOrdenada = NULL;
    for(int i = 0; i < tamanho; i++){
        listaOrdenada = inserirValor(listaOrdenada, listaComum[i]);
    }

    return listaOrdenada;
}

// programa principal que executa o algoritmo dentro do bloco para mostrar no terminal
int main(){
    Lista *l = NULL;
    printf("PROGRAMA LISTA ENCADEADA\n");
    printf("----------------------------\n");

    l = inserirValor(l, 1);
    l = inserirValor(l, 2);
    l = inserirValor(l, 5);
    l = inserirValor(l, 3);
    l = inserirValor(l, 3);

    printf("Lista:\n");
    mostrarLista(l);
    printf("\n%d está no meio", obterMeio(l)->chave);
    printf("\n");
    printf("%d Elemento(s)\n", tamanhoLista(l));

    printf("\nLista Ordenada:\n");
    mostrarLista(ordenarLista(l));

    mostrarLista(excluir(l, 3));

    return 0;
}

// 1. Contar os nós com chaves pares.
// 2. Contar os nós com chaves ímpares.
// 3. Faça um menu para as chamadas de funções simplesmente.