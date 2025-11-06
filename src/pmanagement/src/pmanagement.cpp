/**
 * @file pmanagement.cpp
 * @brief Implementation for the Simple Project Management Tool.
 *
 * Each function is documented with its feature area to keep a clear
 * mental map with the five nodes of the provided menu diagram:
 *   - User Authentication
 *   - Project Setup
 *   - Task Assignment
 *   - Progress Tracking
 *   - Reporting
 * A small Main Menu controller is included for interactive runs and
 * a scripted runner for full automation in tests (no user input).
 */

#include "pmanagement.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <iostream>

#ifdef _WIN32
#include <conio.h>
static int read_key_raw() { return _getch(); }
#else
#include <termios.h>
#include <unistd.h>
static int read_key_raw() {
    termios oldt{}, newt{};
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt; newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return c;
}
#endif

namespace pm {

    // ---------- In-memory stores (can be wired to binary I/O later) ----------
    static std::vector<User>    G_USERS;
    static std::vector<Project> G_PROJ;
    static std::vector<Task>    G_TASKS;
    static Id NEXT_UID = 1;
    static Id NEXT_PID = 1;
    static Id NEXT_TID = 1;

    void resetAll() {
        G_USERS.clear(); G_PROJ.clear(); G_TASKS.clear();
        NEXT_UID = 1; NEXT_PID = 1; NEXT_TID = 1;
    }

    // ========================= User Authentication ===========================
    int authRegister(const std::string& name, const std::string& pass, Id& outId) {
        if (name.empty() || pass.empty()) return ERR_NULL;
        auto it = std::find_if(G_USERS.begin(), G_USERS.end(),
            [&](const User& u) { return u.name == name; });
        if (it != G_USERS.end()) return ERR_EXISTS;
        User u; u.id = NEXT_UID++; u.name = name; u.pass = pass; u.isGuest = false;
        G_USERS.push_back(u);
        outId = u.id;
        return OK;
    }

    int authLogin(const std::string& name, const std::string& pass, Id& outId) {
        auto it = std::find_if(G_USERS.begin(), G_USERS.end(),
            [&](const User& u) { return u.name == name && u.pass == pass; });
        if (it == G_USERS.end()) return ERR_NOTFOUND;
        outId = it->id; return OK;
    }

    int authGuest(Id& outId) { outId = 0; return OK; }

    // ============================ Project Setup ==============================
    int projCreate(const std::string& name, const std::string& desc, Id& outId) {
        if (name.empty() || desc.empty()) return ERR_NULL;
        Project p; p.id = NEXT_PID++; p.name = name; p.desc = desc;
        G_PROJ.push_back(p); outId = p.id; return OK;
    }

    int projGet(Id id, Project& out) {
        auto it = std::find_if(G_PROJ.begin(), G_PROJ.end(),
            [&](const Project& p) { return p.id == id; });
        if (it == G_PROJ.end()) return ERR_NOTFOUND;
        out = *it; return OK;
    }

    int projUpdate(Id id, const std::string& newName, const std::string& newDesc) {
        auto it = std::find_if(G_PROJ.begin(), G_PROJ.end(),
            [&](const Project& p) { return p.id == id; });
        if (it == G_PROJ.end()) return ERR_NOTFOUND;
        if (!newName.empty()) it->name = newName;
        if (!newDesc.empty()) it->desc = newDesc;
        return OK;
    }

    int projRemove(Id id) {
        auto it = std::find_if(G_PROJ.begin(), G_PROJ.end(),
            [&](const Project& p) { return p.id == id; });
        if (it == G_PROJ.end()) return ERR_NOTFOUND;
        *it = G_PROJ.back(); G_PROJ.pop_back();
        return OK;
    }

    std::size_t projCount() { return G_PROJ.size(); }

    // ============================ Task Assignment ============================
    int taskCreate(Id projectId, Id ownerUserId,
        const std::string& title, const std::string& desc,
        uint8_t priority, std::uint64_t dueMs, Id& outTaskId)
    {
        if (title.empty() || desc.empty()) return ERR_NULL;
        if (priority < 1 || priority>5) return ERR_RANGE;
        // Project existence check (keeps logic robust)
        if (std::none_of(G_PROJ.begin(), G_PROJ.end(),
            [&](const Project& p) { return p.id == projectId; })) return ERR_NOTFOUND;

        Task t;
        t.id = NEXT_TID++; t.projectId = projectId; t.ownerUserId = ownerUserId;
        t.status = Status::TODO; t.priority = priority; t.dueMs = dueMs;
        t.title = title; t.desc = desc;
        G_TASKS.push_back(t);
        outTaskId = t.id; return OK;
    }

    int taskGet(Id taskId, Task& out) {
        auto it = std::find_if(G_TASKS.begin(), G_TASKS.end(),
            [&](const Task& t) { return t.id == taskId; });
        if (it == G_TASKS.end()) return ERR_NOTFOUND;
        out = *it; return OK;
    }

    std::size_t taskCount() { return G_TASKS.size(); }

    // ============================ Progress Tracking ==========================
    int progSetStatus(Id taskId, Status status) {
        auto it = std::find_if(G_TASKS.begin(), G_TASKS.end(),
            [&](const Task& t) { return t.id == taskId; });
        if (it == G_TASKS.end()) return ERR_NOTFOUND;
        it->status = status; return OK;
    }

