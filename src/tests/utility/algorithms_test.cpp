/**
 * @file algorithms_test.cpp
 * @brief Unit tests for advanced algorithms
 *
 * Comprehensive unit tests for:
 * - Strongly Connected Components (SCC)
 * - KMP Pattern Matching
 * - Huffman Coding
 * - B+ Tree
 * - Double Hashing
 *
 * @author Project Team
 * @date 2025
 */

#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#endif

#include "gtest/gtest.h"
#include "../../utility/header/algorithms.h"
#include <string.h>
#include <stdlib.h>
#include <time.h>

/* ============================================================================
 * STRONGLY CONNECTED COMPONENTS (SCC) TESTS
 * ============================================================================ */

/**
 * @brief Test fixture for SCC tests
 */
class SCCTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

/**
 * @brief Test SCC graph creation
 */
TEST_F(SCCTest, GraphCreation) {
    SCCGraph* graph = createSCCGraph(10);
    ASSERT_NE(graph, nullptr);
    EXPECT_EQ(graph->capacity, 10);
    EXPECT_EQ(graph->nodeCount, 0);
    freeSCCGraph(graph);
}

/**
 * @brief Test SCC with invalid capacity
 */
TEST_F(SCCTest, GraphCreationInvalid) {
    SCCGraph* graph = createSCCGraph(0);
    EXPECT_EQ(graph, nullptr);
    
    graph = createSCCGraph(-1);
    EXPECT_EQ(graph, nullptr);
}

/**
 * @brief Test SCC on empty graph
 */
TEST_F(SCCTest, EmptyGraph) {
    SCCGraph* graph = createSCCGraph(5);
    ASSERT_NE(graph, nullptr);
    
    SCCResult* result = findSCC(graph);
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->componentCount, 0);
    
    freeSCCResult(result);
    freeSCCGraph(graph);
}

/**
 * @brief Test SCC with single node
 */
TEST_F(SCCTest, SingleNode) {
    SCCGraph* graph = createSCCGraph(5);
    ASSERT_NE(graph, nullptr);
    
    /* Add self-loop to create a node */
    addSCCEdge(graph, 0, 0);
    
    SCCResult* result = findSCC(graph);
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->componentCount, 1);
    EXPECT_EQ(getComponentSize(result, 0), 1);
    
    freeSCCResult(result);
    freeSCCGraph(graph);
}

/**
 * @brief Test SCC with linear graph (no cycles)
 */
TEST_F(SCCTest, LinearGraph) {
    SCCGraph* graph = createSCCGraph(5);
    ASSERT_NE(graph, nullptr);
    
    /* Linear: 0 -> 1 -> 2 -> 3 */
    addSCCEdge(graph, 0, 1);
    addSCCEdge(graph, 1, 2);
    addSCCEdge(graph, 2, 3);
    
    SCCResult* result = findSCC(graph);
    ASSERT_NE(result, nullptr);
    /* Each node is its own SCC */
    EXPECT_EQ(result->componentCount, 4);
    
    freeSCCResult(result);
    freeSCCGraph(graph);
}

/**
 * @brief Test SCC with cycle graph (all in one SCC)
 */
TEST_F(SCCTest, CycleGraph) {
    SCCGraph* graph = createSCCGraph(5);
    ASSERT_NE(graph, nullptr);
    
    /* Cycle: 0 -> 1 -> 2 -> 0 */
    addSCCEdge(graph, 0, 1);
    addSCCEdge(graph, 1, 2);
    addSCCEdge(graph, 2, 0);
    
    SCCResult* result = findSCC(graph);
    ASSERT_NE(result, nullptr);
    /* All nodes in one SCC */
    EXPECT_EQ(result->componentCount, 1);
    EXPECT_EQ(getComponentSize(result, 0), 3);
    
    freeSCCResult(result);
    freeSCCGraph(graph);
}

/**
 * @brief Test SCC with complex graph (multiple SCCs)
 */
