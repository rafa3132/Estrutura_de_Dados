// funções básicas de entrada e saída, como printf() e scanf()
#include<stdio.h>
// oferece funções malloc() e free()
// malloc() para garantir espaço na memória para determinada variável
// free() para liberar a memória alocada pelo malloc()
// posteriormente é utilizado a função strtol() para converter um vetor de strings para inteiro
#include<stdlib.h>
// oferece a função isdigit(), que retorna true se o elemento for um digito númerico
// também oferece a função tolower() para tornar um char na sua versão minúsculo
#include<ctype.h> 
// oferece a função sleep(), que atrasa o fluco do programa em segundos
#include<unistd.h>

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
        printf("%d → ", lista->chave);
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

// mudança da função buscarElemento para retorna a posição
int buscarElementoPosicao(Lista *lista, int valor){
    int posicao = 0;
    while(lista!=NULL){
        posicao++;
        if(lista->chave == valor){
            return posicao;
        }
        lista = lista->prox;
    }
    return posicao + 1;
}

// ordena em ordem crescente um determinada lista encadeada
Lista* ordenarLista(Lista *lista){
    // tranforma a estrutura de encadeada em uma array comum
    int tamanho = tamanhoLista(lista), listaComum[tamanho];
    for(int i = 0; i < tamanho; i++){
        listaComum[i] = lista->chave;
        lista = lista->prox;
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

// função para excluir a primeira aparição do valor definido da lista encadeada
Lista* excluirPrimeiro(Lista *lista, int valorExcluir){
    Lista *aux = lista, *ant;
    // verifica se o valor não é nulo
    if(aux){
        // se não for nulo, verifica se o primeiro valor da lista é o valor definido, assim o apagando e retornando a referência do segundo valor
        if(aux->chave == valorExcluir){
            lista = lista->prox;
            free(aux);
            return lista;
        }

        // segundo caso, onde o primeiro não é o valor definido
        // enquanto aux não for nulo e o valor definido for diferente da chave da referência atual, a referência é guardada em outra variável para caso o próximo elemento da lista seja o valor definido, assim garantindo que sua ligação esteja com o próximo ao valor achado
        // quando a condição for falsa, ou achou o valor, ou não achou (auxiliar nulo)
        while(aux && aux->chave != valorExcluir){
            ant = aux;
            aux = aux->prox;
        }
        // verifica se o auxiliar não é nulo, pois se for nulo, significa que o loop while rodou até o fim, indicando que não achou o valor desejado na lista
        // se não nulo, atualiza a referência do próximo da referência anterior ao elemento achado para o próximo do elemento achado
        if(aux){
            ant->prox = aux->prox;
            free(aux);
        }

        return lista;
    }
}

// função para excluir todas as aparições do número definido na lista encadeada
Lista* excluirTodos(Lista *lista, int valorExcluir){
    Lista *aux, *ant;

    // primeiro loop para caso o primeiro valor seja o valor a excluir
    // se a lista que está sendo verificada não for nula
    while(lista){
        // a variável auxiliar receber a referência da lista para verificação
        aux = lista;
        // se a chave da referência for igual o valor a excluir
        if(aux->chave == valorExcluir){
            lista = aux->prox; // a refência da lista passa a ser o próximo da lista
            free(aux); // apaga o espaço da memória que guarda o elemento onde está o valor desejado
            continue; // continua com as verificações já que uma das tentativa verificou que o primeiro era o valor desejado
        }
        break; // se não, acaba com o loop, indicando que não existe o valor a excluir no primeiro elemento ou esvaziou a lista (caso todos elementos da lista sejam o valor a excluir)
    }

    // segundo loop para caso o primeiro valor da lista não seja o valor a excluir
    while(buscarElemento(lista, valorExcluir)){ // usa a função busca já definida para verificar se o valor ainda existe na lista existe
        if(aux->chave != valorExcluir){  // se a chave é difente do valor a excluir, passamos a atribuir uma variável que guarda a referência do elemento anterior ao verificado
            ant = aux;
            aux = aux->prox;
        }
        // posteriomente, verificamos se este auxiliar é o valor desejado
        if(aux && aux->chave == valorExcluir){ 
            ant->prox = aux->prox; // se sim, o anterior recebe a referência do próximo elemento ao verificado (auxiliar) 
            free(aux);
            aux = ant->prox; // o auxiliar passa a ser este próximo referenciado pelo anterior
        }
    }

    return lista;
}

// percorre pela lista verificando se seus respectivos valores são pares e contando, retornando a quantidade total de pares
int contaPares(Lista *lista){
    int contador = 0; 
    // verifica se a lista não é nula, isto é, se não andou por todos os valores
    while(lista){
        // verifica se a chave daquele elemento da lista dividido por 2 retorna 0, indicado que é par
        if(lista->chave % 2 == 0){
            contador++; // se sim, o contador recebe mais um
        }
        lista = lista->prox; // garante que cada elemento seja verificado, ou seja, percorre a lista
    }

    return contador;
}

// percorre pela lista verificando se seus respectivos valores são impares e contando, retornando a quantidade total de impares
int contaImpares(Lista *lista){
    int contador = 0;
    // verifica se a lista não é nula, isto é, se não andou por todos os valores
    while(lista){
        // verifica se a chave daquele elemento da lista dividido por 2 retorna 1 (todo número ímpar dividido por 2 retorna 1), indicado que é ímpar
        if(lista->chave % 2 != 0){
            contador++; // se sim, o contador recebe mais um
        }
        lista = lista->prox; // garante que cada elemento seja verificado, ou seja, percorre a lista
    }

    return contador;
}

int* transformaLista(Lista *lista){
    int *listaComum = malloc(tamanhoLista(lista) + sizeof(int)), contador = 0;
    while(lista){
        listaComum[contador] = lista->chave;
        lista = lista->prox;
        contador++;
    }

    return listaComum;
}

// programa principal que executa o algoritmo dentro do bloco para mostrar no terminal
/*int main(){
    Lista *l = NULL;
    printf("PROGRAMA LISTA ENCADEADA\n");
    printf("----------------------------\n");

    l = inserirValor(l, 1);
    l = inserirValor(l, 2);
    l = inserirValor(l, 3);
    l = inserirValor(l, 4);
    l = inserirValor(l, 5);

    printf("Lista:\n");
    mostrarLista(l);
    printf("\n%d está no meio", obterMeio(l)->chave);
    printf("\n");
    printf("%d Elemento(s)\n", tamanhoLista(l));

    printf("Quantidade de pares: %d", contaPares(l));
    printf("\nQuantidade de ímpares: %d", contaImpares(l));

    printf("\n\nLista Ordenada:\n");
    mostrarLista(ordenarLista(l));


    //printf("\nExclusão de valores:\n");
    //printf("6: ");
    //mostrarLista(excluirPrimeiro(l, 6));
    //printf("5: ");
    //mostrarLista(excluirPrimeiro(l, 5));

    printf("\nExclusão de todos:\n");
    printf("6: ");
    mostrarLista(excluirTodos(l, 6));
    
    int *listaComum = transformaLista(l), tamanho = tamanhoLista(l);

    for(int i = 0; i < tamanho; i++){
        printf("%d\n", listaComum[i]);
    }

    return 0;
}*/

int main(){
    Lista *lista = NULL;
    while(true){
        system("clear");
        printf("PROGRAMA LISTAS ENCADEADAS COM VALORES INTEIROS\n");
        printf("-----------------------------------------------\n");

        printf("\nOPÇÔES:\n");
        printf("  a) Adicionar elementos na lista\n");
        printf("  b) Buscar um elemento (primeira aparição)\n");
        printf("  c) Ordenar lista\n");
        printf("  d) Obter quantidade de pares e ímpares\n");
        printf("  e) Excluir elemento(s) da lista\n");
        printf("  f) Redefinir lista\n");
        printf("  g) Sair do programa\n\n");

        printf("Sua lista: ");
        mostrarLista(lista);
        printf("Quantidade de elementos: %d\n", tamanhoLista(lista));
        if(lista){
            printf("Elemento do meio: %d\n", obterMeio(lista)->chave);
        }

        printf("\nO que deseja fazer: ");
        char resposta;
        scanf("%s", &resposta);

        if(resposta == 'a'){
            char valorAdicionar[7], *fim;
            while(true){
                system("clear");

                printf("ADICIONAR ELEMENTOS NA LISTA\n");
                printf("----------------------------\n");
                
                printf("Sua lista: ");
                mostrarLista(lista);
                printf("Quantidade de elementos: %d\n", tamanhoLista(lista));

                printf("\n[!] Lembrando que os valores são colocados de trás para frente");
                printf("\n[!] Valores com letras consideram apenas os números antes da letra (exemplo: entra '1a4', adiciona '1')");
                printf("\n[!] Valores disponíveis no intervalo de [-999,999, 999,999]\n");
                printf("\nAdicione um valor ('q' para sair): ");

                scanf("%s", &valorAdicionar);


                if(valorAdicionar[0] == 'q'){
                    break;
                }
                else if(!isdigit((unsigned char)valorAdicionar[0])){
                    printf("\nValor '%s' invalido!\n", valorAdicionar);
                    sleep(2);
                    continue;
                    continue;
                }
                else {
                    long valor = strtol(valorAdicionar, &fim, 10);
                    if (valor > 999999 || valor < -999999){
                        printf("\nValor %d invalido!\n", (int)valor);
                        sleep(2);
                        continue;
                    }
                    lista = inserirValor(lista, (int)valor);
                }
            }
        }
        else if(resposta == 'b'){
            char valorBusca[7], *fim;
            int posicao;

            printf("- Qual valor deseja procurar ('q' para sair): ");
            scanf("%s", &valorBusca);

            if(valorBusca[0] == 'q'){
                continue;
            }

            long valorInt = strtol(valorBusca, &fim, 10);
            posicao = buscarElementoPosicao(lista, (int)valorInt);

            if(posicao == 0 || posicao > tamanhoLista(lista)){
                printf(" -> Valor não achado na lista\n");
                printf("\nPressione ENTER para continuar...\n");
                getchar();
                getchar();
            } else{
            printf(" -> O valor %d está na posição %d!\n", (int)valorInt, buscarElementoPosicao(lista, (int)valorInt));
            printf("\nPressione ENTER para continuar...\n");
            getchar();
            getchar();
            }
        }
        else if(resposta == 'c'){
            if(lista == NULL){
                printf("\nA lista está vazia, nada para ordenar!\n");
                sleep(2);
                continue;
            } else if (tamanhoLista(lista) == 1){
                printf("\nA lista tem somente um elemento, nada para ordenar!\n");
                sleep(2);
                continue;                
            }

            char respostaC;

            printf("\n- Como deseja ordenar:\n");
            printf("  1) Ordenar a lista original\n");
            printf("  2) Ver lista ordenada\n");

            printf("\nEscolha ('q' para sair): ");
            scanf("%s", &respostaC);

            if(respostaC == 'q'){
                continue;
            } else {
                if(respostaC == '1'){
                    lista = ordenarLista(lista);
                    printf("Ordenando lista...\n");
                    sleep(2);
                } 
                else if (respostaC == '2'){
                    printf(" -> Está é sua lista ordenada: ");
                    mostrarLista(ordenarLista(lista));
                    
                    printf("\nPressione ENTER para continuar...\n");
                    getchar();
                    getchar();
                }
            }
        }
        else if(resposta == 'd'){
            int quantidadeP = contaPares(lista), quantidadeI = contaImpares(lista);

            printf("-> Quantidade de pares: %d\n", quantidadeP);
            printf("-> Quantidade de impares: %d\n", quantidadeI);

            printf("\nPressione ENTER para continuar...\n");
            getchar();
            getchar();
        }
        else if(resposta == 'e'){
            if(lista == NULL){
                printf("\nA lista está vazia, nada para excluir!\n");
                sleep(2);
                continue;
            }

            int valorExcluir, respostaE;
            while(true){
                system("clear");

                printf("EXCLUIR ELEMENTOS DA LISTA\n");
                printf("--------------------------\n");

                printf("Sua lista: ");
                mostrarLista(lista);
                printf("Quantidade de elementos: %d\n", tamanhoLista(lista));

                printf("\nO que deseja fazer:\n");
                printf(" 1) Excluir primeira aparição\n");
                printf(" 2) Excluir todas aparição\n");
                printf(" 3) Sair\n");

                printf("\nEscolha: ");
                scanf("%s", &respostaE);

                if(respostaE == '1'){
                    printf("- Qual elemento deseja excluir: ");
                    scanf("%d", &valorExcluir);
                    if(buscarElementoPosicao(lista, valorExcluir) > tamanhoLista(lista)){
                        printf("\nO valor %d não está na lista!\n");
                        sleep(2);
                        continue;
                    } else {
                        printf("\nExcluindo o elemento %d...\n", valorExcluir);
                        sleep(2);
                        lista = excluirPrimeiro(lista, valorExcluir); 
                    }                   
                }
                else if(respostaE == '2'){
                    printf("- Qual elemento deseja excluir: ");
                    scanf("%d", &valorExcluir);
                    if(buscarElementoPosicao(lista, valorExcluir) > tamanhoLista(lista)){
                        printf("\nO valor %d não está na lista!\n");
                        sleep(2);
                        continue;
                    } else {
                        printf("\nExcluindo todos os elementos %d...\n", valorExcluir);
                        sleep(2);
                        lista = excluirTodos(lista, valorExcluir); 
                    }
                }
                else if(respostaE == '3'){
                    break;
                }
                
                if(lista == NULL){
                    system("clear");

                    printf("\nA lista está vazia, nada para excluir!\n");
                    sleep(2);

                    break;
                }
            }
        }
        else if(resposta == 'f'){
            if(lista != NULL){
                printf("Resetando lista...\n");
                sleep(2);
                
                lista = NULL;
            } else {
                printf("\nA lista já está vazia!\n");
                sleep(2);
            }
            
        }
        else if(resposta == 'g'){
            system("clear");
            char respostaFinal;

            printf("\nDeseja encerrar o programa('s' para sim)? ");
            scanf("%s", &respostaFinal);

            respostaFinal = (char)tolower((unsigned char) respostaFinal);
            if(respostaFinal == 's'){
                break;
            } else {
                printf("\nVoltando...\n");
                sleep(2);
                continue;
            }
        }
    }
    printf("\nEncerrando programa...\n");
    sleep(2);
    printf("Tchau!\n");

    return 0;
}

// 1. Contar os nós com chaves pares. [v]
// 2. Contar os nós com chaves ímpares. [v]
// 3. Faça um menu para as chamadas de funções simplesmente. [v]