#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LENGTH 45

int table_size = 5;
int product_count = 0;

typedef struct node
{
    char *word;
    struct node *left;
    struct node *right;
} node;

node **table;

bool add(char *word, bool increase);
bool check(char *word);
int hash(char *word, size_t len);
void print_tree(node *ptr, int spaces);
bool redimens(void);
bool cpy_node(node *ptr);
bool unload(node **list, int size);
void pop(node *ptr);
void read_text(char *buffer, int length);
void buffer_clean(void);

int main()
{
    table = calloc(table_size, sizeof(node));
    if (table == NULL) {
        return 1;
    }

    char *word = malloc(LENGTH);
    if (word == NULL) {
        return 1;
    }

    //INSERIR PALAVRAS NA BASE DE DADOS
    do {
        printf("\nTable_size = %d\n", table_size);
        printf("Insira uma palavra na base de dados (\"out\" para encerrar): ");
        read_text(word, LENGTH);

        if (strcmp(word, "out") != 0) {
            if (!add(word, true)) {
                unload(table, table_size);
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
    int answer;
    do {
        printf("\nDe qual valor hash gostaria de ver a arvore? 0 - %d (\"-1\" para encerrar)\n", table_size - 1);
        scanf("%d", &answer);

        if (answer >= 0) {
            if (answer < table_size){
                if (table[answer] == NULL) {
                    printf("\nNenhuma palavra na arvore %d!\n", answer);
                }
                else {
                    printf("\nArvore %d\n", answer);

                    print_tree(table[answer], 0);
                }
            }
            else {
                printf("Valor Invalido!");
            }
        }

        buffer_clean();
    } while (answer >= 0);

    //DESALOCAR MEMÓRIA
    if (!unload(table, table_size)) {
        return 3;
    }
    free(word);
    free(table);
    return 0;
}


bool add(char *word, bool increase) {
    double factor = product_count / (double) table_size;
    if (factor >= 0.7) {
        if (!redimens()) {
            return false;
        }
    }

    for (int i = 0, n = strlen(word); i < n; i++) {
        word[i] = tolower(word[i]);
    }

    int index = hash(word, strlen(word));

    node *n = malloc(sizeof(node));
    if (n == NULL) {
        return false;
    }

    n->left = NULL;
    n->right = NULL;
    n->word = malloc(strlen(word) + 1);
    if (n->word == NULL) {
        unload(table, table_size);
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

    if (increase)
        product_count++;

    return true;
}

bool check(char *word) {
    for (int i = 0, n = strlen(word); i < n; i++) {
        word[i] = tolower(word[i]);
    }

    int index = hash(word, strlen(word));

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

int hash(char *word, size_t len) {
    int sum = 0;
    for (int i = 0; i < len; i++) {
        sum += word[i] - 'a';
    }

    return sum % table_size;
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

bool redimens(void) {
    node **tmp_table = calloc(table_size, sizeof(node));
    if (tmp_table == NULL) {
        return false;
    }
    memcpy(tmp_table, table, table_size * sizeof(node));

    table_size *= 2;
    printf("\n%d ", table_size);
    table = realloc(table, table_size * sizeof(node));
    if (table == NULL) {
        return false;
    }

    for (int i = 0; i < table_size; i++) {
        table[i] = NULL;
    }

    for (int i = 0, n = table_size / 2; i < n; i++) {
        if (tmp_table[i] != NULL) {
            if (!cpy_node(tmp_table[i])) {
                return false;
            }
        }
    }

    unload(tmp_table, table_size / 2);
    printf("%d\n", table_size);
    return true;
}

bool cpy_node(node *ptr) {
    if (ptr == NULL) {
        return true;
    }

    cpy_node(ptr->left);
    cpy_node(ptr->right);

    if (!add(ptr->word, false)) {
        return false;
    }
    return true;
}

bool unload(node **list, int size) {
    for (int i = 0; i < size; i++) {
        if (list[i] != NULL) {
            pop(list[i]);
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


