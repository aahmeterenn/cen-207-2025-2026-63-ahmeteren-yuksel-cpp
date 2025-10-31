/**
 * @file pmanagement.h
 * @brief Simple Project Management Tool - Header file
 * 
 * This header file contains all structure definitions, function declarations,
 * and data structures for the Simple Project Management Tool.
 * 
 * The project implements various data structures:
 * - Double Linked List for user and task management
 * - XOR Linked List for memory-efficient project storage
 * - Sparse Matrix for project-task relationships
 * - Stack and Queue for undo/redo and task scheduling
 * - Heap for priority-based task management
 * - BFS/DFS for project dependency analysis
 * - Hash Table for user authentication and fast lookups
 * 
 * @author Project Team
 * @date 2025
 */

#ifndef PMANAGEMENT_H
#define PMANAGEMENT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Constants */
#define MAX_NAME_LENGTH 100
#define MAX_DESC_LENGTH 500
#define MAX_USERNAME_LENGTH 50
#define MAX_PASSWORD_LENGTH 50
#define MAX_TASKS 1000
#define MAX_PROJECTS 100
#define MAX_USERS 100
#define HASH_TABLE_SIZE 101
#define UNDO_STACK_SIZE 50
#define QUEUE_SIZE 100

/* Menu Navigation Keys */
#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_ENTER 13
#define KEY_TAB 9
#define KEY_ESC 27

/* File Names */
#define USERS_FILE "users.bin"
#define PROJECTS_FILE "projects.bin"
#define TASKS_FILE "tasks.bin"
#define PROGRESS_FILE "progress.bin"
#define REPORTS_FILE "reports.bin"

/**
 * @brief Task status enumeration
 */
typedef enum {
  TASK_PENDING = 0,
  TASK_IN_PROGRESS = 1,
  TASK_COMPLETED = 2,
  TASK_CANCELLED = 3
} TaskStatus;

/**
 * @brief Task priority enumeration
 */
typedef enum {
  PRIORITY_LOW = 0,
  PRIORITY_MEDIUM = 1,
  PRIORITY_HIGH = 2,
  PRIORITY_URGENT = 3
} TaskPriority;

/**
 * @brief User structure for authentication
 */
typedef struct User {
  int userId;
  char username[MAX_USERNAME_LENGTH];
  char password[MAX_PASSWORD_LENGTH];
  char fullName[MAX_NAME_LENGTH];
  int role;  /* 0: Team Member, 1: Project Manager */
  struct User* next;
  struct User* prev;
} User;

/**
 * @brief Double Linked List node for users
 */
typedef struct UserNode {
  User data;
  struct UserNode* next;
  struct UserNode* prev;
} UserNode;

/**
 * @brief XOR Linked List node for projects (memory efficient)
 */
typedef struct ProjectNode {
  int projectId;
  char name[MAX_NAME_LENGTH];
  char description[MAX_DESC_LENGTH];
  char objectives[MAX_DESC_LENGTH];
  time_t startDate;
  time_t endDate;
  int status;  /* 0: Planning, 1: Active, 2: Completed, 3: Cancelled */
  struct ProjectNode* link;  /* XOR link */
} ProjectNode;

/**
 * @brief Task structure
 */
typedef struct Task {
  int taskId;
  int projectId;
  char title[MAX_NAME_LENGTH];
  char description[MAX_DESC_LENGTH];
  int assignedToUserId;
  time_t deadline;
  TaskStatus status;
  TaskPriority priority;
  int dependencies[10];  /* Task IDs this task depends on */
  int dependencyCount;
} Task;

/**
 * @brief Double Linked List node for tasks
 */
typedef struct TaskNode {
  Task data;
  struct TaskNode* next;
  struct TaskNode* prev;
} TaskNode;

/**
 * @brief Sparse Matrix node for project-task relationships
 */
typedef struct SparseMatrixNode {
  int row;  /* Project ID */
  int col;  /* Task ID */
  int value;  /* Relationship weight or count */
  struct SparseMatrixNode* next;
} SparseMatrixNode;

/**
 * @brief Stack node for undo operations
 */
typedef struct UndoStackNode {
  char action[50];
  void* data;
  size_t dataSize;
} UndoStackNode;