    int progEditTitle(Id taskId, const std::string& newTitle) {
        if (newTitle.empty()) return ERR_NULL;
        auto it = std::find_if(G_TASKS.begin(), G_TASKS.end(),
            [&](const Task& t) { return t.id == taskId; });
        if (it == G_TASKS.end()) return ERR_NOTFOUND;
        it->title = newTitle; return OK;
    }

    int progEditDesc(Id taskId, const std::string& newDesc) {
        if (newDesc.empty()) return ERR_NULL;
        auto it = std::find_if(G_TASKS.begin(), G_TASKS.end(),
            [&](const Task& t) { return t.id == taskId; });
        if (it == G_TASKS.end()) return ERR_NOTFOUND;
        it->desc = newDesc; return OK;
    }

    // ================================ Reporting ==============================
    int reportGenerate(std::string& out) {
        std::size_t todo = 0, ip = 0, done = 0;
        for (const auto& t : G_TASKS) {
            switch (t.status) {
            case Status::TODO:       ++todo; break;
            case Status::INPROGRESS: ++ip;   break;
            case Status::DONE:       ++done; break;
            }
        }
        char buf[256];
        std::snprintf(buf, sizeof(buf),
            "PROJECT REPORT\n"
            "Projects: %zu\n"
            "Tasks: %zu\n"
            "TODO: %zu | INPROGRESS: %zu | DONE: %zu\n",
            G_PROJ.size(), G_TASKS.size(), todo, ip, done);
        out = buf;
        return OK;
    }

    // ================================= Menu ==================================
    static void clear_screen_best_effort() {
#if defined(_WIN32)
        std::system("cls");
#else
        std::printf("\033[H\033[2J\033[3J");
#endif
    }

    /** @brief executes an item body; kept intentionally simple for demo. */
    static void handle_item(int idx) {
        switch (idx) {
        case 0: { // User Authentication
            Id u{};
            authRegister("alice", "123", u);
            authLogin("alice", "123", u);
            std::cout << "[Auth] Logged in as #" << u << "\n";
        } break;
        case 1: { // Project Setup
            Id pid{}; projCreate("Demo", "Initial scope", pid);
            std::cout << "[Project] Created #" << pid << "\n";
        } break;
        case 2: { // Task Assignment
            if (G_PROJ.empty()) { Id pid{}; projCreate("Auto", "", pid); }
            Id tid{}; taskCreate(G_PROJ.front().id, 1, "Design", "Spec", 1, 0, tid);
            std::cout << "[Task] Created #" << tid << "\n";
        } break;
        case 3: { // Progress Tracking
            if (!G_TASKS.empty()) {
                progSetStatus(G_TASKS.front().id, Status::INPROGRESS);
                progEditTitle(G_TASKS.front().id, "Design v2");
                std::cout << "[Progress] Updated first task\n";
            }
        } break;
        case 4: { // Reporting
            std::string rep; reportGenerate(rep);
            std::cout << rep;
        } break;
        default: break;
        }
    }

    int mainMenu_runScript(const std::vector<int>& actions) {
        static const char* items[] = {
            "User Authentication","Project Setup","Task Assignment",
            "Progress Tracking","Reporting","Exit"
        };
        const int nitems = 6;
        for (int idx : actions) {
            if (idx < 0 || idx >= nitems) return ERR_RANGE;
            if (std::string(items[idx]) == "Exit") return OK;
            handle_item(idx);
        }
        return OK;
    }

    int mainMenu() {
        const char* items[] = {
            "User Authentication","Project Setup","Task Assignment",
            "Progress Tracking","Reporting","Exit"
        };
        int nitems = 6;
        int sel = 0;
        for (;;) {
            clear_screen_best_effort();
            std::cout << "== Simple Project Management Tool ==\n\n";
            for (int i = 0;i < nitems;i++) {
                std::cout << (i == sel ? "> " : "  ") << items[i] << "\n";
            }
            std::cout << "\nUse Up/Down arrows, Enter to select.\n";

#ifdef _WIN32
            int c = read_key_raw();
            if (c == 224) { // arrow prefix
                int k = read_key_raw();
                if (k == 72) sel = (sel - 1 + nitems) % nitems;   // Up
                else if (k == 80) sel = (sel + 1) % nitems;     // Down
                else if (k == 13) {                          // Enter on some keyboards
                    if (sel == nitems - 1) return 0;
                    handle_item(sel);
                }
            }
            else if (c == '\r' || c == '\n') {
                if (sel == nitems - 1) return 0;
                handle_item(sel);
            }
#else
            int c = read_key_raw();
            if (c == 27) { // ESC-based arrow sequences
                if (read_key_raw() == '[') {
                    int k = read_key_raw();
                    if (k == 'A') sel = (sel - 1 + nitems) % nitems;  // Up
                    else if (k == 'B') sel = (sel + 1) % nitems;    // Down
                }
            }
            else if (c == '\n' || c == '\r') {
                if (sel == nitems - 1) return 0;
                handle_item(sel);
            }
#endif
        }
    }

} // namespace pm
/* ============================================================================
 * SPARSE MATRIX OPERATIONS - PROJECT-TASK RELATIONSHIPS
 * ============================================================================ */

 /**
  * @brief Create a new sparse matrix node
  * @param row Row index (Project ID)
  * @param col Column index (Task ID)
  * @param value Value to store
  * @return Pointer to new node
  */