TEST_F(SCCTest, ComplexGraph) {
    SCCGraph* graph = createSCCGraph(10);
    ASSERT_NE(graph, nullptr);
    
    /* SCC1: 0 -> 1 -> 2 -> 0 */
    addSCCEdge(graph, 0, 1);
    addSCCEdge(graph, 1, 2);
    addSCCEdge(graph, 2, 0);
    
    /* SCC2: 3 -> 4 -> 3 */
    addSCCEdge(graph, 3, 4);
    addSCCEdge(graph, 4, 3);
    
    /* Bridge: 2 -> 3 */
    addSCCEdge(graph, 2, 3);
    
    SCCResult* result = findSCC(graph);
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->componentCount, 2);
    
    freeSCCResult(result);
    freeSCCGraph(graph);
}

/**
 * @brief Test SCC edge addition
 */
TEST_F(SCCTest, EdgeAddition) {
    SCCGraph* graph = createSCCGraph(5);
    ASSERT_NE(graph, nullptr);
    
    EXPECT_EQ(addSCCEdge(graph, 0, 1), 1);
    EXPECT_EQ(addSCCEdge(graph, 1, 2), 1);
    EXPECT_EQ(graph->nodeCount, 3);
    
    /* Invalid edges */
    EXPECT_EQ(addSCCEdge(graph, -1, 0), 0);
    EXPECT_EQ(addSCCEdge(graph, 0, -1), 0);
    EXPECT_EQ(addSCCEdge(graph, 10, 0), 0);
    EXPECT_EQ(addSCCEdge(NULL, 0, 1), 0);
    
    freeSCCGraph(graph);
}

/**
 * @brief Test component size function
 */
TEST_F(SCCTest, ComponentSize) {
    SCCGraph* graph = createSCCGraph(5);
    addSCCEdge(graph, 0, 1);
    addSCCEdge(graph, 1, 0);
    
    SCCResult* result = findSCC(graph);
    
    EXPECT_EQ(getComponentSize(result, 0), 2);
    EXPECT_EQ(getComponentSize(result, 1), -1);  /* Invalid index */
    EXPECT_EQ(getComponentSize(result, -1), -1);
    EXPECT_EQ(getComponentSize(NULL, 0), -1);
    
    freeSCCResult(result);
    freeSCCGraph(graph);
}

/* ============================================================================
 * KMP ALGORITHM TESTS
 * ============================================================================ */

/**
 * @brief Test fixture for KMP tests
 */
class KMPTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

/**
 * @brief Test LPS array computation
 */
TEST_F(KMPTest, ComputeLPS) {
    int* lps = computeLPSArray("AAAA", 4);
    ASSERT_NE(lps, nullptr);
    EXPECT_EQ(lps[0], 0);
    EXPECT_EQ(lps[1], 1);
    EXPECT_EQ(lps[2], 2);
    EXPECT_EQ(lps[3], 3);
    free(lps);
    
    lps = computeLPSArray("ABCABD", 6);
    ASSERT_NE(lps, nullptr);
    EXPECT_EQ(lps[0], 0);
    EXPECT_EQ(lps[1], 0);
    EXPECT_EQ(lps[2], 0);
    EXPECT_EQ(lps[3], 1);
    EXPECT_EQ(lps[4], 2);
    EXPECT_EQ(lps[5], 0);
    free(lps);
}

/**
 * @brief Test LPS with invalid input
 */
TEST_F(KMPTest, ComputeLPSInvalid) {
    EXPECT_EQ(computeLPSArray(NULL, 5), nullptr);
    EXPECT_EQ(computeLPSArray("test", 0), nullptr);
    EXPECT_EQ(computeLPSArray("test", -1), nullptr);
}

/**
 * @brief Test KMP with no match
 */
TEST_F(KMPTest, NoMatch) {
    KMPResult* result = kmpSearch("Hello World", "xyz");
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->matchCount, 0);
    freeKMPResult(result);
}

/**
 * @brief Test KMP with single match
 */
