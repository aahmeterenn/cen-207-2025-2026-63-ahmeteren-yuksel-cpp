/**
 * @file algorithms.h
 * @brief Advanced algorithms library for data structures and algorithms
 *
 * This header file contains declarations for:
 * - Strongly Connected Components (SCC) using Kosaraju's Algorithm
 * - KMP Pattern Matching Algorithm
 * - Huffman Coding for compression/decompression
 * - B+ Tree for file indexing
 * - Double Hashing for file operations
 *
 * @author Project Team
 * @date 2025
 */

#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * STRONGLY CONNECTED COMPONENTS (SCC) - Kosaraju's Algorithm
 * Use-Case: Network cluster analysis tool
 * ============================================================================ */

/**
 * @def SCC_MAX_NODES
 * @brief Maximum number of nodes in SCC graph
 */
#define SCC_MAX_NODES 1000

/**
 * @struct SCCGraph
 * @brief Directed graph structure for SCC computation
 *
 * This structure represents a directed graph using adjacency lists,
 * with a reverse graph for Kosaraju's algorithm.
 */
typedef struct SCCGraph {
    int** adjList;           /**< Adjacency list for each node */
    int** reverseAdjList;    /**< Reverse adjacency list for Kosaraju's */
    int* adjSizes;           /**< Number of neighbors per node */
    int* revAdjSizes;        /**< Number of reverse neighbors */
    int* adjCapacities;      /**< Capacity of each adjacency list */
    int* revAdjCapacities;   /**< Capacity of each reverse adjacency list */
    int nodeCount;           /**< Total number of nodes */
    int capacity;            /**< Maximum capacity for nodes */
} SCCGraph;

/**
 * @struct SCCResult
 * @brief Result structure for SCC computation
 *
 * Contains arrays of strongly connected components found in the graph.
 */
typedef struct SCCResult {
    int** components;        /**< Array of component arrays */
    int* componentSizes;     /**< Size of each component */
    int componentCount;      /**< Total number of SCCs */
    int capacity;            /**< Allocated capacity */
} SCCResult;

/**
 * @brief Create a new SCC graph
 * @param capacity Maximum number of nodes
 * @return Pointer to created graph, or NULL on failure
 */
SCCGraph* createSCCGraph(int capacity);

/**
 * @brief Add a directed edge to the graph
 * @param graph Pointer to graph
 * @param from Source node
 * @param to Destination node
 * @return 1 on success, 0 on failure
 */
int addSCCEdge(SCCGraph* graph, int from, int to);

/**
 * @brief Find all strongly connected components using Kosaraju's algorithm
 * @param graph Pointer to graph
 * @return Pointer to SCC result, or NULL on failure
 */
SCCResult* findSCC(SCCGraph* graph);

/**
 * @brief Free SCC graph memory
 * @param graph Pointer to graph
 */
void freeSCCGraph(SCCGraph* graph);

/**
 * @brief Free SCC result memory
 * @param result Pointer to result
 */
void freeSCCResult(SCCResult* result);

/**
 * @brief Get the number of nodes in a specific component
 * @param result SCC result
 * @param componentIndex Index of the component
 * @return Number of nodes, or -1 if invalid
 */
int getComponentSize(const SCCResult* result, int componentIndex);

/* ============================================================================
 * KMP PATTERN MATCHING ALGORITHM
 * Use-Case: Efficient text pattern search tool
 * ============================================================================ */

/**
 * @struct KMPResult
 * @brief Result structure for KMP pattern matching
 *
 * Contains all positions where the pattern was found in the text.
 */
typedef struct KMPResult {
    int* positions;          /**< Array of match positions */
    int matchCount;          /**< Number of matches found */
    int capacity;            /**< Allocated capacity */
} KMPResult;

/**
 * @brief Compute the Longest Proper Prefix which is also Suffix (LPS) array
 * @param pattern Pattern string
 * @param patternLen Length of pattern
 * @return Pointer to LPS array, or NULL on failure
 */
int* computeLPSArray(const char* pattern, int patternLen);

/**
 * @brief Search for pattern in text using KMP algorithm
 * @param text Text to search in
 * @param pattern Pattern to find
 * @return Pointer to KMP result, or NULL on failure
 */
KMPResult* kmpSearch(const char* text, const char* pattern);

/**
 * @brief Free KMP result memory
 * @param result Pointer to result
 */
void freeKMPResult(KMPResult* result);

/**
 * @brief Check if pattern exists in text (simple boolean check)
 * @param text Text to search in
 * @param pattern Pattern to find
 * @return 1 if found, 0 if not found
 */
int kmpContains(const char* text, const char* pattern);

/* ============================================================================
 * HUFFMAN CODING - Compression/Decompression
 * Use-Case: Text compression/decompression tool
 * ============================================================================ */