SparseMatrixNode* createSparseMatrixNode(int row, int col, int value) {
    SparseMatrixNode* newNode = (SparseMatrixNode*)malloc(sizeof(SparseMatrixNode));
    if (!newNode) {
        return NULL;
    }

    newNode->row = row;
    newNode->col = col;
    newNode->value = value;
    newNode->next = NULL;

    return newNode;
}

/**
 * @brief Insert value into sparse matrix
 * @param head Pointer to head pointer
 * @param row Row index
 * @param col Column index
 * @param value Value to insert
 */
void insertSparseMatrix(SparseMatrixNode** head, int row, int col, int value) {
    if (value == 0) {
        return;  /* Don't store zeros in sparse matrix */
    }

    /* Check if node already exists */
    SparseMatrixNode* current = *head;
    while (current != NULL) {
        if (current->row == row && current->col == col) {
            current->value = value;
            return;
        }
        current = current->next;
    }

    /* Insert new node at beginning */
    SparseMatrixNode* newNode = createSparseMatrixNode(row, col, value);
    if (newNode) {
        newNode->next = *head;
        *head = newNode;
    }
}

/**
 * @brief Get value from sparse matrix
 * @param head Head of the list
 * @param row Row index
 * @param col Column index
 * @return Value at position, or 0 if not found
 */
int getSparseMatrixValue(SparseMatrixNode* head, int row, int col) {
    SparseMatrixNode* current = head;
    while (current != NULL) {
        if (current->row == row && current->col == col) {
            return current->value;
        }
        current = current->next;
    }
    return 0;
}

/**
 * @brief Delete node from sparse matrix
 * @param head Pointer to head pointer
 * @param row Row index
 * @param col Column index
 */
void deleteSparseMatrixNode(SparseMatrixNode** head, int row, int col) {
    if (*head == NULL) {
        return;
    }

    /* If first node */
    if ((*head)->row == row && (*head)->col == col) {
        SparseMatrixNode* temp = *head;
        *head = (*head)->next;
        free(temp);
        return;
    }

    /* Search for node */
    SparseMatrixNode* current = *head;
    while (current->next != NULL) {
        if (current->next->row == row && current->next->col == col) {
            SparseMatrixNode* temp = current->next;
            current->next = current->next->next;
            free(temp);
            return;
        }
        current = current->next;
    }
}

/**
 * @brief Display sparse matrix
 * @param head Head of the list
 */
void displaySparseMatrix(SparseMatrixNode* head) {
    SparseMatrixNode* current = head;
    printf("\n=== Project-Task Relationships ===\n");
    while (current != NULL) {
        printf("Project %d -> Task %d: %d\n", current->row, current->col, current->value);
        current = current->next;
    }
}

/**
 * @brief Free sparse matrix
 * @param head Head of the list
 */
void freeSparseMatrix(SparseMatrixNode* head) {
    SparseMatrixNode* current = head;
    while (current != NULL) {
        SparseMatrixNode* temp = current;
        current = current->next;
        free(temp);
    }
}

/* ============================================================================
 * MODULE 4: PROGRESS TRACKING
 * Uses: Queue (Task scheduling), Stack (Undo operations)
 * ============================================================================ */

 /**
  * @brief Progress Tracking Menu
  *
  * Provides two options:
  * - Update Task Status: Mark tasks as completed or change status
  * - View Progress Timeline: Visualize project progress over time
  */
  /* LCOV_EXCL_START */
void progressTrackingMenu(void) {
    const char* options[] = {
      "Update Task Status",
      "View Progress Timeline",
      "Back to Main Menu"
    };

    int choice;

    while (1) {
        choice = getMenuChoice("Progress Tracking", options, 3);

        if (choice == -1 || choice == 2) {
            break;
        }

        switch (choice) {
        case 0:
            updateTaskStatus();
            break;
        case 1:
            viewProgressTimeline();
            break;
        default:
            break;
        }
    }
}
/* LCOV_EXCL_STOP */

/**
 * @brief Update task status
 * Uses Stack for undo operations
 */
void updateTaskStatus(void) {
    int taskId;
    int newStatus;

    displayHeader("Update Task Status");

    printf("Enter task ID: ");
    if (scanf("%d", &taskId) != 1) {
        return;
    }

    TaskNode* taskNode = searchTask(g_taskList, taskId);
    if (!taskNode) {
        printf("Task not found!\n");
        waitForKeyPress();
        return;
    }

    TaskStatus oldStatus = taskNode->data.status;

    printf("Current status: %d\n", oldStatus);
    printf("Enter new status (0: Pending, 1: In Progress, 2: Completed, 3: Cancelled): ");
    if (scanf("%d", &newStatus) != 1) {
        return;
    }

    if (newStatus >= 0 && newStatus <= 3) {
        /* Save to undo stack */
        char action[50];
        sprintf(action, "Update task %d status", taskId);
        pushStack(&g_undoStack, action, &oldStatus, sizeof(TaskStatus));

        /* Update status */
        taskNode->data.status = (TaskStatus)newStatus;

        /* Add progress record */
        addProgressRecord(taskId, oldStatus, (TaskStatus)newStatus, taskNode->data.assignedToUserId);

        printf("Task status updated successfully!\n");
    }
    else {
        printf("Invalid status!\n");
    }

    waitForKeyPress();
}

