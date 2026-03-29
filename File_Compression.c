#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Huffman ağacındaki tek bir düğümü temsil eder
struct Node {
    char data;
    unsigned freq;
    struct Node *left, *right;
};
// Yeni bir düğüm için bellek ayırır ve değerlerini başlatır
struct Node* createNode(char data, unsigned freq) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (!newNode) {
        fprintf(stderr, "Bellek tahsisi basarisiz oldu.\n");
        exit(EXIT_FAILURE);
    }
    newNode->data = data;
    newNode->freq = freq;
    newNode->left = newNode->right = NULL;
    return newNode;
}
// Kodları üretmek ve yazdırmak için Huffman ağacını yinelemeli olarak dolaşır
void printCodes(struct Node* root, int arr[], int top) {
    if (root->left) {
        arr[top] = 0;
        printCodes(root->left, arr, top + 1);
    }
    if (root->right) {
        arr[top] = 1;
        printCodes(root->right, arr, top + 1);
    }
    // Eğer bir yaprak düğümse, karakteri ve karşılık gelen kodu yazdırır
    if (!(root->left) && !(root->right)) {
        printf("Karakter: '%c' | Frekans: %d | Huffman Kodu: ", root->data, root->freq);
        for (int i = 0; i < top; ++i) {
            printf("%d", arr[i]);
        }
        printf("\n");
    }
}
// Dizi tabanlı bir sıralama yaklaşımı kullanarak Huffman ağacını oluşturur
void buildHuffmanTree(char data[], int freq[], int size) {
    struct Node* nodes[256];
    int nodeCount = size;
    for (int i = 0; i < size; ++i) {
        nodes[i] = createNode(data[i], freq[i]);
    }
    while (nodeCount > 1) {
        // Diziyi frekansa dayalı olarak artan sırada sıralar
        for (int i = 0; i < nodeCount - 1; i++) {
            for (int j = 0; j < nodeCount - i - 1; j++) {
                if (nodes[j]->freq > nodes[j + 1]->freq) {
                    struct Node* temp = nodes[j];
                    nodes[j] = nodes[j + 1];
                    nodes[j + 1] = temp;
                }
            }
        }
        // En düşük frekansa sahip iki düğümü çıkarır
        struct Node* left = nodes[0];
        struct Node* right = nodes[1];
        // Birleştirilmiş frekansa sahip bir ebeveyn düğüm oluşturur
        struct Node* parent = createNode('$', left->freq + right->freq);
        parent->left = left;
        parent->right = right;
        // İşlenen düğümleri yeni ebeveyn düğüm ile değiştirir
        nodes[0] = parent;
        for (int i = 1; i < nodeCount - 1; i++) {
            nodes[i] = nodes[i + 1];
        }
        nodeCount--;
    }
    // Kalan düğüm Huffman ağacının köküdür
    int arr[100], top = 0;
    printf("\n--- Huffman Kodlama Tablosu ---\n");
    printCodes(nodes[0], arr, top);
}
int main() {
    // Huffman ağacı oluşumunu göstermek için örnek veri.
    // Tam bir uygulamada, bu veri bir girdi dosyasından ayrıştırılacaktır.
    char arr[] = { 'a', 'b', 'c', 'd', 'e', 'f' };
    int freq[] = { 5, 9, 12, 13, 16, 45 };
    int size = sizeof(arr) / sizeof(arr[0]);
    printf("Huffman Sikistirma Algoritmasi Baslatiliyor...\n");
    buildHuffmanTree(arr, freq, size);
    return 0;
}