TEST_F(KMPTest, SingleMatch) {
    KMPResult* result = kmpSearch("Hello World", "World");
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->matchCount, 1);
    EXPECT_EQ(result->positions[0], 6);
    freeKMPResult(result);
}

/**
 * @brief Test KMP with multiple matches
 */
TEST_F(KMPTest, MultipleMatches) {
    KMPResult* result = kmpSearch("ABABAB", "AB");
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->matchCount, 3);
    EXPECT_EQ(result->positions[0], 0);
    EXPECT_EQ(result->positions[1], 2);
    EXPECT_EQ(result->positions[2], 4);
    freeKMPResult(result);
}

/**
 * @brief Test KMP with overlapping patterns
 */
TEST_F(KMPTest, OverlappingPatterns) {
    KMPResult* result = kmpSearch("AAAA", "AA");
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->matchCount, 3);
    EXPECT_EQ(result->positions[0], 0);
    EXPECT_EQ(result->positions[1], 1);
    EXPECT_EQ(result->positions[2], 2);
    freeKMPResult(result);
}

/**
 * @brief Test KMP with empty text
 */
TEST_F(KMPTest, EmptyText) {
    KMPResult* result = kmpSearch("", "pattern");
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->matchCount, 0);
    freeKMPResult(result);
}

/**
 * @brief Test KMP with empty pattern
 */
TEST_F(KMPTest, EmptyPattern) {
    KMPResult* result = kmpSearch("Hello", "");
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->matchCount, 0);
    freeKMPResult(result);
}

/**
 * @brief Test KMP contains function
 */
TEST_F(KMPTest, Contains) {
    EXPECT_EQ(kmpContains("Hello World", "World"), 1);
    EXPECT_EQ(kmpContains("Hello World", "xyz"), 0);
    EXPECT_EQ(kmpContains("", "test"), 0);
    EXPECT_EQ(kmpContains(NULL, "test"), 0);
}

/**
 * @brief Test KMP performance on larger text
 */
TEST_F(KMPTest, LargeTextPerformance) {
    /* Create large text */
    char* largeText = (char*)malloc(10001);
    for (int i = 0; i < 10000; i++) {
        largeText[i] = 'A' + (i % 26);
    }
    largeText[10000] = '\0';
    
    KMPResult* result = kmpSearch(largeText, "ABC");
    ASSERT_NE(result, nullptr);
    EXPECT_GT(result->matchCount, 0);
    
    freeKMPResult(result);
    free(largeText);
}

/* ============================================================================
 * HUFFMAN CODING TESTS
 * ============================================================================ */

/**
 * @brief Test fixture for Huffman tests
 */
class HuffmanTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

/**
 * @brief Test Huffman node creation
 */
TEST_F(HuffmanTest, NodeCreation) {
    HuffmanNode* node = createHuffmanNode('A', 10);
    ASSERT_NE(node, nullptr);
    EXPECT_EQ(node->character, 'A');
    EXPECT_EQ(node->frequency, 10u);
    EXPECT_EQ(node->left, nullptr);
    EXPECT_EQ(node->right, nullptr);
    freeHuffmanTree(node);
}

/**
 * @brief Test Huffman with single character
 */
TEST_F(HuffmanTest, SingleChar) {
    HuffmanResult* result = huffmanCompress("AAAA", 4);
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->originalSize, 4u);
    EXPECT_GT(result->compressedSize, 0u);
    
    char* decompressed = huffmanDecompress(result);
    ASSERT_NE(decompressed, nullptr);
    EXPECT_STREQ(decompressed, "AAAA");
    
    free(decompressed);
    freeHuffmanResult(result);
}

/**
 * @brief Test Huffman with repeated characters (high compression)
 */
TEST_F(HuffmanTest, RepeatedChars) {
    const char* data = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";  /* 40 A's */
    size_t len = strlen(data);
    
    HuffmanResult* result = huffmanCompress(data, len);
    ASSERT_NE(result, nullptr);
    
    /* Repeated chars should compress well */
    double ratio = getCompressionRatio(result);
    EXPECT_LT(ratio, 1.0);  /* Should be smaller than original */
    
    char* decompressed = huffmanDecompress(result);
    ASSERT_NE(decompressed, nullptr);
    EXPECT_STREQ(decompressed, data);
    
    free(decompressed);
    freeHuffmanResult(result);
}