/**
 * @brief View progress timeline
 * Uses Queue to show scheduled tasks
 */
void viewProgressTimeline(void) {
    displayHeader("Progress Timeline");

    /* Calculate and display project progress */
    TaskNode* current = g_taskList;
    int totalTasks = 0;
    int completedTasks = 0;

    while (current) {
        totalTasks++;
        if (current->data.status == TASK_COMPLETED) {
            completedTasks++;
        }
        current = current->next;
    }

    if (totalTasks > 0) {
        double progress = (double)completedTasks / totalTasks * 100.0;
        printf("Overall Progress: %.2f%% (%d/%d tasks completed)\n\n", progress, completedTasks, totalTasks);
    }

    /* Display tasks from queue */
    printf("=== Scheduled Tasks (Queue) ===\n");
    Queue tempQueue = g_taskQueue;
    int index = 1;
    while (!isQueueEmpty(&tempQueue)) {
        QueueNode node = dequeueTask(&tempQueue);
        char deadlineStr[50];
        formatDate(node.scheduledTime, deadlineStr, sizeof(deadlineStr));
        printf("%d. Task ID: %d, Priority: %d, Deadline: %s\n", index++, node.taskId, node.priority, deadlineStr);
    }

    waitForKeyPress();
}

/**
 * @brief Add progress record
 * @param taskId Task ID
 * @param oldStatus Previous status
 * @param newStatus New status
 * @param userId User who made the change
 */
void addProgressRecord(int taskId, TaskStatus oldStatus, TaskStatus newStatus, int userId) {
    /* Check if progress records array is initialized */
    if (g_progressRecords == NULL) {
        return;  /* Not initialized */
    }

    if (g_progressRecordCount >= g_maxProgressRecords) {
        return;  /* No space */
    }

    g_progressRecords[g_progressRecordCount].taskId = taskId;
    g_progressRecords[g_progressRecordCount].timestamp = time(NULL);
    g_progressRecords[g_progressRecordCount].oldStatus = oldStatus;
    g_progressRecords[g_progressRecordCount].newStatus = newStatus;
    g_progressRecords[g_progressRecordCount].userId = userId;
    g_progressRecordCount++;
}

/**
 * @brief Calculate project progress percentage
 * @param projectId Project ID
 * @return Progress percentage (0.0 to 100.0)
 */
double calculateProjectProgress(int projectId) {
    TaskNode* current = g_taskList;
    int totalTasks = 0;
    int completedTasks = 0;

    while (current) {
        if (current->data.projectId == projectId) {
            totalTasks++;
            if (current->data.status == TASK_COMPLETED) {
                completedTasks++;
            }
        }
        current = current->next;
    }

    if (totalTasks == 0) {
        return 0.0;
    }

    return (double)completedTasks / totalTasks * 100.0;
}

/**
 * @brief Save progress records to binary file
 * @param filename Binary file name
 * @return 1 on success, 0 on failure
 */
int saveProgressToFile(const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        return 0;
    }

    /* Check if progress records array is initialized */
    if (g_progressRecords == NULL) {
        int zero = 0;
        fwrite(&zero, sizeof(int), 1, file);
        fclose(file);
        return 1;
    }

    fwrite(&g_progressRecordCount, sizeof(int), 1, file);
    if (g_progressRecordCount > 0) {
        fwrite(g_progressRecords, sizeof(ProgressRecord), g_progressRecordCount, file);
    }

    fclose(file);
    return 1;
}

/**
 * @brief Load progress records from binary file
 * @param filename Binary file name
 * @return 1 on success, 0 on failure
 */
int loadProgressFromFile(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        return 0;
    }

    int count;
    if (fread(&count, sizeof(int), 1, file) != 1) {
        fclose(file);
        return 0;
    }

    if (count > g_maxProgressRecords) {
        count = g_maxProgressRecords;
    }

    /* Check if progress records array is initialized */
    if (g_progressRecords == NULL) {
        /* Allocate if not already allocated */
        g_progressRecords = (ProgressRecord*)malloc(sizeof(ProgressRecord) * g_maxProgressRecords);
        if (g_progressRecords == NULL) {
            fclose(file);
            return 0;
        }
    }

    if (count > 0) {
        size_t read = fread(g_progressRecords, sizeof(ProgressRecord), count, file);
        g_progressRecordCount = (int)read;
    }
    else {
        g_progressRecordCount = 0;
    }

    fclose(file);
    return 1;
}

/* ============================================================================
 * MODULE 5: REPORTING
 * Uses: Heap (Priority-based sorting), Graph (BFS/DFS for dependency analysis)
 * ============================================================================ */

 /**
  * @brief Generate project reports for all projects
  * Generates reports for all active projects
  */
void generateProjectReports(void) {
    displayHeader("Generate Project Reports");

    /* Traverse all projects and generate reports */
    ProjectNode* current = g_projectHead;
    ProjectNode* prev = NULL;
    ProjectNode* next;
    int reportCount = 0;

    while (current) {
        if (current->status == 1) {  /* Active projects only */
            Report* report = createReport(current->projectId);
            if (report) {
                printf("\n=== Report for Project ID: %d ===\n", current->projectId);
                displayReport(report);
                saveReportsToFile(REPORTS_FILE);
                free(report);
                reportCount++;
            }
        }
        next = xorProjectNodes(prev, current->link);
        prev = current;
        current = next;
    }

    if (reportCount == 0) {
        printf("No active projects found to generate reports.\n");
    }
    else {
        printf("\nGenerated %d report(s) successfully.\n", reportCount);
    }

    waitForKeyPress();
}

