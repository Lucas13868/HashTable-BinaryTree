#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE_ALPHABET 26
#define LENGTH 45

typedef struct node
{
    char *word;
    struct node *left;
    struct node *right;
} node;

node *table[SIZE_ALPHABET];

bool add(char *word);
bool check(char *word);
int hash(char *word);
void print_tree(node *ptr, int spaces);
bool unload(void);
void read_text(char *buffer, int length);
void buffer_clean(void);

int main()
{
    for (int i = 0; i < SIZE_ALPHABET; i++) {
        table[i] = NULL;
    }

    char *word = malloc(LENGTH);
    if (word == NULL) {
        return 1;
    }

    //INSERIR PALAVRAS NA BASE DE DADOS
    do {
        printf("Insira uma palavra na base de dados (\"out\" para encerrar): ");
        read_text(word, LENGTH);

        if (strcmp(word, "out") != 0) {
            if (!add(word)) {
                unload();
                return 2;
            }
        }

    } while (strcmp(word, "out") != 0);

    printf("\n");

    //PESQUISAR POR PALAVRAS ESPECÍFICAS
    do {
        printf("Qual nome gostaria de pesquisar? (\"out\" para encerrar)\n");
        read_text(word, LENGTH);

        if (strcmp(word, "out") != 0) {
            if (check(word)) {
                printf("%s esta' na base de dados! :D\n\n", word);
            }
            else {
                printf("%s NAO esta' na base de dados! :C\n\n", word);
            }
        }
    }while (strcmp(word, "out") != 0);

    //VISUALIZAR ÁRVORE DE DETERMINADA LETRA
    char answer;
    do {
        printf("\nDe qual letra gostaria de ver a arvore de palavras? (\"1\" para encerrar)\n");
        scanf("%c", &answer);

        if (answer != '1') {
            if (isalpha(answer)) {
                int index = tolower(answer) - 'a';
                if (table[index] == NULL) {
                    printf("\nNenhuma palavra na arvore %c!\n", toupper(answer));
                }
                else {
                    printf("\nArvore %c\n", toupper(answer));

                    print_tree(table[index], 0);
                }
            }
            else {
                printf("\nCaractere invalido!\n");
            }
        }

        buffer_clean();
    } while (answer != '1');

    //DESALOCAR MEMÓRIA
    if (!unload()) {
        return 3;
    }
    free(word);
    return 0;
}


bool add(char *word) {
    for (int i = 0, n = strlen(word); i < n; i++) {
        word[i] = tolower(word[i]);
    }

    int index = hash(word);

    node *n = malloc(sizeof(node));
    if (n == NULL) {
        return false;
    }

    n->left = NULL;
    n->right = NULL;
    n->word = malloc(strlen(word) + 1);
    if (n->word == NULL) {
        unload();
        return false;
    }
    strcpy(n->word, word);

    if (table[index] == NULL) {
        table[index] = n;
    }
    else {
        node *ptr = table[index];

        while (true) {
            int comparison = strcmp(word, ptr->word);

            if (comparison < 0) {
                if (ptr->left == NULL) {
                    ptr->left = n;
                    break;
                }

                ptr = ptr->left;
            }
            else {
                if (ptr->right == NULL) {
                    ptr->right = n;
                    break;
                }

                ptr = ptr->right;
            }
        }
    }

    return true;
}

bool check(char *word) {
    for (int i = 0, n = strlen(word); i < n; i++) {
        word[i] = tolower(word[i]);
    }

    int index = hash(word);

    if (table[index] != NULL) {
        if (strcmp(table[index]->word, word) == 0) {
            return true;
        }

        node *ptr = table[index];

        while (ptr != NULL) {
            int comparison = strcmp(word, ptr->word);

            if (comparison < 0) {
                ptr = ptr->left;
            }
            else if (comparison > 0){
                ptr = ptr->right;
            }
            else {
                return true;
            }
        }
    }

    return false;
}

int hash(char *word) {
    return word[0] - 'a';
}

void print_tree(node *ptr, int spaces) {
    if (ptr == NULL) {
        return;
    }

    for (int i = 0; i < spaces; i++) {
        printf("  ");
    }
    if (ptr->left != NULL || ptr->right != NULL) {
        printf("%s:\n", ptr->word);
    }
    else {
        printf("%s / \n", ptr->word);
    }


    print_tree(ptr->left, spaces + 1);
    print_tree(ptr->right, spaces + 1);
}

bool unload(void) {
    for (int i = 0; i < SIZE_ALPHABET; i++) {
        if (table[i] != NULL) {
            pop(table[i]);
        }
    }

    return true;
}

void pop(node *ptr) {
    if (ptr == NULL) {
        return;
    }

    pop(ptr->left);
    pop(ptr->right);

    free(ptr->word);
    free(ptr);
}

void read_text(char *buffer, int length) {
    fgets(buffer, length + 1, stdin);
    strtok(buffer, "\n");
}

void buffer_clean(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}