/**
 * @brief Test Huffman with mixed data
 */
TEST_F(HuffmanTest, MixedData) {
    const char* data = "ABRACADABRA";
    HuffmanResult* result = huffmanCompress(data, strlen(data));
    ASSERT_NE(result, nullptr);
    
    char* decompressed = huffmanDecompress(result);
    ASSERT_NE(decompressed, nullptr);
    EXPECT_STREQ(decompressed, data);
    
    free(decompressed);
    freeHuffmanResult(result);
}

/**
 * @brief Test Huffman decompression is lossless
 */
TEST_F(HuffmanTest, DecompressionLossless) {
    const char* testData[] = {
        "Hello, World!",
        "The quick brown fox jumps over the lazy dog",
        "1234567890",
        "AAAABBBBcccc"
    };
    
    for (const char* data : testData) {
        HuffmanResult* result = huffmanCompress(data, strlen(data));
        ASSERT_NE(result, nullptr);
        
        char* decompressed = huffmanDecompress(result);
        ASSERT_NE(decompressed, nullptr);
        EXPECT_STREQ(decompressed, data);
        
        free(decompressed);
        freeHuffmanResult(result);
    }
}

/**
 * @brief Test Huffman with empty data
 */
TEST_F(HuffmanTest, EmptyData) {
    HuffmanResult* result = huffmanCompress("", 0);
    EXPECT_EQ(result, nullptr);
    
    result = huffmanCompress(NULL, 10);
    EXPECT_EQ(result, nullptr);
}

/**
 * @brief Test compression ratio function
 */
TEST_F(HuffmanTest, CompressionRatio) {
    const char* data = "AAAAAABBBBCC";  /* Highly compressible */
    HuffmanResult* result = huffmanCompress(data, strlen(data));
    ASSERT_NE(result, nullptr);
    
    double ratio = getCompressionRatio(result);
    EXPECT_GT(ratio, 0.0);
    EXPECT_LT(ratio, 2.0);  /* Reasonable ratio */
    
    EXPECT_EQ(getCompressionRatio(NULL), -1.0);
    
    freeHuffmanResult(result);
}

/* ============================================================================
 * B+ TREE TESTS
 * ============================================================================ */

/**
 * @brief Test fixture for B+ Tree tests
 */
class BPlusTreeTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

/**
 * @brief Test B+ tree creation
 */
TEST_F(BPlusTreeTest, Creation) {
    BPlusTree* tree = createBPlusTree(0);  /* Use default order */
    ASSERT_NE(tree, nullptr);
    EXPECT_EQ(getBPlusTreeHeight(tree), 1);
    EXPECT_EQ(getBPlusTreeKeyCount(tree), 0);
    freeBPlusTree(tree);
}

/**
 * @brief Test B+ tree single insert
 */
TEST_F(BPlusTreeTest, InsertSingle) {
    BPlusTree* tree = createBPlusTree(4);
    ASSERT_NE(tree, nullptr);
    
    int value = 100;
    EXPECT_EQ(bplusInsert(tree, 10, &value), 1);
    EXPECT_EQ(getBPlusTreeKeyCount(tree), 1);
    
    void* found = bplusSearch(tree, 10);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(*(int*)found, 100);
    
    freeBPlusTree(tree);
}

/**
 * @brief Test B+ tree multiple inserts
 */
TEST_F(BPlusTreeTest, InsertMany) {
    BPlusTree* tree = createBPlusTree(8);  /* Larger order to fit more keys */
    ASSERT_NE(tree, nullptr);
    
    int values[6];
    for (int i = 0; i < 6; i++) {
        values[i] = i * 10;
        EXPECT_EQ(bplusInsert(tree, i, &values[i]), 1);
    }
    
    EXPECT_EQ(getBPlusTreeKeyCount(tree), 6);
    
    for (int i = 0; i < 6; i++) {
        void* found = bplusSearch(tree, i);
        ASSERT_NE(found, nullptr);
        EXPECT_EQ(*(int*)found, i * 10);
    }
    
    freeBPlusTree(tree);
}

