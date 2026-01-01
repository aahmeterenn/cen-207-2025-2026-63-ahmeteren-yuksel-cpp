/**
 * @file algorithms.cpp
 * @brief Implementation of advanced algorithms
 *
 * Contains implementations for:
 * - Strongly Connected Components (Kosaraju's Algorithm)
 * - KMP Pattern Matching
 * - Huffman Coding
 * - B+ Tree
 * - Double Hashing
 *
 * @author Project Team
 * @date 2025
 */

#include "../header/algorithms.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* ============================================================================
 * STRONGLY CONNECTED COMPONENTS (SCC) - Kosaraju's Algorithm
 * ============================================================================ */

/**
 * @brief Create a new SCC graph
 */
SCCGraph* createSCCGraph(int capacity) {
    if (capacity <= 0) {
        return NULL;
    }

    SCCGraph* graph = (SCCGraph*)malloc(sizeof(SCCGraph));
    if (!graph) {
        return NULL;
    }

    graph->capacity = capacity;
    graph->nodeCount = 0;

    graph->adjList = (int**)calloc(capacity, sizeof(int*));
    graph->reverseAdjList = (int**)calloc(capacity, sizeof(int*));
    graph->adjSizes = (int*)calloc(capacity, sizeof(int));
    graph->revAdjSizes = (int*)calloc(capacity, sizeof(int));
    graph->adjCapacities = (int*)calloc(capacity, sizeof(int));
    graph->revAdjCapacities = (int*)calloc(capacity, sizeof(int));

    if (!graph->adjList || !graph->reverseAdjList || !graph->adjSizes ||
        !graph->revAdjSizes || !graph->adjCapacities || !graph->revAdjCapacities) {
        freeSCCGraph(graph);
        return NULL;
    }

    return graph;
}

/**
 * @brief Add a directed edge to the graph
 */
int addSCCEdge(SCCGraph* graph, int from, int to) {
    if (!graph || from < 0 || to < 0 || from >= graph->capacity || to >= graph->capacity) {
        return 0;
    }

    /* Update node count */
    if (from >= graph->nodeCount) {
        graph->nodeCount = from + 1;
    }
    if (to >= graph->nodeCount) {
        graph->nodeCount = to + 1;
    }

    /* Expand adjacency list if needed */
    if (graph->adjSizes[from] >= graph->adjCapacities[from]) {
        int newCap = graph->adjCapacities[from] == 0 ? 4 : graph->adjCapacities[from] * 2;
        int* newList = (int*)realloc(graph->adjList[from], newCap * sizeof(int));
        if (!newList) {
            return 0;
        }
        graph->adjList[from] = newList;
        graph->adjCapacities[from] = newCap;
    }

    /* Expand reverse adjacency list if needed */
    if (graph->revAdjSizes[to] >= graph->revAdjCapacities[to]) {
        int newCap = graph->revAdjCapacities[to] == 0 ? 4 : graph->revAdjCapacities[to] * 2;
        int* newList = (int*)realloc(graph->reverseAdjList[to], newCap * sizeof(int));
        if (!newList) {
            return 0;
        }
        graph->reverseAdjList[to] = newList;
        graph->revAdjCapacities[to] = newCap;
    }

    /* Add edges */
    graph->adjList[from][graph->adjSizes[from]++] = to;
    graph->reverseAdjList[to][graph->revAdjSizes[to]++] = from;

    return 1;
}

/**
 * @brief DFS helper for first pass (filling stack)
 */
static void sccDFS1(SCCGraph* graph, int node, int* visited, int* stack, int* stackTop) {
    visited[node] = 1;

    for (int i = 0; i < graph->adjSizes[node]; i++) {
        int neighbor = graph->adjList[node][i];
        if (!visited[neighbor]) {
            sccDFS1(graph, neighbor, visited, stack, stackTop);
        }
    }

    stack[(*stackTop)++] = node;
}

/**
 * @brief DFS helper for second pass (collecting components)
 */
static void sccDFS2(SCCGraph* graph, int node, int* visited, int* component, int* compSize) {
    visited[node] = 1;
    component[(*compSize)++] = node;

    for (int i = 0; i < graph->revAdjSizes[node]; i++) {
        int neighbor = graph->reverseAdjList[node][i];
        if (!visited[neighbor]) {
            sccDFS2(graph, neighbor, visited, component, compSize);
        }
    }
}