/**
 * @brief Reporting Menu
 *
 * Generates project status reports including:
 * - Project timelines
 * - Task statuses
 * - Completed tasks
 * - Remaining work
 */
void reportingMenu(void) {
    const char* options[] = {
      "Generate Single Project Report",
      "Generate All Project Reports",
      "View Project Dependencies (BFS/DFS)",
      "Back to Main Menu"
    };

    int choice;

    while (1) {
        choice = getMenuChoice("Reporting", options, 4);

        if (choice == -1 || choice == 3) {
            break;
        }

        switch (choice) {
        case 0: {
            int projectId;
            printf("Enter project ID: ");
            if (scanf("%d", &projectId) != 1) {
                break;
            }
            Report* report = createReport(projectId);
            if (report) {
                displayReport(report);
                free(report);
            }
            waitForKeyPress();
            break;
        }
        case 1:
            generateProjectReports();
            break;
        case 2: {
            int startProjectId;
            printf("Enter starting project ID for dependency analysis: ");
            if (scanf("%d", &startProjectId) != 1) {
                break;
            }

            int result[100];
            int resultSize = 0;

            printf("\n=== BFS Traversal (Level-order) ===\n");
            BFS(g_projectGraph, startProjectId, result, &resultSize);
            if (resultSize > 0) {
                printf("Projects in BFS order: ");
                for (int i = 0; i < resultSize; i++) {
                    printf("%d ", result[i]);
                }
                printf("\n");
            }
            else {
                printf("No dependencies found or project not in graph.\n");
            }

            printf("\n=== DFS Traversal (Depth-first) ===\n");
            DFS(g_projectGraph, startProjectId, result, &resultSize);
            if (resultSize > 0) {
                printf("Projects in DFS order: ");
                for (int i = 0; i < resultSize; i++) {
                    printf("%d ", result[i]);
                }
                printf("\n");
            }
            else {
                printf("No dependencies found or project not in graph.\n");
            }

            waitForKeyPress();
            break;
        }
        default:
            break;
        }
    }
}
/* LCOV_EXCL_STOP */

/**
 * @brief Generate project report
 * Uses Heap to sort tasks by priority
 * @param projectId Project ID
 * @return Pointer to generated report
 */
Report* createReport(int projectId) {
    Report* report = (Report*)malloc(sizeof(Report));
    if (!report) {
        return NULL;
    }

    report->reportId = (int)time(NULL);  /* Use timestamp as ID */
    report->projectId = projectId;
    report->generatedDate = time(NULL);
    report->completedTasks = 0;
    report->pendingTasks = 0;
    report->inProgressTasks = 0;

    /* Count tasks using Double Linked List */
    TaskNode* current = g_taskList;
    while (current) {
        if (current->data.projectId == projectId) {
            switch (current->data.status) {
            case TASK_COMPLETED:
                report->completedTasks++;
                break;
            case TASK_PENDING:
                report->pendingTasks++;
                break;
            case TASK_IN_PROGRESS:
                report->inProgressTasks++;
                break;
            default:
                break;
            }
        }
        current = current->next;
    }

    int totalTasks = report->completedTasks + report->pendingTasks + report->inProgressTasks;
    if (totalTasks > 0) {
        report->completionPercentage = (double)report->completedTasks / totalTasks * 100.0;
    }
    else {
        report->completionPercentage = 0.0;
    }

    return report;
}

/**
 * @brief Display report
 * @param report Report to display
 */
void displayReport(Report* report) {
    if (!report) {
        return;
    }

    displayHeader("Project Report");

    char dateStr[50];
    formatDate(report->generatedDate, dateStr, sizeof(dateStr));

    printf("Report ID: %d\n", report->reportId);
    printf("Project ID: %d\n", report->projectId);
    printf("Generated Date: %s\n\n", dateStr);
    printf("Completed Tasks: %d\n", report->completedTasks);
    printf("Pending Tasks: %d\n", report->pendingTasks);
    printf("In Progress Tasks: %d\n", report->inProgressTasks);
    printf("Completion Percentage: %.2f%%\n", report->completionPercentage);
}

/**
 * @brief Save reports to binary file
 * @param filename Binary file name
 * @return 1 on success, 0 on failure
 */
int saveReportsToFile(const char* filename) {
    /* For simplicity, save a single report */
    FILE* file = fopen(filename, "wb");
    if (!file) {
        return 0;
    }

    /* This is a placeholder - in real implementation, save all reports */
    fclose(file);
    return 1;
}

/**
 * @brief Load reports from binary file
 * @param filename Binary file name
 * @return 1 on success, 0 on failure
 */
int loadReportsFromFile(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        return 0;
    }

    /* This is a placeholder - in real implementation, load all reports */
    fclose(file);
    return 1;
}

/* ============================================================================
 * STACK OPERATIONS - UNDO/REDO FUNCTIONALITY
 * ============================================================================ */

 /**
  * @brief Initialize stack
  * @param stack Stack to initialize
  */