/**
 * @brief Test B+ tree search existing key
 */
TEST_F(BPlusTreeTest, SearchFound) {
    BPlusTree* tree = createBPlusTree(4);
    int value = 42;
    bplusInsert(tree, 5, &value);
    
    void* found = bplusSearch(tree, 5);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(*(int*)found, 42);
    
    freeBPlusTree(tree);
}

/**
 * @brief Test B+ tree search missing key
 */
TEST_F(BPlusTreeTest, SearchNotFound) {
    BPlusTree* tree = createBPlusTree(4);
    int value = 42;
    bplusInsert(tree, 5, &value);
    
    void* found = bplusSearch(tree, 10);
    EXPECT_EQ(found, nullptr);
    
    freeBPlusTree(tree);
}

/**
 * @brief Test B+ tree delete from leaf
 */
TEST_F(BPlusTreeTest, DeleteLeaf) {
    BPlusTree* tree = createBPlusTree(4);
    int values[3] = {10, 20, 30};
    
    bplusInsert(tree, 1, &values[0]);
    bplusInsert(tree, 2, &values[1]);
    bplusInsert(tree, 3, &values[2]);
    
    EXPECT_EQ(bplusDelete(tree, 2), 1);
    EXPECT_EQ(getBPlusTreeKeyCount(tree), 2);
    EXPECT_EQ(bplusSearch(tree, 2), nullptr);
    
    /* Keys 1 and 3 should still exist */
    EXPECT_NE(bplusSearch(tree, 1), nullptr);
    EXPECT_NE(bplusSearch(tree, 3), nullptr);
    
    freeBPlusTree(tree);
}

/**
 * @brief Test B+ tree delete non-existent key
 */
TEST_F(BPlusTreeTest, DeleteNotFound) {
    BPlusTree* tree = createBPlusTree(4);
    int value = 10;
    bplusInsert(tree, 1, &value);
    
    EXPECT_EQ(bplusDelete(tree, 99), 0);
    EXPECT_EQ(getBPlusTreeKeyCount(tree), 1);
    
    freeBPlusTree(tree);
}

/**
 * @brief Test B+ tree range search
 */
TEST_F(BPlusTreeTest, RangeSearch) {
    BPlusTree* tree = createBPlusTree(4);
    int values[5] = {100, 200, 300, 400, 500};
    
    for (int i = 0; i < 5; i++) {
        bplusInsert(tree, (i + 1) * 10, &values[i]);
    }
    
    int count = 0;
    void** results = bplusRangeSearch(tree, 20, 40, &count);
    
    EXPECT_EQ(count, 3);  /* Keys 20, 30, 40 */
    ASSERT_NE(results, nullptr);
    
    free(results);
    freeBPlusTree(tree);
}

/**
 * @brief Test B+ tree height
 */
TEST_F(BPlusTreeTest, Height) {
    BPlusTree* tree = createBPlusTree(4);
    EXPECT_EQ(getBPlusTreeHeight(tree), 1);
    
    /* Insert enough to potentially increase height */
    int values[20];
    for (int i = 0; i < 20; i++) {
        values[i] = i;
        bplusInsert(tree, i, &values[i]);
    }
    
    EXPECT_GE(getBPlusTreeHeight(tree), 1);
    
    freeBPlusTree(tree);
}

/**
 * @brief Test B+ tree with NULL
 */
TEST_F(BPlusTreeTest, NullHandling) {
    EXPECT_EQ(bplusSearch(NULL, 5), nullptr);
    EXPECT_EQ(bplusInsert(NULL, 5, NULL), 0);
    EXPECT_EQ(bplusDelete(NULL, 5), 0);
    EXPECT_EQ(getBPlusTreeHeight(NULL), 0);
    EXPECT_EQ(getBPlusTreeKeyCount(NULL), 0);
    
    int count = 0;
    EXPECT_EQ(bplusRangeSearch(NULL, 0, 10, &count), nullptr);
}