/**
 * @def HUFFMAN_ALPHABET_SIZE
 * @brief Size of the alphabet for Huffman coding (256 for ASCII)
 */
#define HUFFMAN_ALPHABET_SIZE 256

/**
 * @struct HuffmanNode
 * @brief Node in the Huffman tree
 *
 * Represents either a leaf (with character) or internal node.
 */
typedef struct HuffmanNode {
    unsigned char character; /**< Character (valid for leaf nodes) */
    unsigned int frequency;  /**< Frequency of character or sum of children */
    struct HuffmanNode* left;  /**< Left child (code bit 0) */
    struct HuffmanNode* right; /**< Right child (code bit 1) */
} HuffmanNode;

/**
 * @struct HuffmanResult
 * @brief Result of Huffman compression
 *
 * Contains compressed data and tree for decompression.
 */
typedef struct HuffmanResult {
    unsigned char* compressedData; /**< Compressed bit stream */
    size_t compressedSize;         /**< Size of compressed data in bytes */
    size_t originalSize;           /**< Original data size */
    size_t bitCount;               /**< Actual number of bits used */
    HuffmanNode* tree;             /**< Huffman tree for decompression */
    char** codes;                  /**< Character codes (256 entries) */
    int* codeLengths;              /**< Code bit lengths */
} HuffmanResult;

/**
 * @brief Create a Huffman node
 * @param character Character for leaf node
 * @param frequency Frequency of character
 * @return Pointer to created node, or NULL on failure
 */
HuffmanNode* createHuffmanNode(unsigned char character, unsigned int frequency);

/**
 * @brief Compress data using Huffman coding
 * @param data Data to compress
 * @param dataLen Length of data
 * @return Pointer to compression result, or NULL on failure
 */
HuffmanResult* huffmanCompress(const char* data, size_t dataLen);

/**
 * @brief Decompress Huffman-encoded data
 * @param result Huffman compression result
 * @return Pointer to decompressed string (null-terminated), or NULL on failure
 */
char* huffmanDecompress(const HuffmanResult* result);

/**
 * @brief Free Huffman tree memory
 * @param node Root of tree to free
 */
void freeHuffmanTree(HuffmanNode* node);

/**
 * @brief Free Huffman result memory
 * @param result Pointer to result
 */
void freeHuffmanResult(HuffmanResult* result);

/**
 * @brief Get compression ratio
 * @param result Huffman result
 * @return Compression ratio (compressed/original), or -1.0 on error
 */
double getCompressionRatio(const HuffmanResult* result);

/* ============================================================================
 * B+ TREE - File Indexing System
 * Use-Case: File indexing with efficient range queries
 * ============================================================================ */

/**
 * @def BPLUS_ORDER
 * @brief Default order of B+ tree (maximum children per internal node)
 */
#define BPLUS_ORDER 4

/**
 * @def BPLUS_MIN_KEYS
 * @brief Minimum keys in a node (ceil(order/2) - 1)
 */
#define BPLUS_MIN_KEYS ((BPLUS_ORDER + 1) / 2 - 1)

/**
 * @struct BPlusNode
 * @brief Node in the B+ tree
 *
 * Internal nodes contain keys and child pointers.
 * Leaf nodes contain keys, values, and next pointer.
 */
typedef struct BPlusNode {
    int* keys;                   /**< Array of keys */
    int keyCount;                /**< Current number of keys */
    int isLeaf;                  /**< 1 if leaf, 0 if internal */
    struct BPlusNode** children; /**< Child pointers (internal only) */
    struct BPlusNode* next;      /**< Next leaf pointer (leaf only) */
    void** values;               /**< Data pointers (leaf only) */
} BPlusNode;

/**
 * @struct BPlusTree
 * @brief B+ Tree structure
 *
 * Root pointer and configuration for the B+ tree.
 */
typedef struct BPlusTree {
    BPlusNode* root;             /**< Root node */
    int order;                   /**< Maximum children per internal node */
    int height;                  /**< Height of tree */
    int keyCount;                /**< Total keys in tree */
} BPlusTree;

/**
 * @brief Create a new B+ tree
 * @param order Maximum children per internal node (use 0 for default)
 * @return Pointer to created tree, or NULL on failure
 */
BPlusTree* createBPlusTree(int order);

/**
 * @brief Insert a key-value pair into the B+ tree
 * @param tree Pointer to tree
 * @param key Key to insert
 * @param value Value to associate with key
 * @return 1 on success, 0 on failure
 */
int bplusInsert(BPlusTree* tree, int key, void* value);

/**
 * @brief Search for a key in the B+ tree
 * @param tree Pointer to tree
 * @param key Key to find
 * @return Pointer to value if found, NULL otherwise
 */
void* bplusSearch(const BPlusTree* tree, int key);