/**
 * @brief Stack structure for undo/redo operations
 */
typedef struct Stack {
  UndoStackNode items[UNDO_STACK_SIZE];
  int top;
} Stack;

/**
 * @brief Queue node for task scheduling
 */
typedef struct QueueNode {
  int taskId;
  int priority;
  time_t scheduledTime;
} QueueNode;

/**
 * @brief Queue structure for task scheduling (FIFO)
 */
typedef struct Queue {
  QueueNode items[QUEUE_SIZE];
  int front;
  int rear;
  int size;
} Queue;

/**
 * @brief Heap node for priority-based task management
 */
typedef struct HeapNode {
  int taskId;
  int priority;
  time_t deadline;
} HeapNode;

/**
 * @brief Min Heap structure for priority task management
 */
typedef struct Heap {
  HeapNode* array;
  int size;
  int capacity;
} Heap;

/**
 * @brief Graph node for BFS/DFS (project dependencies)
 */
typedef struct GraphNode {
  int projectId;
  struct GraphNode** neighbors;
  int neighborCount;
  int capacity;
  int visited;
} GraphNode;

/**
 * @brief Graph structure for project dependency analysis
 */
typedef struct Graph {
  GraphNode** nodes;
  int nodeCount;
  int capacity;
} Graph;

/**
 * @brief Hash table entry for user authentication
 */
typedef struct HashEntry {
  char username[MAX_USERNAME_LENGTH];
  User* user;
  struct HashEntry* next;  /* For chaining collision resolution */
} HashEntry;

/**
 * @brief Hash table structure
 */
typedef struct HashTable {
  HashEntry* buckets[HASH_TABLE_SIZE];
  int count;
} HashTable;

/**
 * @brief Progress record structure
 */
typedef struct ProgressRecord {
  int taskId;
  time_t timestamp;
  TaskStatus oldStatus;
  TaskStatus newStatus;
  int userId;
} ProgressRecord;

/**
 * @brief Report structure
 */
typedef struct Report {
  int reportId;
  int projectId;
  time_t generatedDate;
  int completedTasks;
  int pendingTasks;
  int inProgressTasks;
  double completionPercentage;
} Report;

/* Menu Functions */
void mainMenu(void);
void initGlobalStructures(void);  /* Initialize global data structures */
void userAuthenticationMenu(void);
void projectSetupMenu(void);
void taskAssignmentMenu(void);
void progressTrackingMenu(void);
void reportingMenu(void);

/* User Authentication Functions */
User* loginUser(void);
User* registerUser(void);
void guestMode(void);
User* authenticateUser(const char* username, const char* password);
int saveUsersToFile(const char* filename);
int loadUsersFromFile(const char* filename);

/* Project Setup Functions */
void createProject(void);
void manageProjects(void);
ProjectNode* createProjectNode(int id, const char* name, const char* desc, 
                               const char* objectives, time_t start, time_t end);
void displayProjectList(void);
void editProject(int projectId);
void deleteProject(int projectId);
int saveProjectsToFile(const char* filename);
int loadProjectsFromFile(const char* filename);

/* Task Assignment Functions */
void assignTask(void);
void manageTasks(void);
TaskNode* createTaskNode(int taskId, int projectId, const char* title, 
                        const char* desc, int assignedTo, time_t deadline, 
                        TaskPriority priority);
void displayTaskList(void);
void editTask(int taskId);
void deleteTask(int taskId);
int saveTasksToFile(const char* filename);
int loadTasksFromFile(const char* filename);

/* Progress Tracking Functions */
void updateTaskStatus(void);
void viewProgressTimeline(void);
void addProgressRecord(int taskId, TaskStatus oldStatus, TaskStatus newStatus, int userId);
double calculateProjectProgress(int projectId);
int saveProgressToFile(const char* filename);
int loadProgressFromFile(const char* filename);

/* Reporting Functions */
void generateProjectReports(void);
Report* createReport(int projectId);
void displayReport(Report* report);
int saveReportsToFile(const char* filename);
int loadReportsFromFile(const char* filename);