/* ============================================================================
 * DOUBLE HASHING TESTS
 * ============================================================================ */

/**
 * @brief Test fixture for Double Hashing tests
 */
class DoubleHashTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

/**
 * @brief Test hash table creation
 */
TEST_F(DoubleHashTest, Creation) {
    DoubleHashTable* table = createDoubleHashTable(0);  /* Use default */
    ASSERT_NE(table, nullptr);
    EXPECT_EQ(table->capacity, HASH_FILE_CAPACITY);
    EXPECT_EQ(table->size, 0);
    freeDoubleHashTable(table);
    
    table = createDoubleHashTable(50);
    ASSERT_NE(table, nullptr);
    EXPECT_EQ(table->capacity, 50);
    freeDoubleHashTable(table);
}

/**
 * @brief Test basic insert
 */
TEST_F(DoubleHashTest, Insert) {
    DoubleHashTable* table = createDoubleHashTable(101);
    ASSERT_NE(table, nullptr);
    
    EXPECT_EQ(doubleHashInsert(table, "file1.txt", 1), 1);
    EXPECT_EQ(doubleHashInsert(table, "file2.txt", 2), 1);
    EXPECT_EQ(table->size, 2);
    
    freeDoubleHashTable(table);
}

/**
 * @brief Test search existing
 */
TEST_F(DoubleHashTest, SearchFound) {
    DoubleHashTable* table = createDoubleHashTable(101);
    
    doubleHashInsert(table, "document.pdf", 100);
    doubleHashInsert(table, "image.png", 200);
    
    EXPECT_EQ(doubleHashSearch(table, "document.pdf"), 100);
    EXPECT_EQ(doubleHashSearch(table, "image.png"), 200);
    
    freeDoubleHashTable(table);
}

/**
 * @brief Test search missing
 */
TEST_F(DoubleHashTest, SearchNotFound) {
    DoubleHashTable* table = createDoubleHashTable(101);
    
    doubleHashInsert(table, "file.txt", 1);
    
    EXPECT_EQ(doubleHashSearch(table, "missing.txt"), -1);
    
    freeDoubleHashTable(table);
}

/**
 * @brief Test delete operation
 */
TEST_F(DoubleHashTest, Delete) {
    DoubleHashTable* table = createDoubleHashTable(101);
    
    doubleHashInsert(table, "temp.txt", 1);
    EXPECT_EQ(table->size, 1);
    
    EXPECT_EQ(doubleHashDelete(table, "temp.txt"), 1);
    EXPECT_EQ(table->size, 0);
    EXPECT_EQ(doubleHashSearch(table, "temp.txt"), -1);
    
    /* Delete non-existent */
    EXPECT_EQ(doubleHashDelete(table, "missing.txt"), 0);
    
    freeDoubleHashTable(table);
}

/**
 * @brief Test collision handling
 */
TEST_F(DoubleHashTest, CollisionHandling) {
    DoubleHashTable* table = createDoubleHashTable(11);  /* Small table */
    
    /* Insert many entries to force collisions */
    for (int i = 0; i < 8; i++) {
        char key[32];
        sprintf(key, "file%d.txt", i);
        EXPECT_EQ(doubleHashInsert(table, key, i), 1);
    }
    
    /* All should be searchable */
    for (int i = 0; i < 8; i++) {
        char key[32];
        sprintf(key, "file%d.txt", i);
        EXPECT_EQ(doubleHashSearch(table, key), i);
    }
    
    /* Some collisions should have occurred */
    /* (Not guaranteed, but likely with small table) */
    
    freeDoubleHashTable(table);
}

/**
 * @brief Test load factor
 */
