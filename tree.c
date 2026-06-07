#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Структура узла двоичного дерева поиска
typedef struct Node {
    int data;
    struct Node* left;
    struct Node* right;
} Node;

// Создание нового узла
Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation error!\n");
        exit(1);
    }
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Вставка узла в BST (сохранение порядка)
Node* insert(Node* root, int value) {
    if (root == NULL) {
        return createNode(value);
    }
    if (value < root->data) {
        root->left = insert(root->left, value);
    } else if (value > root->data) {
        root->right = insert(root->right, value);
    } else {
        printf("Node with value %d already exists.\n", value);
    }
    return root;
}

// Поиск узла с минимальным значением в поддереве (для удаления)
Node* findMin(Node* root) {
    if (root == NULL) return NULL;
    while (root->left != NULL)
        root = root->left;
    return root;
}

// Удаление узла из BST с сохранением порядка
Node* deleteNode(Node* root, int value) {
    if (root == NULL) {
        printf("Node with value %d not found.\n", value);
        return NULL;
    }
    
    if (value < root->data) {
        root->left = deleteNode(root->left, value);
    } else if (value > root->data) {
        root->right = deleteNode(root->right, value);
    } else {
        // Узел найден
        if (root->left == NULL) {
            Node* temp = root->right;
            free(root);
            printf("Node %d deleted.\n", value);
            return temp;
        } else if (root->right == NULL) {
            Node* temp = root->left;
            free(root);
            printf("Node %d deleted.\n", value);
            return temp;
        }
        // Узел с двумя потомками: находим минимальный в правом поддереве
        Node* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }
    return root;
}

// Горизонтальная рекурсивная отрисовка дерева (повёрнутое на 90°)
void printTree(Node *root, int space) {
    if (root == NULL) return;

    space += 10;

    printTree(root->right, space);

    printf("\n");
    for (int i = 10; i < space; i++) {
        printf(" ");
    }
    printf("%d\n", root->data);

    printTree(root->left, space);
}

// Вспомогательная функция для проверки уровня листьев
void checkLeavesLevel(Node* node, int depth, int* firstLeafDepth, bool* result) {
    if (node == NULL || !(*result)) return;
    
    // Если узел - лист
    if (node->left == NULL && node->right == NULL) {
        if (*firstLeafDepth == -1) {
            *firstLeafDepth = depth;
        } else if (depth != *firstLeafDepth) {
            *result = false;
        }
        return;
    }
    
    // Рекурсивный обход поддеревьев
    checkLeavesLevel(node->left, depth + 1, firstLeafDepth, result);
    checkLeavesLevel(node->right, depth + 1, firstLeafDepth, result);
}

// Функция проверки: все ли листья находятся на одном уровне
bool allLeavesOnSameLevel(Node* root) {
    if (root == NULL) {
        printf("Tree is empty. All leaves (none) are trivially on the same level.\n");
        return true;
    }
    int firstLeafDepth = -1;
    bool result = true;
    checkLeavesLevel(root, 0, &firstLeafDepth, &result);
    return result;
}

// Освобождение всей памяти дерева
void freeTree(Node* root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

// Очистка входного буфера
void clearInput() {
    while (getchar() != '\n');
}

// Главное меню
void printMenu() {
    printf("\n=== MENU ===\n");
    printf("1. Add node\n");
    printf("2. Visualize tree\n");
    printf("3. Delete node\n");
    printf("4. Check if all leaves are on the same level\n");
    printf("5. Exit\n");
    printf("Your choice: ");
}

int main() {
    Node* root = NULL;
    int choice, value;
    
    while (1) {
        printMenu();
        if (scanf("%d", &choice) != 1) {
            clearInput();
            continue;
        }
        
        switch (choice) {
            case 1:
                printf("Enter integer value to add: ");
                if (scanf("%d", &value) == 1) {
                    root = insert(root, value);
                } else {
                    printf("Invalid input.\n");
                    clearInput();
                }
                break;
                
            case 2:
                printf("\nHorizontal tree visualization (rotated):\n");
                if (root == NULL) {
                    printf("Tree is empty.\n");
                } else {
                    printTree(root, 0);
                    printf("\n");
                }
                break;
                
            case 3:
                printf("Enter value of node to delete: ");
                if (scanf("%d", &value) == 1) {
                    root = deleteNode(root, value);
                } else {
                    printf("Invalid input.\n");
                    clearInput();
                }
                break;
                
            case 4:
                if (allLeavesOnSameLevel(root)) {
                    printf("All leaves are on the same level.\n");
                } else {
                    printf("Leaves are on DIFFERENT levels.\n");
                }
                break;
                
            case 5:
                freeTree(root);
                printf("Program terminated. Memory freed.\n");
                return 0;
                
            default:
                printf("Invalid choice. Try again.\n");
                break;
        }
    }
    
    return 0;
}