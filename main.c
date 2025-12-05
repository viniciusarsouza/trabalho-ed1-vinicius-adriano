#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char nome[50];
    int nivel;
    int dado;
    int iniciativaAtual;
} Personagem;

Personagem listaPersonagens[100];
int numPersonagens = 0;
int tipoOrdenacao = 0;

void trocar(Personagem *a, Personagem *b) {
    Personagem temp = *a;
    *a = *b;
    *b = temp;
}

void quickSort(Personagem arr[], int baixo, int alto) {
    if (baixo < alto) { 
        int pivo = arr[alto].iniciativaAtual;
        int i = (baixo - 1);

        for (int j = baixo; j < alto; j++) {
            if (arr[j].iniciativaAtual > pivo) {
                i++;
                trocar(&arr[i], &arr[j]);
            }
        }
        trocar(&arr[i + 1], &arr[alto]);
        int pi = i + 1;

        quickSort(arr, baixo, pi - 1);
        quickSort(arr, pi + 1, alto);
    }
}

void selectionSort(Personagem arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int indiceMaior = i;
        
        for (int j = i + 1; j < n; j++) {
            if (arr[j].iniciativaAtual > arr[indiceMaior].iniciativaAtual) {
                indiceMaior = j;
            }
        }
        
        if (indiceMaior != i) {
            trocar(&arr[i], &arr[indiceMaior]);
        }
    }
}

void ordenarPersonagens() {
    if (numPersonagens <= 1) {
        return;
    }
    
    if (tipoOrdenacao == 1) {
        quickSort(listaPersonagens, 0, numPersonagens - 1);
    } else if (tipoOrdenacao == 2) {
        selectionSort(listaPersonagens, numPersonagens);
    }
}

void gerarIniciativas() {
    if (numPersonagens == 0) {
        printf("Nenhum personagem cadastrado.\n");
        return;
    }

    srand(time(NULL));

    for (int i = 0; i < numPersonagens; i++) {
        int rolagem = (rand() % listaPersonagens[i].dado) + 1;
        listaPersonagens[i].iniciativaAtual = rolagem + listaPersonagens[i].nivel;
    }
    
    ordenarPersonagens();
}

void adicionarPersonagem() {
    if (numPersonagens >= 100) {
        printf("Limite de personagens atingido.\n");
        return;
    }

    Personagem novoPersonagem;

    printf("Digite o nome do personagem: ");
    scanf(" %[^\n]", novoPersonagem.nome);

    printf("Digite o nível do personagem: ");
    scanf("%d", &novoPersonagem.nivel);

    printf("Digite o dado de iniciativa: ");
    scanf("%d", &novoPersonagem.dado);

    novoPersonagem.iniciativaAtual = 0;

    listaPersonagens[numPersonagens] = novoPersonagem;
    numPersonagens++;

    printf("Personagem '%s' adicionado com sucesso!\n", novoPersonagem.nome);
}

int removerPersonagem() {
    if (numPersonagens == 0) {
        printf("Nenhum personagem cadastrado.\n");
        return 0;
    }

    printf("Digite o nome do personagem a ser removido: ");
    char nome[50];
    scanf(" %[^\n]", nome);

    for (int i = 0; i < numPersonagens; i++) {
        if (strcmp(listaPersonagens[i].nome, nome) == 0) {
            for (int j = i; j < numPersonagens - 1; j++) {
                listaPersonagens[j] = listaPersonagens[j + 1];
            }
            numPersonagens--;
            printf("Personagem '%s' removido com sucesso.\n", nome);
            return 1;
        }
    }
    printf("Personagem não encontrado.\n");
    return 0;
}

void listarPersonagens() {
    if (numPersonagens == 0) {
        printf("Nenhum personagem cadastrado.\n");
        return;
    }

    printf("\n=== Ordem de Iniciativa ===\n");
    for (int i = 0; i < numPersonagens; i++) {
        printf("%d. %s (Nível: %d, Dado: d%d, Iniciativa: %d)\n",
               i + 1,
               listaPersonagens[i].nome,
               listaPersonagens[i].nivel,
               listaPersonagens[i].dado,
               listaPersonagens[i].iniciativaAtual);
    }
    printf("\n");
}