TEST_F(DoubleHashTest, LoadFactor) {
    DoubleHashTable* table = createDoubleHashTable(100);
    
    EXPECT_DOUBLE_EQ(getLoadFactor(table), 0.0);
    
    doubleHashInsert(table, "file1.txt", 1);
    EXPECT_DOUBLE_EQ(getLoadFactor(table), 0.01);
    
    for (int i = 0; i < 49; i++) {
        char key[32];
        sprintf(key, "file%d.dat", i);
        doubleHashInsert(table, key, i);
    }
    
    EXPECT_DOUBLE_EQ(getLoadFactor(table), 0.50);
    
    freeDoubleHashTable(table);
}

/**
 * @brief Test collision count
 */
TEST_F(DoubleHashTest, CollisionCount) {
    DoubleHashTable* table = createDoubleHashTable(101);
    
    EXPECT_EQ(getCollisionCount(table), 0);
    
    /* Insert many entries */
    for (int i = 0; i < 50; i++) {
        char key[32];
        sprintf(key, "entry%d", i);
        doubleHashInsert(table, key, i);
    }
    
    /* Some collisions likely occurred */
    EXPECT_GE(getCollisionCount(table), 0);
    
    freeDoubleHashTable(table);
}

/**
 * @brief Test performance with many entries
 */
TEST_F(DoubleHashTest, Performance) {
    DoubleHashTable* table = createDoubleHashTable(1009);  /* Prime */
    
    /* Insert 500 entries */
    for (int i = 0; i < 500; i++) {
        char key[64];
        sprintf(key, "performance_test_file_%d.dat", i);
        EXPECT_EQ(doubleHashInsert(table, key, i), 1);
    }
    
    /* Search all entries */
    for (int i = 0; i < 500; i++) {
        char key[64];
        sprintf(key, "performance_test_file_%d.dat", i);
        EXPECT_EQ(doubleHashSearch(table, key), i);
    }
    
    freeDoubleHashTable(table);
}

/**
 * @brief Test hash functions
 */
TEST_F(DoubleHashTest, HashFunctions) {
    /* Test primary hash */
    unsigned int h1 = primaryHash("test", 101);
    EXPECT_LT(h1, 101u);
    
    /* Same key should give same hash */
    EXPECT_EQ(primaryHash("test", 101), h1);
    
    /* Test secondary hash */
    unsigned int h2 = secondaryHash("test", 101);
    EXPECT_GT(h2, 0u);  /* Must be non-zero */
    EXPECT_LT(h2, 101u);
    
    /* NULL handling */
    EXPECT_EQ(primaryHash(NULL, 101), 0u);
    EXPECT_EQ(secondaryHash(NULL, 101), 1u);
}

/**
 * @brief Test update existing key
 */
TEST_F(DoubleHashTest, UpdateExisting) {
    DoubleHashTable* table = createDoubleHashTable(101);
    
    doubleHashInsert(table, "file.txt", 100);
    EXPECT_EQ(doubleHashSearch(table, "file.txt"), 100);
    
    /* Update value */
    doubleHashInsert(table, "file.txt", 200);
    EXPECT_EQ(doubleHashSearch(table, "file.txt"), 200);
    EXPECT_EQ(table->size, 1);  /* Size shouldn't increase */
    
    freeDoubleHashTable(table);
}

/**
 * @brief Test NULL handling
 */
TEST_F(DoubleHashTest, NullHandling) {
    EXPECT_EQ(doubleHashInsert(NULL, "key", 1), 0);
    EXPECT_EQ(doubleHashSearch(NULL, "key"), -1);
    EXPECT_EQ(doubleHashDelete(NULL, "key"), 0);
    EXPECT_DOUBLE_EQ(getLoadFactor(NULL), 0.0);
    EXPECT_EQ(getCollisionCount(NULL), 0);
    
    DoubleHashTable* table = createDoubleHashTable(101);
    EXPECT_EQ(doubleHashInsert(table, NULL, 1), 0);
    EXPECT_EQ(doubleHashSearch(table, NULL), -1);
    EXPECT_EQ(doubleHashDelete(table, NULL), 0);
    freeDoubleHashTable(table);
}

/* Main test runner */
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