void initStack(Stack* stack) {
    if (stack) {
        stack->top = -1;
    }
}

/**
 * @brief Check if stack is empty
 * @param stack Stack to check
 * @return 1 if empty, 0 otherwise
 */
int isStackEmpty(Stack* stack) {
    return (stack && stack->top == -1);
}

/**
 * @brief Check if stack is full
 * @param stack Stack to check
 * @return 1 if full, 0 otherwise
 */
int isStackFull(Stack* stack) {
    return (stack && stack->top >= UNDO_STACK_SIZE - 1);
}

/**
 * @brief Push item onto stack
 * @param stack Stack
 * @param action Action description
 * @param data Pointer to data
 * @param dataSize Size of data
 */
void pushStack(Stack* stack, const char* action, void* data, size_t dataSize) {
    if (!stack || isStackFull(stack) || !data || dataSize == 0) {
        return;
    }

    stack->top++;
    strncpy(stack->items[stack->top].action, action, 49);
    stack->items[stack->top].action[49] = '\0';

    /* Allocate memory for data copy */
    stack->items[stack->top].data = malloc(dataSize);
    if (stack->items[stack->top].data) {
        memcpy(stack->items[stack->top].data, data, dataSize);
        stack->items[stack->top].dataSize = dataSize;
    }
    else {
        stack->top--;  /* Rollback on allocation failure */
    }
}

/**
 * @brief Pop item from stack
 * @param stack Stack
 * @return Pointer to popped item, or NULL if empty
 */
UndoStackNode* popStack(Stack* stack) {
    if (!stack || isStackEmpty(stack)) {
        return NULL;
    }

    /* Free data from stack item before popping */
    if (stack->items[stack->top].data) {
        free(stack->items[stack->top].data);
        stack->items[stack->top].data = NULL;
    }

    UndoStackNode* node = (UndoStackNode*)malloc(sizeof(UndoStackNode));
    if (node) {
        strncpy(node->action, stack->items[stack->top].action, 49);
        node->action[49] = '\0';
        node->data = NULL;  /* Data already freed */
        node->dataSize = stack->items[stack->top].dataSize;
        stack->top--;
    }
    return node;
}

/**
 * @brief Peek at top of stack without removing
 * @param stack Stack
 * @return Pointer to top item, or NULL if empty
 */
UndoStackNode* peekStack(Stack* stack) {
    if (!stack || isStackEmpty(stack)) {
        return NULL;
    }

    /* Return a copy to avoid issues with stack memory */
    UndoStackNode* node = (UndoStackNode*)malloc(sizeof(UndoStackNode));
    if (node) {
        strncpy(node->action, stack->items[stack->top].action, 49);
        node->action[49] = '\0';
        node->dataSize = stack->items[stack->top].dataSize;

        /* Copy data instead of just copying pointer to avoid double-free */
        if (stack->items[stack->top].data && stack->items[stack->top].dataSize > 0) {
            node->data = malloc(stack->items[stack->top].dataSize);
            if (node->data) {
                memcpy(node->data, stack->items[stack->top].data, stack->items[stack->top].dataSize);
            }
            else {
                node->data = NULL;
                node->dataSize = 0;
            }
        }
        else {
            node->data = NULL;
        }
    }
    return node;
}

/* ============================================================================
 * QUEUE OPERATIONS - TASK SCHEDULING (FIFO)
 * ============================================================================ */

 /**
  * @brief Initialize queue
  * @param queue Queue to initialize
  */
void initQueue(Queue* queue) {
    if (queue) {
        queue->front = 0;
        queue->rear = -1;
        queue->size = 0;
    }
}

/**
 * @brief Check if queue is empty
 * @param queue Queue to check
 * @return 1 if empty, 0 otherwise
 */
int isQueueEmpty(Queue* queue) {
    return (queue && queue->size == 0);
}

/**
 * @brief Check if queue is full
 * @param queue Queue to check
 * @return 1 if full, 0 otherwise
 */
int isQueueFull(Queue* queue) {
    return (queue && queue->size >= QUEUE_SIZE);
}

/**
 * @brief Enqueue task
 * @param queue Queue
 * @param taskId Task ID
 * @param priority Priority
 * @param scheduledTime Scheduled time
 */
void enqueueTask(Queue* queue, int taskId, int priority, time_t scheduledTime) {
    if (!queue || isQueueFull(queue)) {
        return;
    }

    queue->rear = (queue->rear + 1) % QUEUE_SIZE;
    queue->items[queue->rear].taskId = taskId;
    queue->items[queue->rear].priority = priority;
    queue->items[queue->rear].scheduledTime = scheduledTime;
    queue->size++;
}

/**
 * @brief Dequeue task
 * @param queue Queue
 * @return Dequeued node
 */
QueueNode dequeueTask(Queue* queue) {
    QueueNode empty = { 0, 0, 0 };

    if (!queue || isQueueEmpty(queue)) {
        return empty;
    }

    QueueNode item = queue->items[queue->front];
    queue->front = (queue->front + 1) % QUEUE_SIZE;
    queue->size--;

    return item;
}

/**
 * @brief Peek at front of queue without removing
 * @param queue Queue
 * @return Front node, or empty node if queue is empty
 */