/**
 * @brief Find all strongly connected components using Kosaraju's algorithm
 */
SCCResult* findSCC(SCCGraph* graph) {
    if (!graph || graph->nodeCount == 0) {
        /* Return empty result for empty graph */
        SCCResult* result = (SCCResult*)malloc(sizeof(SCCResult));
        if (result) {
            result->components = NULL;
            result->componentSizes = NULL;
            result->componentCount = 0;
            result->capacity = 0;
        }
        return result;
    }

    int n = graph->nodeCount;
    int* visited = (int*)calloc(n, sizeof(int));
    int* stack = (int*)malloc(n * sizeof(int));
    int stackTop = 0;

    if (!visited || !stack) {
        free(visited);
        free(stack);
        return NULL;
    }

    /* First DFS pass - fill stack with finish times */
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            sccDFS1(graph, i, visited, stack, &stackTop);
        }
    }

    /* Reset visited for second pass */
    memset(visited, 0, n * sizeof(int));

    /* Allocate result structure */
    SCCResult* result = (SCCResult*)malloc(sizeof(SCCResult));
    if (!result) {
        free(visited);
        free(stack);
        return NULL;
    }

    result->capacity = n;
    result->componentCount = 0;
    result->components = (int**)malloc(n * sizeof(int*));
    result->componentSizes = (int*)malloc(n * sizeof(int));

    if (!result->components || !result->componentSizes) {
        free(visited);
        free(stack);
        freeSCCResult(result);
        return NULL;
    }

    int* tempComponent = (int*)malloc(n * sizeof(int));
    if (!tempComponent) {
        free(visited);
        free(stack);
        freeSCCResult(result);
        return NULL;
    }

    /* Second DFS pass - find SCCs */
    while (stackTop > 0) {
        int node = stack[--stackTop];
        if (!visited[node]) {
            int compSize = 0;
            sccDFS2(graph, node, visited, tempComponent, &compSize);

            /* Store component */
            result->components[result->componentCount] = (int*)malloc(compSize * sizeof(int));
            if (result->components[result->componentCount]) {
                memcpy(result->components[result->componentCount], tempComponent, compSize * sizeof(int));
                result->componentSizes[result->componentCount] = compSize;
                result->componentCount++;
            }
        }
    }

    free(visited);
    free(stack);
    free(tempComponent);

    return result;
}

/**
 * @brief Free SCC graph memory
 */
void freeSCCGraph(SCCGraph* graph) {
    if (!graph) {
        return;
    }

    if (graph->adjList) {
        for (int i = 0; i < graph->capacity; i++) {
            free(graph->adjList[i]);
        }
        free(graph->adjList);
    }

    if (graph->reverseAdjList) {
        for (int i = 0; i < graph->capacity; i++) {
            free(graph->reverseAdjList[i]);
        }
        free(graph->reverseAdjList);
    }

    free(graph->adjSizes);
    free(graph->revAdjSizes);
    free(graph->adjCapacities);
    free(graph->revAdjCapacities);
    free(graph);
}

/**
 * @brief Free SCC result memory
 */
void freeSCCResult(SCCResult* result) {
    if (!result) {
        return;
    }

    if (result->components) {
        for (int i = 0; i < result->componentCount; i++) {
            free(result->components[i]);
        }
        free(result->components);
    }

    free(result->componentSizes);
    free(result);
}

/**
 * @brief Get the number of nodes in a specific component
 */
int getComponentSize(const SCCResult* result, int componentIndex) {
    if (!result || componentIndex < 0 || componentIndex >= result->componentCount) {
        return -1;
    }
    return result->componentSizes[componentIndex];
}

/* ============================================================================
 * KMP PATTERN MATCHING ALGORITHM
 * ============================================================================ */

/**
 * @brief Compute the LPS (Longest Proper Prefix which is also Suffix) array
 */
int* computeLPSArray(const char* pattern, int patternLen) {
    if (!pattern || patternLen <= 0) {
        return NULL;
    }

    int* lps = (int*)calloc(patternLen, sizeof(int));
    if (!lps) {
        return NULL;
    }

    int len = 0;
    int i = 1;
    lps[0] = 0;

    while (i < patternLen) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }

    return lps;
}

/**
 * @brief Search for pattern in text using KMP algorithm
 */
