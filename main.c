#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

typedef struct{
    int matricula;
    float salario;
    char nome[50];
} Professores;

typedef struct{
    int matricula, ano_ingresso;
    char nome[50], curso[30];
} Alunos;

typedef struct{
    int tipo; // 1- Professor, 2- Aluno
    void *dados;
} Escola;

int obter_matricula(Escola p) {
    if (p.tipo == 1) {
        return ((Professores*)p.dados)->matricula;
    } else if (p.tipo == 2) {
        return ((Alunos*)p.dados)->matricula;
    }
    return -1;
}


void Inserir(Escola *vet, int *tamanho, void *info, int tipo) {
    if (*tamanho >= 300) {
        printf("A lista está cheia!\n");
        return;
    }
    
    for (int i = *tamanho; i > 0; i--) {
        vet[i] = vet[i - 1];
    }
    
    vet[0].tipo = tipo;
    vet[0].dados = info;
    (*tamanho)++;
    
    printf("Cadastro realizado com sucesso!\n");
}


void remover_nova_linha(char *str) {
    str[strcspn(str, "\n")] = '\0';
}

int main() {
    setlocale(LC_ALL, "Portuguese");

    Escola vet[300];
    int tamanho = 0;
    int opcao;

    do {
        printf("\n================ MENU ================\n");
        printf("1. Inserir uma pessoa na lista\n");
        printf("2. Remover uma pessoa pela matricula\n");
        printf("3. Buscar uma pessoa pela matricula\n");
        printf("4. Contar numero de alunos de um curso\n");
        printf("5. Imprimir professores de maior salario\n");
        printf("6. Sair\n");
        printf("======================================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1: {
                int tipo;
                printf("\nQual o tipo de cadastro? (1- Professor, 2- Aluno): ");
                scanf("%d", &tipo);
                getchar();

                if (tipo == 1) {
                    Professores *p = (Professores*) malloc(sizeof(Professores));
                    printf("Matricula: ");
                    scanf("%d", &p->matricula);
                    getchar();
                    
                    printf("Nome: ");
                    fgets(p->nome, 50, stdin);
                    remover_nova_linha(p->nome);
                    
                    printf("Salario: ");
                    scanf("%f", &p->salario);
                    
                    Inserir(vet, &tamanho, p, tipo);
                    
                } else if (tipo == 2) {
                    Alunos *a = (Alunos*) malloc(sizeof(Alunos));
                    printf("Matricula: ");
                    scanf("%d", &a->matricula);
                    getchar();
                    
                    printf("Nome: ");
                    fgets(a->nome, 50, stdin);
                    remover_nova_linha(a->nome);
                    
                    printf("Curso: ");
                    fgets(a->curso, 30, stdin);
                    remover_nova_linha(a->curso);
                    
                    printf("Ano de Ingresso: ");
                    scanf("%d", &a->ano_ingresso);
                    
                    Inserir(vet, &tamanho, a, tipo);
                } else {
                    printf("Tipo invalido.\n");
                }
                break;
            }
            case 2: {
                int mat, encontrado = 0;
                printf("\nDigite a matricula para remover: ");
                scanf("%d", &mat);
                
                for (int i = 0; i < tamanho; i++) {
                    if (obter_matricula(vet[i]) == mat) {
                        free(vet[i].dados);
                        
                        for (int j = i; j < tamanho - 1; j++) {
                            vet[j] = vet[j + 1];
                        }
                        tamanho--;
                        encontrado = 1;
                        printf("Matricula %d removida com sucesso.\n", mat);
                        break;
                    }
                }
                if (!encontrado) printf("Matricula nao encontrada.\n");
                break;
            }
            case 3: {
                int mat, encontrado = 0;
                printf("\nDigite a matricula para buscar: ");
                scanf("%d", &mat);
                
                for (int i = 0; i < tamanho; i++) {
                    if (obter_matricula(vet[i]) == mat) {
                        printf("\n--- Dados da Pessoa ---\n");
                        if (vet[i].tipo == 1) {
                            Professores *p = (Professores*)vet[i].dados;
                            printf("Tipo: Professor\nNome: %s\nMatricula: %d\nSalario: R$ %.2f\n", p->nome, p->matricula, p->salario);
                        } else {
                            Alunos *a = (Alunos*)vet[i].dados;
                            printf("Tipo: Aluno\nNome: %s\nMatricula: %d\nCurso: %s\nAno Ingresso: %d\n", a->nome, a->matricula, a->curso, a->ano_ingresso);
                        }
                        encontrado = 1;
                        break;
                    }
                }
                if (!encontrado) printf("Matricula nao encontrada.\n");
                break;
            }
            case 4: {
                char curso_busca[30];
                int cont = 0;
                printf("\nDigite o nome do curso: ");
                fgets(curso_busca, 30, stdin);
                remover_nova_linha(curso_busca);
                
                for (int i = 0; i < tamanho; i++) {
                    if (vet[i].tipo == 2) {
                        Alunos *a = (Alunos*)vet[i].dados;
                        if (strcmp(a->curso, curso_busca) == 0) { 
                            cont++;
                        }
                    }
                }
                printf("Numero de alunos no curso '%s': %d\n", curso_busca, cont);
                break;
            }
            case 5: {
                float maior_salario = -1.0;
                
                for (int i = 0; i < tamanho; i++) {
                    if (vet[i].tipo == 1) {
                        Professores *p = (Professores*)vet[i].dados;
                        if (p->salario > maior_salario) {
                            maior_salario = p->salario;
                        }
                    }
                }
                
                if (maior_salario == -1.0) {
                    printf("\nNenhum professor cadastrado no sistema.\n");
                } else {
                    printf("\n--- Professor(es) com Maior Salario (R$ %.2f) ---\n", maior_salario);
                    for (int i = 0; i < tamanho; i++) {
                        if (vet[i].tipo == 1) {
                            Professores *p = (Professores*)vet[i].dados;
                            if (p->salario == maior_salario) {
                                printf("- %s (Matricula: %d)\n", p->nome, p->matricula);
                            }
                        }
                    }
                }
                break;
            }
            case 6: {
                for (int i = 0; i < tamanho; i++) {
                    free(vet[i].dados);
                }
                printf("Encerrando o programa...\n");
                break;
            }
            default:
                printf("Opcão inválida! Tente novamente.\n");
        }
    } while (opcao != 6);

    return 0;
}