void criarPersonagens() {
    const char* nomes[] = {
        "Aragorn", "Legolas", "Gimli", "Gandalf", "Frodo",
        "Samwise", "Meriadoc", "Peregrin", "Boromir", "Faramir",
        "Eowyn", "Eomer", "Theoden", "Arwen", "Elrond",
        "Galadriel", "Saruman", "Sauron", "Witch-King", "Lurtz",
        "Grima", "Treebeard", "Gollum", "Bilbo", "Thorin",
        "Balin", "Dwalin", "Fili", "Kili", "Oin",
        "Gloin", "Dori", "Nori", "Ori", "Bifur",
        "Bofur", "Bombur", "Radagast", "Glorfindel", "Celeborn",
        "Haldir", "Thranduil", "Bard", "Beorn", "Denethor",
        "Gothmog", "Shelob", "Grond", "Balrog", "Azog"
    };
    
    int niveis[] = {
        10, 9, 8, 15, 5,
        4, 4, 4, 9, 8,
        7, 8, 9, 10, 14,
        16, 14, 20, 12, 10,
        3, 11, 6, 7, 9,
        8, 8, 6, 6, 7,
        7, 5, 5, 5, 6,
        6, 6, 12, 11, 13,
        9, 10, 8, 10, 9,
        11, 15, 18, 16, 13
    };
    
    int dados[] = {
        20, 20, 20, 20, 20,
        20, 20, 20, 20, 20,
        20, 20, 20, 20, 20,
        20, 20, 20, 20, 20,
        20, 20, 20, 20, 20,
        20, 20, 20, 20, 20,
        20, 20, 20, 20, 20,
        20, 20, 20, 20, 20,
        20, 20, 20, 20, 20,
        20, 20, 20, 20, 20
    };
    
    if (numPersonagens + 50 > 100) {
        printf("Não há espaço suficiente para adicionar 50 personagens!\n");
        printf("Espaço disponível: %d personagens\n", 100 - numPersonagens);
        return;
    }
    
    for (int i = 0; i < 50; i++) {
        strcpy(listaPersonagens[numPersonagens].nome, nomes[i]);
        listaPersonagens[numPersonagens].nivel = niveis[i];
        listaPersonagens[numPersonagens].dado = dados[i];
        listaPersonagens[numPersonagens].iniciativaAtual = 0;
        
        numPersonagens++;
    }
    
    printf("\nPersonagens adicionados com sucesso!\n");
    printf("Total de personagens: %d\n", numPersonagens);
}

void menuPreparacao() {
    int opcao;
    
    do {
        printf("\n=== Preparação de Combate ===\n");
        printf("1. Adicionar personagem\n");
        printf("2. Listar personagens\n");
        printf("3. Remover personagem\n");
        printf("4. Iniciar combate\n");
        printf("5. Adicionar personagens automaticamente\n");
        printf("0. Voltar\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        printf("\n");
        
        switch(opcao) {
            case 1:
                adicionarPersonagem();
                break;
            case 2:
                listarPersonagens();
                break;
            case 3:
                removerPersonagem();
                break;
            case 4:
                if (numPersonagens == 0) {
                    printf("Adicione pelo menos um personagem antes de iniciar o combate!\n");
                } else {
                    return;
                }
                break;
            case 5:
                criarPersonagens();
                break;
            case 0:
                printf("Voltando...\n");
                return;
            default:
                printf("Opção inválida!\n");
        }
    } while(opcao != 4);
}

void menuCombate() {
    gerarIniciativas();
    listarPersonagens();
    
    int turno = 1;
    int opcao;
    
    do {
        printf("\n=== Turno %d ===\n", turno);
        printf("1. Adicionar personagem\n");
        printf("2. Remover personagem\n");
        printf("3. Avançar para o próximo turno\n");
        printf("0. Encerrar combate\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        printf("\n");
        
        switch(opcao) {
            case 1:
                adicionarPersonagem();
                if (numPersonagens > 0) {
                    int i = numPersonagens - 1;
                    int rolagem = (rand() % listaPersonagens[i].dado) + 1;
                    listaPersonagens[i].iniciativaAtual = rolagem + listaPersonagens[i].nivel;
                    printf("Iniciativa de %s: %d\n", listaPersonagens[i].nome, listaPersonagens[i].iniciativaAtual);
                    ordenarPersonagens();
                }
                break;
            case 2:
                removerPersonagem();
                break;
            case 3:
                turno++;
                printf("\n=== Avançando para o Turno %d ===\n", turno);
                gerarIniciativas();
                listarPersonagens();
                break;
            case 0:
                printf("Combate encerrado!\n");
                break;
            default:
                printf("Opção inválida!\n");
        }
    } while(opcao != 0);
}

int main() {
    int opcao;
    
    printf("=== Sistema de Iniciativa de Combate ===\n\n");
    
    do {
        printf("Escolha o método de ordenação:\n");
        printf("1. Quick Sort\n");
        printf("2. Selection Sort\n");
        printf("0. Sair\n");
        printf("Escolha: ");
        scanf("%d", &tipoOrdenacao);
        printf("\n");
        
        if (tipoOrdenacao == 1) {
            printf("Método selecionado: Quick Sort\n\n");
            menuPreparacao();
            
            if (numPersonagens > 0) {
                menuCombate();
            }
            
            printf("\nDeseja realizar outro combate? (1-Sim / 0-Não): ");
            scanf("%d", &opcao);
            
            if (opcao == 1) {
                for (int i = 0; i < numPersonagens; i++) {
                    listaPersonagens[i].iniciativaAtual = 0;
                }
            } else {
                break;
            }
            
        } else if (tipoOrdenacao == 2) {
            printf("Método selecionado: Selection Sort\n\n");
            menuPreparacao();
            
            if (numPersonagens > 0) {
                menuCombate();
            }
            
            printf("\nDeseja realizar outro combate? (1-Sim / 0-Não): ");
            scanf("%d", &opcao);
            
            if (opcao == 1) {
                for (int i = 0; i < numPersonagens; i++) {
                    listaPersonagens[i].iniciativaAtual = 0;
                }
            } else {
                break;
            }
            
        } else if (tipoOrdenacao == 0) {
            printf("Saindo...\n");
            break;
        } else {
            printf("Opção inválida!\n\n");
        }
        
    } while(1);
    
    return 0;
}