KMPResult* kmpSearch(const char* text, const char* pattern) {
    if (!text || !pattern) {
        return NULL;
    }

    int textLen = (int)strlen(text);
    int patternLen = (int)strlen(pattern);

    KMPResult* result = (KMPResult*)malloc(sizeof(KMPResult));
    if (!result) {
        return NULL;
    }

    result->capacity = 16;
    result->matchCount = 0;
    result->positions = (int*)malloc(result->capacity * sizeof(int));

    if (!result->positions) {
        free(result);
        return NULL;
    }

    /* Handle empty pattern */
    if (patternLen == 0) {
        return result;
    }

    /* Handle empty text */
    if (textLen == 0) {
        return result;
    }

    int* lps = computeLPSArray(pattern, patternLen);
    if (!lps) {
        freeKMPResult(result);
        return NULL;
    }

    int i = 0;  /* Index for text */
    int j = 0;  /* Index for pattern */

    while (i < textLen) {
        if (pattern[j] == text[i]) {
            i++;
            j++;
        }

        if (j == patternLen) {
            /* Pattern found at index i - j */
            if (result->matchCount >= result->capacity) {
                result->capacity *= 2;
                int* newPos = (int*)realloc(result->positions, result->capacity * sizeof(int));
                if (!newPos) {
                    free(lps);
                    freeKMPResult(result);
                    return NULL;
                }
                result->positions = newPos;
            }
            result->positions[result->matchCount++] = i - j;
            j = lps[j - 1];
        } else if (i < textLen && pattern[j] != text[i]) {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }

    free(lps);
    return result;
}

/**
 * @brief Free KMP result memory
 */
void freeKMPResult(KMPResult* result) {
    if (!result) {
        return;
    }
    free(result->positions);
    free(result);
}

/**
 * @brief Check if pattern exists in text
 */
int kmpContains(const char* text, const char* pattern) {
    KMPResult* result = kmpSearch(text, pattern);
    if (!result) {
        return 0;
    }
    int found = result->matchCount > 0;
    freeKMPResult(result);
    return found;
}

/* ============================================================================
 * HUFFMAN CODING
 * ============================================================================ */

/**
 * @brief Create a Huffman node
 */
HuffmanNode* createHuffmanNode(unsigned char character, unsigned int frequency) {
    HuffmanNode* node = (HuffmanNode*)malloc(sizeof(HuffmanNode));
    if (!node) {
        return NULL;
    }
    node->character = character;
    node->frequency = frequency;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/**
 * @brief Min-heap for Huffman tree construction
 */
typedef struct {
    HuffmanNode** nodes;
    int size;
    int capacity;
} HuffmanMinHeap;

/**
 * @brief Create min-heap for Huffman
 */
static HuffmanMinHeap* createHuffmanHeap(int capacity) {
    HuffmanMinHeap* heap = (HuffmanMinHeap*)malloc(sizeof(HuffmanMinHeap));
    if (!heap) {
        return NULL;
    }
    heap->nodes = (HuffmanNode**)malloc(capacity * sizeof(HuffmanNode*));
    if (!heap->nodes) {
        free(heap);
        return NULL;
    }
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

/**
 * @brief Swap two Huffman nodes
 */
static void swapHuffmanNodes(HuffmanNode** a, HuffmanNode** b) {
    HuffmanNode* temp = *a;
    *a = *b;
    *b = temp;
}

/**
 * @brief Heapify for Huffman min-heap
 */
static void huffmanHeapify(HuffmanMinHeap* heap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < heap->size && heap->nodes[left]->frequency < heap->nodes[smallest]->frequency) {
        smallest = left;
    }
    if (right < heap->size && heap->nodes[right]->frequency < heap->nodes[smallest]->frequency) {
        smallest = right;
    }

    if (smallest != idx) {
        swapHuffmanNodes(&heap->nodes[idx], &heap->nodes[smallest]);
        huffmanHeapify(heap, smallest);
    }
}

/**
 * @brief Insert node into Huffman heap
 */
static void huffmanHeapInsert(HuffmanMinHeap* heap, HuffmanNode* node) {
    heap->nodes[heap->size] = node;
    int i = heap->size;
    heap->size++;

    while (i > 0 && heap->nodes[(i - 1) / 2]->frequency > heap->nodes[i]->frequency) {
        swapHuffmanNodes(&heap->nodes[i], &heap->nodes[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

/**
 * @brief Extract minimum from Huffman heap
 */
static HuffmanNode* huffmanHeapExtractMin(HuffmanMinHeap* heap) {
    if (heap->size == 0) {
        return NULL;
    }
    HuffmanNode* min = heap->nodes[0];
    heap->nodes[0] = heap->nodes[--heap->size];
    huffmanHeapify(heap, 0);
    return min;
}

/**
 * @brief Generate codes from Huffman tree
 */
static void generateHuffmanCodes(HuffmanNode* node, char* code, int depth, char** codes, int* codeLengths) {
    if (!node) {
        return;
    }

    if (!node->left && !node->right) {
        /* Leaf node */
        codes[node->character] = (char*)malloc(depth + 1);
        if (codes[node->character]) {
            memcpy(codes[node->character], code, depth);
            codes[node->character][depth] = '\0';
            codeLengths[node->character] = depth;
        }
        return;
    }

    if (node->left) {
        code[depth] = '0';
        generateHuffmanCodes(node->left, code, depth + 1, codes, codeLengths);
    }
    if (node->right) {
        code[depth] = '1';
        generateHuffmanCodes(node->right, code, depth + 1, codes, codeLengths);
    }
}

/**
 * @brief Compress data using Huffman coding
 */
HuffmanResult* huffmanCompress(const char* data, size_t dataLen) {
    if (!data || dataLen == 0) {
        return NULL;
    }

    /* Count frequencies */
    unsigned int freq[HUFFMAN_ALPHABET_SIZE] = {0};
    for (size_t i = 0; i < dataLen; i++) {
        freq[(unsigned char)data[i]]++;
    }

    /* Count unique characters */
    int uniqueCount = 0;
    for (int i = 0; i < HUFFMAN_ALPHABET_SIZE; i++) {
        if (freq[i] > 0) {
            uniqueCount++;
        }
    }

    if (uniqueCount == 0) {
        return NULL;
    }

    /* Create min heap */
    HuffmanMinHeap* heap = createHuffmanHeap(uniqueCount);
    if (!heap) {
        return NULL;
    }

    /* Insert nodes for each character */
    for (int i = 0; i < HUFFMAN_ALPHABET_SIZE; i++) {
        if (freq[i] > 0) {
            HuffmanNode* node = createHuffmanNode((unsigned char)i, freq[i]);
            if (node) {
                huffmanHeapInsert(heap, node);
            }
        }
    }

    /* Build Huffman tree */
    while (heap->size > 1) {
        HuffmanNode* left = huffmanHeapExtractMin(heap);
        HuffmanNode* right = huffmanHeapExtractMin(heap);

        HuffmanNode* internal = createHuffmanNode('\0', left->frequency + right->frequency);
        if (internal) {
            internal->left = left;
            internal->right = right;
            huffmanHeapInsert(heap, internal);
        }
    }

    HuffmanNode* root = huffmanHeapExtractMin(heap);
    free(heap->nodes);
    free(heap);

    /* Handle single character case */
    if (!root->left && !root->right) {
        HuffmanNode* internal = createHuffmanNode('\0', root->frequency);
        if (internal) {
            internal->left = root;
            root = internal;
        }
    }

    /* Generate codes */
    char** codes = (char**)calloc(HUFFMAN_ALPHABET_SIZE, sizeof(char*));
    int* codeLengths = (int*)calloc(HUFFMAN_ALPHABET_SIZE, sizeof(int));
    char tempCode[HUFFMAN_ALPHABET_SIZE];

    if (codes && codeLengths) {
        generateHuffmanCodes(root, tempCode, 0, codes, codeLengths);
    }

    /* Calculate compressed size */
    size_t totalBits = 0;
    for (size_t i = 0; i < dataLen; i++) {
        totalBits += codeLengths[(unsigned char)data[i]];
    }
    size_t compressedBytes = (totalBits + 7) / 8;

    /* Create compressed data */
    unsigned char* compressed = (unsigned char*)calloc(compressedBytes, 1);
    if (!compressed) {
        for (int i = 0; i < HUFFMAN_ALPHABET_SIZE; i++) {
            free(codes[i]);
        }
        free(codes);
        free(codeLengths);
        freeHuffmanTree(root);
        return NULL;
    }

    /* Encode data */
    size_t bitPos = 0;
    for (size_t i = 0; i < dataLen; i++) {
        char* code = codes[(unsigned char)data[i]];
        int codeLen = codeLengths[(unsigned char)data[i]];
        for (int j = 0; j < codeLen; j++) {
            if (code[j] == '1') {
                compressed[bitPos / 8] |= (1 << (7 - (bitPos % 8)));
            }
            bitPos++;
        }
    }

    /* Create result */
    HuffmanResult* result = (HuffmanResult*)malloc(sizeof(HuffmanResult));
    if (!result) {
        free(compressed);
        for (int i = 0; i < HUFFMAN_ALPHABET_SIZE; i++) {
            free(codes[i]);
        }
        free(codes);
        free(codeLengths);
        freeHuffmanTree(root);
        return NULL;
    }

    result->compressedData = compressed;
    result->compressedSize = compressedBytes;
    result->originalSize = dataLen;
    result->bitCount = totalBits;
    result->tree = root;
    result->codes = codes;
    result->codeLengths = codeLengths;

    return result;
}

/**
 * @brief Decompress Huffman-encoded data
 */
char* huffmanDecompress(const HuffmanResult* result) {
    if (!result || !result->tree || !result->compressedData) {
        return NULL;
    }

    char* decompressed = (char*)malloc(result->originalSize + 1);
    if (!decompressed) {
        return NULL;
    }

    HuffmanNode* current = result->tree;
    size_t outIdx = 0;
    size_t bitPos = 0;

    while (outIdx < result->originalSize && bitPos < result->bitCount) {
        int bit = (result->compressedData[bitPos / 8] >> (7 - (bitPos % 8))) & 1;
        bitPos++;

        if (bit == 0) {
            current = current->left;
        } else {
            current = current->right;
        }

        if (current && !current->left && !current->right) {
            decompressed[outIdx++] = current->character;
            current = result->tree;
        }
    }

    decompressed[result->originalSize] = '\0';
    return decompressed;
}

/**
 * @brief Free Huffman tree memory
 */
void freeHuffmanTree(HuffmanNode* node) {
    if (!node) {
        return;
    }
    freeHuffmanTree(node->left);
    freeHuffmanTree(node->right);
    free(node);
}

/**
 * @brief Free Huffman result memory
 */
void freeHuffmanResult(HuffmanResult* result) {
    if (!result) {
        return;
    }

    freeHuffmanTree(result->tree);
    free(result->compressedData);

    if (result->codes) {
        for (int i = 0; i < HUFFMAN_ALPHABET_SIZE; i++) {
            free(result->codes[i]);
        }
        free(result->codes);
    }

    free(result->codeLengths);
    free(result);
}

/**
 * @brief Get compression ratio
 */
double getCompressionRatio(const HuffmanResult* result) {
    if (!result || result->originalSize == 0) {
        return -1.0;
    }
    return (double)result->compressedSize / (double)result->originalSize;
}

/* ============================================================================
 * B+ TREE
 * ============================================================================ */

/**
 * @brief Create a new B+ tree node
 */
static BPlusNode* createBPlusNode(int order, int isLeaf) {
    BPlusNode* node = (BPlusNode*)malloc(sizeof(BPlusNode));
    if (!node) {
        return NULL;
    }

    node->keys = (int*)malloc((order - 1) * sizeof(int));
    node->keyCount = 0;
    node->isLeaf = isLeaf;
    node->next = NULL;

    if (isLeaf) {
        node->values = (void**)malloc(order * sizeof(void*));
        node->children = NULL;
    } else {
        node->children = (BPlusNode**)malloc(order * sizeof(BPlusNode*));
        node->values = NULL;
    }

    if (!node->keys || (isLeaf && !node->values) || (!isLeaf && !node->children)) {
        free(node->keys);
        free(node->values);
        free(node->children);
        free(node);
        return NULL;
    }

    return node;
}

/**
 * @brief Create a new B+ tree
 */
BPlusTree* createBPlusTree(int order) {
    if (order < 3) {
        order = BPLUS_ORDER;
    }

    BPlusTree* tree = (BPlusTree*)malloc(sizeof(BPlusTree));
    if (!tree) {
        return NULL;
    }

    tree->root = createBPlusNode(order, 1);  /* Start with leaf root */
    tree->order = order;
    tree->height = 1;
    tree->keyCount = 0;

    if (!tree->root) {
        free(tree);
        return NULL;
    }

    return tree;
}

/**
 * @brief Find leaf node for key
 */
static BPlusNode* findLeaf(const BPlusTree* tree, int key) {
    BPlusNode* node = tree->root;

    while (node && !node->isLeaf) {
        int i = 0;
        while (i < node->keyCount && key >= node->keys[i]) {
            i++;
        }
        node = node->children[i];
    }

    return node;
}

/**
 * @brief Search for a key in the B+ tree
 */
void* bplusSearch(const BPlusTree* tree, int key) {
    if (!tree || !tree->root) {
        return NULL;
    }

    BPlusNode* leaf = findLeaf(tree, key);
    if (!leaf) {
        return NULL;
    }

    for (int i = 0; i < leaf->keyCount; i++) {
        if (leaf->keys[i] == key) {
            return leaf->values[i];
        }
    }

    return NULL;
}

/**
 * @brief Split a leaf node
 */
static BPlusNode* splitLeaf(BPlusTree* tree, BPlusNode* leaf, int key, void* value, int* upKey) {
    int order = tree->order;
    int* tempKeys = (int*)malloc(order * sizeof(int));
    void** tempValues = (void**)malloc(order * sizeof(void*));

    if (!tempKeys || !tempValues) {
        free(tempKeys);
        free(tempValues);
        return NULL;
    }

    /* Copy all keys/values into temp arrays */
    int insertPos = 0;
    while (insertPos < leaf->keyCount && leaf->keys[insertPos] < key) {
        insertPos++;
    }

    for (int i = 0, j = 0; i < order; i++) {
        if (i == insertPos) {
            tempKeys[i] = key;
            tempValues[i] = value;
        } else {
            tempKeys[i] = leaf->keys[j];
            tempValues[i] = leaf->values[j];
            j++;
        }
    }

    /* Create new leaf */
    BPlusNode* newLeaf = createBPlusNode(order, 1);
    if (!newLeaf) {
        free(tempKeys);
        free(tempValues);
        return NULL;
    }

    /* Split keys between old and new leaf */
    int split = (order + 1) / 2;

    leaf->keyCount = split;
    for (int i = 0; i < split; i++) {
        leaf->keys[i] = tempKeys[i];
        leaf->values[i] = tempValues[i];
    }

    newLeaf->keyCount = order - split;
    for (int i = 0; i < newLeaf->keyCount; i++) {
        newLeaf->keys[i] = tempKeys[split + i];
        newLeaf->values[i] = tempValues[split + i];
    }

    /* Link leaves */
    newLeaf->next = leaf->next;
    leaf->next = newLeaf;

    *upKey = newLeaf->keys[0];

    free(tempKeys);
    free(tempValues);

    return newLeaf;
}

/**
 * @brief Insert into non-full leaf
 */
static int insertIntoLeaf(BPlusNode* leaf, int key, void* value) {
    int i = leaf->keyCount - 1;

    while (i >= 0 && leaf->keys[i] > key) {
        leaf->keys[i + 1] = leaf->keys[i];
        leaf->values[i + 1] = leaf->values[i];
        i--;
    }

    leaf->keys[i + 1] = key;
    leaf->values[i + 1] = value;
    leaf->keyCount++;

    return 1;
}

/**
 * @brief Insert a key-value pair into the B+ tree
 */
int bplusInsert(BPlusTree* tree, int key, void* value) {
    if (!tree || !tree->root) {
        return 0;
    }

    /* Find the leaf node */
    BPlusNode* leaf = findLeaf(tree, key);
    if (!leaf) {
        return 0;
    }

    /* Check for duplicate */
    for (int i = 0; i < leaf->keyCount; i++) {
        if (leaf->keys[i] == key) {
            leaf->values[i] = value;  /* Update existing */
            return 1;
        }
    }

    /* If leaf has room, insert directly */
    if (leaf->keyCount < tree->order - 1) {
        insertIntoLeaf(leaf, key, value);
        tree->keyCount++;
        return 1;
    }

    /* Leaf is full, need to split */
    /* This is a simplified version - full B+ tree implementation would handle propagation */
    int upKey;
    BPlusNode* newLeaf = splitLeaf(tree, leaf, key, value, &upKey);
    if (!newLeaf) {
        return 0;
    }

    /* If root was split, create new root */
    if (leaf == tree->root) {
        BPlusNode* newRoot = createBPlusNode(tree->order, 0);
        if (!newRoot) {
            return 0;
        }
        newRoot->keys[0] = upKey;
        newRoot->keyCount = 1;
        newRoot->children[0] = leaf;
        newRoot->children[1] = newLeaf;
        tree->root = newRoot;
        tree->height++;
    }

    tree->keyCount++;
    return 1;
}

/**
 * @brief Delete a key from the B+ tree
 */
int bplusDelete(BPlusTree* tree, int key) {
    if (!tree || !tree->root) {
        return 0;
    }

    BPlusNode* leaf = findLeaf(tree, key);
    if (!leaf) {
        return 0;
    }

    /* Find and remove key */
    int found = 0;
    int i;
    for (i = 0; i < leaf->keyCount; i++) {
        if (leaf->keys[i] == key) {
            found = 1;
            break;
        }
    }

    if (!found) {
        return 0;
    }

    /* Shift remaining keys */
    for (int j = i; j < leaf->keyCount - 1; j++) {
        leaf->keys[j] = leaf->keys[j + 1];
        leaf->values[j] = leaf->values[j + 1];
    }
    leaf->keyCount--;
    tree->keyCount--;

    return 1;
}

/**
 * @brief Perform range search on B+ tree
 */
void** bplusRangeSearch(const BPlusTree* tree, int minKey, int maxKey, int* resultCount) {
    if (!tree || !tree->root || !resultCount) {
        if (resultCount) *resultCount = 0;
        return NULL;
    }

    *resultCount = 0;

    /* Find starting leaf */
    BPlusNode* leaf = findLeaf(tree, minKey);
    if (!leaf) {
        return NULL;
    }

    /* Count results first */
    int count = 0;
    BPlusNode* current = leaf;
    while (current) {
        for (int i = 0; i < current->keyCount; i++) {
            if (current->keys[i] >= minKey && current->keys[i] <= maxKey) {
                count++;
            }
            if (current->keys[i] > maxKey) {
                break;
            }
        }
        if (current->keyCount > 0 && current->keys[current->keyCount - 1] > maxKey) {
            break;
        }
        current = current->next;
    }

    if (count == 0) {
        return NULL;
    }

    /* Allocate result array */
    void** results = (void**)malloc(count * sizeof(void*));
    if (!results) {
        return NULL;
    }

    /* Collect results */
    *resultCount = 0;
    current = leaf;
    while (current) {
        for (int i = 0; i < current->keyCount; i++) {
            if (current->keys[i] >= minKey && current->keys[i] <= maxKey) {
                results[(*resultCount)++] = current->values[i];
            }
            if (current->keys[i] > maxKey) {
                return results;
            }
        }
        current = current->next;
    }

    return results;
}

/**
 * @brief Get the height of the B+ tree
 */
int getBPlusTreeHeight(const BPlusTree* tree) {
    return tree ? tree->height : 0;
}

/**
 * @brief Get total key count in tree
 */
int getBPlusTreeKeyCount(const BPlusTree* tree) {
    return tree ? tree->keyCount : 0;
}

/**
 * @brief Free B+ tree node recursively
 */
static void freeBPlusNode(BPlusNode* node) {
    if (!node) {
        return;
    }

    if (!node->isLeaf && node->children) {
        for (int i = 0; i <= node->keyCount; i++) {
            freeBPlusNode(node->children[i]);
        }
    }

    free(node->keys);
    free(node->values);
    free(node->children);
    free(node);
}

/**
 * @brief Free B+ tree memory
 */
void freeBPlusTree(BPlusTree* tree) {
    if (!tree) {
        return;
    }
    freeBPlusNode(tree->root);
    free(tree);
}

/* ============================================================================
 * DOUBLE HASHING
 * ============================================================================ */

/**
 * @brief Create a new double hash table
 */
DoubleHashTable* createDoubleHashTable(int capacity) {
    if (capacity <= 0) {
        capacity = HASH_FILE_CAPACITY;
    }

    DoubleHashTable* table = (DoubleHashTable*)malloc(sizeof(DoubleHashTable));
    if (!table) {
        return NULL;
    }

    table->entries = (HashFileEntry*)calloc(capacity, sizeof(HashFileEntry));
    if (!table->entries) {
        free(table);
        return NULL;
    }

    table->capacity = capacity;
    table->size = 0;
    table->collisionCount = 0;
    table->probeCount = 0;

    return table;
}

/**
 * @brief Primary hash function
 */
unsigned int primaryHash(const char* key, int capacity) {
    if (!key) {
        return 0;
    }

    unsigned int hash = 0;
    while (*key) {
        hash = hash * 31 + (unsigned char)(*key);
        key++;
    }
    return hash % capacity;
}

/**
 * @brief Secondary hash function for double hashing
 */
unsigned int secondaryHash(const char* key, int capacity) {
    if (!key) {
        return 1;
    }

    unsigned int hash = 0;
    while (*key) {
        hash = hash * 37 + (unsigned char)(*key);
        key++;
    }

    /* Must be non-zero and coprime with capacity */
    unsigned int step = 1 + (hash % (capacity - 1));
    return step;
}

/**
 * @brief Insert a key-value pair into the hash table
 */
int doubleHashInsert(DoubleHashTable* table, const char* key, int value) {
    if (!table || !key || table->size >= table->capacity) {
        return 0;
    }

    unsigned int h1 = primaryHash(key, table->capacity);
    unsigned int h2 = secondaryHash(key, table->capacity);

    int i = 0;
    while (i < table->capacity) {
        unsigned int idx = (h1 + i * h2) % table->capacity;

        if (table->entries[idx].status == SLOT_EMPTY ||
            table->entries[idx].status == SLOT_DELETED) {
            /* Insert here */
            strncpy(table->entries[idx].key, key, HASH_KEY_MAX_LENGTH - 1);
            table->entries[idx].key[HASH_KEY_MAX_LENGTH - 1] = '\0';
            table->entries[idx].value = value;
            table->entries[idx].status = SLOT_OCCUPIED;
            table->size++;
            return 1;
        }

        if (table->entries[idx].status == SLOT_OCCUPIED &&
            strcmp(table->entries[idx].key, key) == 0) {
            /* Key exists, update value */
            table->entries[idx].value = value;
            return 1;
        }

        table->collisionCount++;
        i++;
    }

    return 0;  /* Table full */
}

/**
 * @brief Search for a key in the hash table
 */
int doubleHashSearch(DoubleHashTable* table, const char* key) {
    if (!table || !key) {
        return -1;
    }

    unsigned int h1 = primaryHash(key, table->capacity);
    unsigned int h2 = secondaryHash(key, table->capacity);

    int i = 0;
    while (i < table->capacity) {
        unsigned int idx = (h1 + i * h2) % table->capacity;
        table->probeCount++;

        if (table->entries[idx].status == SLOT_EMPTY) {
            return -1;  /* Not found */
        }

        if (table->entries[idx].status == SLOT_OCCUPIED &&
            strcmp(table->entries[idx].key, key) == 0) {
            return table->entries[idx].value;
        }

        i++;
    }

    return -1;  /* Not found after full probe */
}

/**
 * @brief Delete a key from the hash table
 */
int doubleHashDelete(DoubleHashTable* table, const char* key) {
    if (!table || !key) {
        return 0;
    }

    unsigned int h1 = primaryHash(key, table->capacity);
    unsigned int h2 = secondaryHash(key, table->capacity);

    int i = 0;
    while (i < table->capacity) {
        unsigned int idx = (h1 + i * h2) % table->capacity;

        if (table->entries[idx].status == SLOT_EMPTY) {
            return 0;  /* Not found */
        }

        if (table->entries[idx].status == SLOT_OCCUPIED &&
            strcmp(table->entries[idx].key, key) == 0) {
            table->entries[idx].status = SLOT_DELETED;
            table->size--;
            return 1;
        }

        i++;
    }

    return 0;
}

/**
 * @brief Get the load factor of the hash table
 */
double getLoadFactor(const DoubleHashTable* table) {
    if (!table || table->capacity == 0) {
        return 0.0;
    }
    return (double)table->size / (double)table->capacity;
}

/**
 * @brief Get the total collision count
 */
int getCollisionCount(const DoubleHashTable* table) {
    return table ? table->collisionCount : 0;
}

/**
 * @brief Get average probe count for searches
 */
double getAverageProbeCount(const DoubleHashTable* table) {
    if (!table || table->probeCount == 0) {
        return 0.0;
    }
    return (double)table->probeCount;
}

/**
 * @brief Free hash table memory
 */
void freeDoubleHashTable(DoubleHashTable* table) {
    if (!table) {
        return;
    }
    free(table->entries);
    free(table);
}