QueueNode peekQueue(Queue* queue) {
    QueueNode empty = { 0, 0, 0 };

    if (!queue || isQueueEmpty(queue)) {
        return empty;
    }

    return queue->items[queue->front];
}

/* ============================================================================
 * HEAP OPERATIONS - PRIORITY TASK MANAGEMENT
 * ============================================================================ */

 /**
  * @brief Create min heap
  * @param capacity Maximum capacity
  * @return Pointer to new heap
  */
Heap* createHeap(int capacity) {
    Heap* heap = (Heap*)malloc(sizeof(Heap));
    if (!heap) {
        return NULL;
    }

    heap->array = (HeapNode*)malloc(sizeof(HeapNode) * capacity);
    if (!heap->array) {
        free(heap);
        return NULL;
    }

    heap->size = 0;
    heap->capacity = capacity;

    return heap;
}

/**
 * @brief Heapify down (for min heap)
 * @param heap Heap
 * @param index Index to heapify from
 */
void heapify(Heap* heap, int index) {
    if (!heap || index < 0 || index >= heap->size) {
        return;
    }

    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < heap->size && heap->array[left].priority < heap->array[smallest].priority) {
        smallest = left;
    }

    if (right < heap->size && heap->array[right].priority < heap->array[smallest].priority) {
        smallest = right;
    }

    if (smallest != index) {
        HeapNode temp = heap->array[index];
        heap->array[index] = heap->array[smallest];
        heap->array[smallest] = temp;
        heapify(heap, smallest);
    }
}

/**
 * @brief Insert into min heap
 * @param heap Heap
 * @param taskId Task ID
 * @param priority Priority
 * @param deadline Deadline
 */
void insertHeap(Heap* heap, int taskId, int priority, time_t deadline) {
    if (!heap || heap->size >= heap->capacity) {
        return;
    }

    int index = heap->size++;
    heap->array[index].taskId = taskId;
    heap->array[index].priority = priority;
    heap->array[index].deadline = deadline;

    /* Heapify up */
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap->array[parent].priority <= heap->array[index].priority) {
            break;
        }
        HeapNode temp = heap->array[index];
        heap->array[index] = heap->array[parent];
        heap->array[parent] = temp;
        index = parent;
    }
}

/**
 * @brief Extract minimum from heap
 * @param heap Heap
 * @return Minimum node, or empty node if heap is empty
 */
HeapNode extractMinHeap(Heap* heap) {
    HeapNode empty = { 0, 0, 0 };

    if (!heap || heap->size == 0) {
        return empty;
    }

    HeapNode min = heap->array[0];
    heap->array[0] = heap->array[heap->size - 1];
    heap->size--;

    if (heap->size > 0) {
        heapify(heap, 0);
    }

    return min;
}

/**
 * @brief Get minimum without removing
 * @param heap Heap
 * @return Minimum node, or empty node if heap is empty
 */
HeapNode getMinHeap(Heap* heap) {
    HeapNode empty = { 0, 0, 0 };

    if (!heap || heap->size == 0) {
        return empty;
    }

    return heap->array[0];
}

/**
 * @brief Get heap size
 * @param heap Heap
 * @return Size of heap
 */
int getHeapSize(Heap* heap) {
    return (heap ? heap->size : 0);
}

/**
 * @brief Free heap memory
 * @param heap Heap to free
 */
void freeHeap(Heap* heap) {
    if (heap) {
        if (heap->array) {
            free(heap->array);
        }
        free(heap);
    }
}

/**
 * @brief Heap sort algorithm
 * Sorts array by priority in ascending order
 * @param array Array to sort
 * @param size Size of array
 */
void heapSort(HeapNode* array, int size) {
    if (!array || size <= 0) {
        return;
    }

    /* Build min heap */
    Heap tempHeap;
    tempHeap.array = array;
    tempHeap.size = size;
    tempHeap.capacity = size;

    for (int i = size / 2 - 1; i >= 0; i--) {
        heapify(&tempHeap, i);
    }

    /* Extract elements one by one (min heap - smallest goes to end) */
    for (int i = size - 1; i > 0; i--) {
        /* Swap root (min) with last element */
        HeapNode temp = array[0];
        array[0] = array[i];
        array[i] = temp;

        /* Reduce heap size and heapify */
        tempHeap.size = i;
        heapify(&tempHeap, 0);
    }

    /* Reverse array to get ascending order (min heap extraction gives descending) */
    for (int i = 0; i < size / 2; i++) {
        HeapNode temp = array[i];
        array[i] = array[size - 1 - i];
        array[size - 1 - i] = temp;
    }
}

/* ============================================================================
 * GRAPH OPERATIONS - BFS/DFS FOR PROJECT DEPENDENCIES
 * ============================================================================ */

 /**
  * @brief Create graph
  * @param capacity Maximum capacity
  * @return Pointer to new graph
  */
Graph* createGraph(int capacity) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    if (!graph) {
        return NULL;
    }

    graph->nodes = (GraphNode**)malloc(sizeof(GraphNode*) * capacity);
    if (!graph->nodes) {
        free(graph);
        return NULL;
    }

    for (int i = 0; i < capacity; i++) {
        graph->nodes[i] = NULL;
    }

    graph->nodeCount = 0;
    graph->capacity = capacity;

    return graph;
}

/**
 * @brief Add node to graph
 * @param graph Graph
 * @param projectId Project ID
 */