/**
 * @brief Delete a key from the B+ tree
 * @param tree Pointer to tree
 * @param key Key to delete
 * @return 1 if deleted, 0 if not found
 */
int bplusDelete(BPlusTree* tree, int key);

/**
 * @brief Perform range search on B+ tree
 * @param tree Pointer to tree
 * @param minKey Minimum key (inclusive)
 * @param maxKey Maximum key (inclusive)
 * @param resultCount Pointer to store result count
 * @return Array of values in range, or NULL if empty
 */
void** bplusRangeSearch(const BPlusTree* tree, int minKey, int maxKey, int* resultCount);

/**
 * @brief Get the height of the B+ tree
 * @param tree Pointer to tree
 * @return Height of tree
 */
int getBPlusTreeHeight(const BPlusTree* tree);

/**
 * @brief Get total key count in tree
 * @param tree Pointer to tree
 * @return Number of keys
 */
int getBPlusTreeKeyCount(const BPlusTree* tree);

/**
 * @brief Free B+ tree memory
 * @param tree Pointer to tree
 */
void freeBPlusTree(BPlusTree* tree);

/* ============================================================================
 * DOUBLE HASHING - File Operations
 * Use-Case: Fast file search with collision handling
 * ============================================================================ */

/**
 * @def HASH_FILE_CAPACITY
 * @brief Default capacity for hash table (prime number)
 */
#define HASH_FILE_CAPACITY 101

/**
 * @def HASH_KEY_MAX_LENGTH
 * @brief Maximum length for hash keys
 */
#define HASH_KEY_MAX_LENGTH 256

/**
 * @enum SlotStatus
 * @brief Status of a slot in the hash table
 */
typedef enum {
    SLOT_EMPTY = 0,      /**< Slot is empty */
    SLOT_OCCUPIED = 1,   /**< Slot contains valid entry */
    SLOT_DELETED = 2     /**< Slot was deleted (tombstone) */
} SlotStatus;

/**
 * @struct HashFileEntry
 * @brief Entry in the double hash table
 *
 * Stores file name as key and file ID as value.
 */
typedef struct HashFileEntry {
    char key[HASH_KEY_MAX_LENGTH]; /**< File name/path key */
    int value;                      /**< File ID or record offset */
    SlotStatus status;              /**< Slot status */
} HashFileEntry;

/**
 * @struct DoubleHashTable
 * @brief Hash table using double hashing for collision resolution
 *
 * Uses two hash functions to probe for empty slots.
 */
typedef struct DoubleHashTable {
    HashFileEntry* entries;  /**< Array of entries */
    int capacity;            /**< Total capacity */
    int size;                /**< Current number of entries */
    int collisionCount;      /**< Total collisions during insertions */
    int probeCount;          /**< Total probes during searches */
} DoubleHashTable;

/**
 * @brief Create a new double hash table
 * @param capacity Initial capacity (0 for default)
 * @return Pointer to created table, or NULL on failure
 */
DoubleHashTable* createDoubleHashTable(int capacity);

/**
 * @brief Primary hash function
 * @param key Key to hash
 * @param capacity Table capacity
 * @return Hash value
 */
unsigned int primaryHash(const char* key, int capacity);

/**
 * @brief Secondary hash function for double hashing
 * @param key Key to hash
 * @param capacity Table capacity
 * @return Step size for probing
 */
unsigned int secondaryHash(const char* key, int capacity);

/**
 * @brief Insert a key-value pair into the hash table
 * @param table Pointer to table
 * @param key Key to insert
 * @param value Value to insert
 * @return 1 on success, 0 on failure (table full or duplicate)
 */
int doubleHashInsert(DoubleHashTable* table, const char* key, int value);

/**
 * @brief Search for a key in the hash table
 * @param table Pointer to table
 * @param key Key to find
 * @return Value if found, -1 if not found
 */
int doubleHashSearch(DoubleHashTable* table, const char* key);

/**
 * @brief Delete a key from the hash table
 * @param table Pointer to table
 * @param key Key to delete
 * @return 1 if deleted, 0 if not found
 */
int doubleHashDelete(DoubleHashTable* table, const char* key);

/**
 * @brief Get the load factor of the hash table
 * @param table Pointer to table
 * @return Load factor (size/capacity)
 */
double getLoadFactor(const DoubleHashTable* table);

/**
 * @brief Get the total collision count
 * @param table Pointer to table
 * @return Number of collisions
 */
int getCollisionCount(const DoubleHashTable* table);

/**
 * @brief Get average probe count for searches
 * @param table Pointer to table
 * @return Average probes per search
 */
double getAverageProbeCount(const DoubleHashTable* table);

/**
 * @brief Free hash table memory
 * @param table Pointer to table
 */
void freeDoubleHashTable(DoubleHashTable* table);

#ifdef __cplusplus
}
#endif

#endif /* ALGORITHMS_H */