/* Double Linked List Operations (User) */
UserNode* createUserNode(User user);
void insertUserAtEnd(UserNode** head, User user);
void deleteUserNode(UserNode** head, int userId);
UserNode* searchUser(UserNode* head, const char* username);
void displayUserList(UserNode* head);
void freeUserList(UserNode* head);

/* Double Linked List Operations (Task) */
TaskNode* createTaskNodeDLL(Task task);
void insertTaskAtEnd(TaskNode** head, Task task);
void deleteTaskNodeDLL(TaskNode** head, int taskId);
TaskNode* searchTask(TaskNode* head, int taskId);
void displayTaskListDLL(TaskNode* head);
void freeTaskList(TaskNode* head);

/* XOR Linked List Operations (Project) */
ProjectNode* xorProjectNodes(ProjectNode* a, ProjectNode* b);
ProjectNode* createProjectNodeXOR(int id, const char* name, const char* desc,
                                   const char* objectives, time_t start, time_t end);
void insertProjectAtEnd(ProjectNode** head, ProjectNode** tail, int id,
                        const char* name, const char* desc, const char* objectives,
                        time_t start, time_t end);
void traverseProjects(ProjectNode* head);
ProjectNode* getProjectById(ProjectNode* head, ProjectNode* tail, int projectId);
void freeProjectList(ProjectNode* head, ProjectNode* tail);

/* Sparse Matrix Operations */
SparseMatrixNode* createSparseMatrixNode(int row, int col, int value);
void insertSparseMatrix(SparseMatrixNode** head, int row, int col, int value);
int getSparseMatrixValue(SparseMatrixNode* head, int row, int col);
void deleteSparseMatrixNode(SparseMatrixNode** head, int row, int col);
void displaySparseMatrix(SparseMatrixNode* head);
void freeSparseMatrix(SparseMatrixNode* head);

/* Stack Operations (Undo/Redo) */
void initStack(Stack* stack);
int isStackEmpty(Stack* stack);
int isStackFull(Stack* stack);
void pushStack(Stack* stack, const char* action, void* data, size_t dataSize);
UndoStackNode* popStack(Stack* stack);
UndoStackNode* peekStack(Stack* stack);

/* Queue Operations (Task Scheduling) */
void initQueue(Queue* queue);
int isQueueEmpty(Queue* queue);
int isQueueFull(Queue* queue);
void enqueueTask(Queue* queue, int taskId, int priority, time_t scheduledTime);
QueueNode dequeueTask(Queue* queue);
QueueNode peekQueue(Queue* queue);

/* Heap Operations (Priority Task Management) */
Heap* createHeap(int capacity);
void heapify(Heap* heap, int index);
void insertHeap(Heap* heap, int taskId, int priority, time_t deadline);
HeapNode extractMinHeap(Heap* heap);
HeapNode getMinHeap(Heap* heap);
int getHeapSize(Heap* heap);
void freeHeap(Heap* heap);
void heapSort(HeapNode* array, int size);

/* Graph Operations (BFS/DFS for Project Dependencies) */
Graph* createGraph(int capacity);
void addGraphNode(Graph* graph, int projectId);
void addGraphEdge(Graph* graph, int from, int to);
void BFS(Graph* graph, int startProjectId, int* result, int* resultSize);
void DFS(Graph* graph, int startProjectId, int* result, int* resultSize);
void resetGraphVisited(Graph* graph);
void freeGraph(Graph* graph);

/* Hash Table Operations (User Authentication) */
unsigned int hashFunction(const char* username);
HashTable* createHashTable(void);
void insertHashTable(HashTable* table, const char* username, User* user);
User* searchHashTable(HashTable* table, const char* username);
void deleteHashTableEntry(HashTable* table, const char* username);
void freeHashTable(HashTable* table);

/* Utility Functions */
int getMenuChoice(const char* menuTitle, const char** options, int optionCount);
void clearScreen(void);
void waitForKeyPress(void);
int getKeyPress(void);
void displayHeader(const char* title);
time_t parseDate(const char* dateStr);
void formatDate(time_t date, char* buffer, size_t bufferSize);

/* File Operations */
int writeBinaryFile(const char* filename, void* data, size_t dataSize, size_t count);
int readBinaryFile(const char* filename, void* data, size_t dataSize, size_t count);

#endif /* PMANAGEMENT_H */