void addGraphNode(Graph* graph, int projectId) {
    if (!graph || projectId < 0 || projectId >= graph->capacity) {
        return;
    }

    if (graph->nodes[projectId] == NULL) {
        GraphNode* newNode = (GraphNode*)malloc(sizeof(GraphNode));
        if (!newNode) {
            return;
        }

        newNode->projectId = projectId;
        newNode->neighbors = NULL;
        newNode->neighborCount = 0;
        newNode->capacity = 0;
        newNode->visited = 0;

        graph->nodes[projectId] = newNode;
        graph->nodeCount++;
    }
}

/**
 * @brief Add edge to graph (project dependency)
 * @param graph Graph
 * @param from Source project ID
 * @param to Destination project ID
 */
void addGraphEdge(Graph* graph, int from, int to) {
    if (!graph || from < 0 || from >= graph->capacity || to < 0 || to >= graph->capacity) {
        return;
    }

    addGraphNode(graph, from);
    addGraphNode(graph, to);

    GraphNode* fromNode = graph->nodes[from];

    /* Resize if needed */
    if (fromNode->neighborCount >= fromNode->capacity) {
        int newCapacity = fromNode->capacity == 0 ? 4 : fromNode->capacity * 2;
        GraphNode** newNeighbors = (GraphNode**)realloc(fromNode->neighbors, sizeof(GraphNode*) * newCapacity);
        if (newNeighbors == NULL) {
            return;  /* Memory allocation failed */
        }
        fromNode->neighbors = newNeighbors;
        fromNode->capacity = newCapacity;
    }

    fromNode->neighbors[fromNode->neighborCount++] = graph->nodes[to];
}

/**
 * @brief Breadth-First Search
 * @param graph Graph
 * @param startProjectId Starting project ID
 * @param result Output array
 * @param resultSize Output size
 */
void BFS(Graph* graph, int startProjectId, int* result, int* resultSize) {
    if (!graph || startProjectId < 0 || startProjectId >= graph->capacity || !result || !resultSize) {
        return;
    }

    resetGraphVisited(graph);

    if (graph->nodes[startProjectId] == NULL) {
        *resultSize = 0;
        return;
    }

    /* Simple queue implementation */
    int queue[100];
    int front = 0, rear = 0;

    queue[rear++] = startProjectId;
    graph->nodes[startProjectId]->visited = 1;

    *resultSize = 0;

    while (front < rear) {
        int currentId = queue[front++];
        result[(*resultSize)++] = currentId;

        GraphNode* current = graph->nodes[currentId];
        for (int i = 0; i < current->neighborCount; i++) {
            if (!current->neighbors[i]->visited) {
                current->neighbors[i]->visited = 1;
                queue[rear++] = current->neighbors[i]->projectId;
            }
        }
    }
}

/**
 * @brief DFS utility function (recursive helper)
 * @param graph Graph
 * @param projectId Current project ID
 * @param result Output array
 * @param resultSize Output size (updated)
 */
static void DFSUtil(Graph* graph, int projectId, int* result, int* resultSize) {
    if (!graph || projectId < 0 || projectId >= graph->capacity || !result || !resultSize || !graph->nodes) {
        return;
    }

    GraphNode* node = graph->nodes[projectId];
    if (!node || node->visited) {
        return;
    }

    /* Mark as visited */
    node->visited = 1;

    /* Add to result */
    result[*resultSize] = projectId;
    (*resultSize)++;

    /* Visit all neighbors */
    if (node->neighbors != NULL) {
        for (int i = 0; i < node->neighborCount; i++) {
            if (node->neighbors[i] && !node->neighbors[i]->visited) {
                DFSUtil(graph, node->neighbors[i]->projectId, result, resultSize);
            }
        }
    }
}

/**
 * @brief Depth-First Search
 * @param graph Graph
 * @param startProjectId Starting project ID
 * @param result Output array
 * @param resultSize Output size
 */
void DFS(Graph* graph, int startProjectId, int* result, int* resultSize) {
    if (!graph || startProjectId < 0 || startProjectId >= graph->capacity || !result || !resultSize) {
        return;
    }

    resetGraphVisited(graph);
    *resultSize = 0;
    DFSUtil(graph, startProjectId, result, resultSize);
}

/**
 * @brief Reset visited flags in graph
 * @param graph Graph
 */
void resetGraphVisited(Graph* graph) {
    if (!graph || !graph->nodes || graph->capacity <= 0) {
        return;
    }

    for (int i = 0; i < graph->capacity; i++) {
        if (graph->nodes[i] != NULL) {
            graph->nodes[i]->visited = 0;
        }
    }
}

/**
 * @brief Free graph memory
 * @param graph Graph to free
 */
void freeGraph(Graph* graph) {
    if (!graph) {
        return;
    }

    if (graph->nodes != NULL && graph->capacity > 0) {
        for (int i = 0; i < graph->capacity; i++) {
            if (graph->nodes[i] != NULL) {
                if (graph->nodes[i]->neighbors != NULL) {
                    free(graph->nodes[i]->neighbors);
                    graph->nodes[i]->neighbors = NULL;
                }
                free(graph->nodes[i]);
                graph->nodes[i] = NULL;
            }
        }
        free(graph->nodes);
        graph->nodes = NULL;
    }

    free(graph);
}