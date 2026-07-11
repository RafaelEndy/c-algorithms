/**
 * Arvore Binaria de Busca (BST) - para todo no, a subarvore esquerda so
 * tem valores menores e a direita so tem valores maiores.
 * Complexidade: O(log n) balanceada, O(n) no pior caso (degenerada).
 */

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode {
    int value;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

static TreeNode *tree_node_create(int value)
{
    TreeNode *node = malloc(sizeof(TreeNode));
    if (node == NULL) {
        fprintf(stderr, "Erro: falha ao alocar memoria.\n");
        exit(EXIT_FAILURE);
    }

    node->value = value;
    node->left  = NULL;
    node->right = NULL;
    return node;
}

/** Insere um valor na arvore, preservando a propriedade da BST. Valores duplicados sao ignorados. */
static TreeNode *tree_insert(TreeNode *root, int value)
{
    if (root == NULL) {
        return tree_node_create(value);
    }

    if (value < root->value) {
        root->left = tree_insert(root->left, value);
    } else if (value > root->value) {
        root->right = tree_insert(root->right, value);
    }

    return root;
}

static bool tree_search(const TreeNode *root, int value)
{
    if (root == NULL) {
        return false;
    }
    if (value == root->value) {
        return true;
    }
    return value < root->value ? tree_search(root->left, value)
                                : tree_search(root->right, value);
}

static TreeNode *tree_find_min(TreeNode *root)
{
    while (root != NULL && root->left != NULL) {
        root = root->left;
    }
    return root;
}

/** Remove um valor da arvore, tratando os casos de no folha, um filho e dois filhos. */
static TreeNode *tree_remove(TreeNode *root, int value)
{
    if (root == NULL) {
        return NULL;
    }

    if (value < root->value) {
        root->left = tree_remove(root->left, value);
    } else if (value > root->value) {
        root->right = tree_remove(root->right, value);
    } else {
        if (root->left == NULL) {
            TreeNode *right = root->right;
            free(root);
            return right;
        }
        if (root->right == NULL) {
            TreeNode *left = root->left;
            free(root);
            return left;
        }

        /* Dois filhos: substitui pelo sucessor (menor valor da subarvore direita). */
        TreeNode *successor = tree_find_min(root->right);
        root->value = successor->value;
        root->right = tree_remove(root->right, successor->value);
    }

    return root;
}

/** Percurso em ordem (esquerda, raiz, direita): imprime valores em ordem crescente. */
static void tree_print_in_order(const TreeNode *root)
{
    if (root == NULL) {
        return;
    }
    tree_print_in_order(root->left);
    printf("%d ", root->value);
    tree_print_in_order(root->right);
}

/** Percurso pre-ordem (raiz, esquerda, direita). */
static void tree_print_pre_order(const TreeNode *root)
{
    if (root == NULL) {
        return;
    }
    printf("%d ", root->value);
    tree_print_pre_order(root->left);
    tree_print_pre_order(root->right);
}

static void tree_free(TreeNode *root)
{
    if (root == NULL) {
        return;
    }
    tree_free(root->left);
    tree_free(root->right);
    free(root);
}

int main(void)
{
    TreeNode *root = NULL;
    const int values[] = {50, 30, 70, 20, 40, 60, 80};
    const int count = (int)(sizeof(values) / sizeof(values[0]));

    printf("=== Arvore Binaria de Busca ===\n\n");

    for (int i = 0; i < count; i++) {
        root = tree_insert(root, values[i]);
    }

    printf("Em ordem: ");
    tree_print_in_order(root);
    printf("\n");

    printf("Pre-ordem: ");
    tree_print_pre_order(root);
    printf("\n");

    printf("\nContem 40? %s\n", tree_search(root, 40) ? "sim" : "nao");
    printf("Contem 99? %s\n", tree_search(root, 99) ? "sim" : "nao");

    printf("\nRemovendo 30 (no com dois filhos)...\n");
    root = tree_remove(root, 30);
    printf("Em ordem apos remocao: ");
    tree_print_in_order(root);
    printf("\n");

    tree_free(root);
    return 0;
}