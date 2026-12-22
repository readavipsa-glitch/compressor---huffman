/* Huffman file compressor. Usage: huffman c|d input output */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    unsigned long freq;
    unsigned char ch;
    struct Node *left, *right;
} Node;

char codes[256][256];               /* codes['a'] = "010" etc. */

Node *newNode(unsigned char ch, unsigned long freq, Node *l, Node *r) {
    Node *n = malloc(sizeof(Node));
    if (!n) { perror("malloc"); exit(1); }
    n->ch = ch; n->freq = freq; n->left = l; n->right = r;
    return n;
}

/* Remove and return the node with the smallest frequency */
Node *takeSmallest(Node *list[], int *count) {
    int min = 0;
    for (int i = 1; i < *count; i++)
        if (list[i]->freq < list[min]->freq) min = i;
    Node *n = list[min];
    list[min] = list[--(*count)];
    return n;
}

Node *buildTree(unsigned long freq[]) {
    Node *list[256];
    int count = 0;
    for (int i = 0; i < 256; i++)
        if (freq[i]) list[count++] = newNode(i, freq[i], NULL, NULL);
    if (count == 0) return NULL;
    while (count > 1) {
        Node *a = takeSmallest(list, &count);
        Node *b = takeSmallest(list, &count);
        list[count++] = newNode(0, a->freq + b->freq, a, b);
    }
    return list[0];
}

void makeCodes(Node *n, char *path, int depth) {
    if (!n->left) {                             /* leaf */
        if (depth == 0) path[depth++] = '0';    /* only one unique byte */
        path[depth] = '\0';
        strcpy(codes[n->ch], path);
        return;
    }
    path[depth] = '0'; makeCodes(n->left, path, depth + 1);
    path[depth] = '1'; makeCodes(n->right, path, depth + 1);
}

void freeTree(Node *n) {
    if (!n) return;
    freeTree(n->left); freeTree(n->right); free(n);
}

void compress(FILE *in, FILE *out) {
    unsigned long freq[256] = {0};
    int c, bits = 0;
    unsigned char buffer = 0;
    char path[256];

    while ((c = fgetc(in)) != EOF) freq[c]++;
    fwrite(freq, sizeof(freq[0]), 256, out);    /* header */

    Node *root = buildTree(freq);
    if (!root) return;                          /* empty file */
    makeCodes(root, path, 0);

    rewind(in);
    while ((c = fgetc(in)) != EOF) {
        for (char *p = codes[c]; *p; p++) {
            buffer = (buffer << 1) | (*p - '0');
            if (++bits == 8) { fputc(buffer, out); bits = 0; buffer = 0; }
        }
    }
    if (bits) fputc(buffer << (8 - bits), out); /* pad last byte */
    freeTree(root);
}

void decompress(FILE *in, FILE *out) {
    unsigned long freq[256];
    if (fread(freq, sizeof(freq[0]), 256, in) != 256) {
        fprintf(stderr, "Invalid compressed file\n"); exit(1);
    }
    Node *root = buildTree(freq);
    if (!root) return;

    unsigned long total = root->freq, done = 0;
    Node *cur = root;
    int c;
    while (done < total && (c = fgetc(in)) != EOF) {
        for (int i = 7; i >= 0 && done < total; i--) {
            if (cur->left) cur = ((c >> i) & 1) ? cur->right : cur->left;
            if (!cur->left) { fputc(cur->ch, out); done++; cur = root; }
        }
    }
    if (done < total) fprintf(stderr, "Warning: file is truncated\n");
    freeTree(root);
}

int main(int argc, char *argv[]) {
    if (argc != 4 || (strcmp(argv[1], "c") && strcmp(argv[1], "d"))) {
        printf("Usage: %s c|d input output\n", argv[0]);
        return 1;
    }
    if (!strcmp(argv[2], argv[3])) { fprintf(stderr, "Input and output must differ\n"); return 1; }
    FILE *in = fopen(argv[2], "rb");
    if (!in) { perror(argv[2]); return 1; }
    FILE *out = fopen(argv[3], "wb");
    if (!out) { perror(argv[3]); return 1; }

    if (argv[1][0] == 'c') compress(in, out);
    else decompress(in, out);

    fclose(in); fclose(out);
    return 0;
}