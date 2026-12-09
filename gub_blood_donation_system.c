#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100
#define LIMIT 500
#define AREAS 6

/* ================= DATA STRUCTURES ================= */

typedef struct {
    int year, month, day;
} Date;

typedef struct {
    int id, area, donations, hasDonated;
    char name[40], blood[5], phone[16];
} Donor;

typedef struct Node {
    Donor d;
    struct Node *next;
} Node;

typedef struct {
    int id, area, priority, type;
    char patient[40], blood[5];
} Request;

typedef struct {
    Request r;
    int donorID;
    char donorName[40];
    Date donationDate;
} History;

typedef struct Tree {
    int id;
    struct Tree *left, *right;
} Tree;

typedef struct {
    Donor d;
    int distance;
} Candidate;

/* ================= GLOBAL STATE ================= */

Node *head = NULL;
int donorCount = 0, nextID = 1;

Request normalQ[MAX], emergencyHeap[MAX];
int front = 0, rear = -1, qCount = 0, heapSize = 0;

History history[LIMIT];
int historyCount = 0, nextRequestID = 1;

const char areas[AREAS][20] = {
    "Dhaka North", "Dhaka South", "Gazipur",
    "Narayanganj", "Narsingdi", "GUB Campus"
};

const int graph[AREAS][AREAS] = {
    {0, 1, 1, 0, 0, 1},
    {1, 0, 0, 1, 0, 1},
    {1, 0, 0, 0, 1, 1},
    {0, 1, 0, 0, 1, 1},
    {0, 0, 1, 1, 0, 1},
    {1, 1, 1, 1, 1, 0}
};

/* ================= INPUT & DATE HELPERS ================= */

int readInt(const char *msg) {
    char buf[100], extra;
    int val;
    while (1) {
        printf("%s", msg);
        if (!fgets(buf, sizeof(buf), stdin)) return 0;
        if (sscanf(buf, " %d %c", &val, &extra) == 1) return val;
        printf("Invalid input! Try again.\n");
    }
}

void readText(const char *msg, char *out, int size) {
    printf("%s", msg);
    if (!fgets(out, size, stdin)) {
        out[0] = '\0';
        return;
    }
    out[strcspn(out, "\n")] = '\0';
}

void getToday(Date *d) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    d->year = t->tm_year + 1900;
    d->month = t->tm_mon + 1;
    d->day = t->tm_mday;
}

void printDate(Date d) {
    printf("%02d-%02d-%04d", d.day, d.month, d.year);
}

int isValidArea(int a) {
    return a >= 1 && a <= AREAS;
}

void printAreas(void) {
    printf("\n--- Areas ---\n");
    for (int i = 0; i < AREAS; i++)
        printf("%d. %s\n", i + 1, areas[i]);
}

int askFourMonthsCompleted(void) {
    int ans = readInt("Has it been 4 months since last donation? (1=Yes, 0=No): ");
    while (ans != 0 && ans != 1) {
        printf("Invalid choice!\n");
        ans = readInt("Has it been 4 months since last donation? (1=Yes, 0=No): ");
    }
    if (!ans) {
        printf("4 months not completed yet. Please apply for the donor list once 4 months are completed.\n");
        return 0;
    }
    return 1;
}

/* ================= LINKED LIST (DONORS) ================= */

Node *findDonor(int id) {
    for (Node *p = head; p; p = p->next)
        if (p->d.id == id) return p;
    return NULL;
}

void insertDonor(Donor d) {
    Node *p = malloc(sizeof(Node));
    if (!p) {
        printf("Memory allocation failed!\n");
        return;
    }
    p->d = d;
    p->next = head;
    head = p;
    donorCount++;
}

void printDonorHeader(void) {
    printf("\n%-5s %-18s %-8s %-16s %-15s %-8s\n",
           "ID", "NAME", "BLOOD", "AREA", "PHONE", "COUNT");
    printf("--------------------------------------------------------------------------\n");
}

void printDonorRow(Donor d) {
    printf("%-5d %-18s %-8s %-16s %-15s %-8d\n",
           d.id, d.name, d.blood, areas[d.area - 1], d.phone, d.donations);
}

void registerDonor(void) {
    if (donorCount >= LIMIT) {
        printf("Donor limit reached!\n");
        return;
    }

    Donor d;
    d.id = nextID;
    readText("Donor Name: ", d.name, sizeof(d.name));
    readText("Blood Group: ", d.blood, sizeof(d.blood));

    printAreas();
    d.area = readInt("Select Area: ");
    if (!isValidArea(d.area)) {
        printf("Invalid area!\n");
        return;
    }

    readText("Phone Number: ", d.phone, sizeof(d.phone));

    d.donations = readInt("Total Previous Donations: ");
    while (d.donations < 0) {
        printf("Invalid count!\n");
        d.donations = readInt("Total Previous Donations: ");
    }
    d.hasDonated = (d.donations > 0) ? 1 : 0;

    if (!askFourMonthsCompleted()) {
        return;
    }

    nextID++;
    insertDonor(d);
    printf("Donor registered! ID: %d\n", d.id);
}

void updateDonor(void) {
    int id = readInt("Enter Donor ID: ");
    Node *p = findDonor(id);
    if (!p) {
        printf("Donor not found!\n");
        return;
    }

    printf("\n1.Name  2.Blood  3.Area  4.Phone  5.Donation Count  6.All\n");
    int c = readInt("Choice: ");
    if (c < 1 || c > 6) {
        printf("Invalid choice!\n");
        return;
    }

    if (c == 1 || c == 6) readText("New Name: ", p->d.name, sizeof(p->d.name));
    if (c == 2 || c == 6) readText("New Blood Group: ", p->d.blood, sizeof(p->d.blood));
    if (c == 3 || c == 6) {
        printAreas();
        int a = readInt("New Area: ");
        if (!isValidArea(a)) {
            printf("Invalid area!\n");
            return;
        }
        p->d.area = a;
    }
    if (c == 4 || c == 6) readText("New Phone: ", p->d.phone, sizeof(p->d.phone));
    if (c == 5 || c == 6) {
        int cnt = readInt("Total Previous Donations: ");
        while (cnt < 0) {
            printf("Invalid count!\n");
            cnt = readInt("Total Previous Donations: ");
        }
        p->d.donations = cnt;
        p->d.hasDonated = (cnt > 0) ? 1 : 0;
    }

    printf("Donor updated successfully!\n");
}

void displayDonors(void) {
    if (!head) {
        printf("No donors available!\n");
        return;
    }
    printDonorHeader();
    for (Node *p = head; p; p = p->next) printDonorRow(p->d);
    printf("Total Donors: %d\n", donorCount);
}

void freeDonors(void) {
    while (head) {
        Node *p = head;
        head = head->next;
        free(p);
    }
    donorCount = 0;
}

/* ================= BST (ID SEARCH) ================= */

Tree *bstInsert(Tree *root, int id) {
    if (!root) {
        Tree *p = malloc(sizeof(Tree));
        if (!p) return NULL;
        p->id = id;
        p->left = p->right = NULL;
        return p;
    }
    if (id < root->id) root->left = bstInsert(root->left, id);
    else if (id > root->id) root->right = bstInsert(root->right, id);
    return root;
}

Tree *bstSearch(Tree *root, int id) {
    if (!root || root->id == id) return root;
    return (id < root->id) ? bstSearch(root->left, id) : bstSearch(root->right, id);
}

void bstFree(Tree *root) {
    if (!root) return;
    bstFree(root->left);
    bstFree(root->right);
    free(root);
}

void searchDonor(void) {
    printf("\n1. Search by ID (BST)\n2. Search by Blood Group\n3. Search by Area\n");
    int c = readInt("Choice: ");

    if (c == 1) {
        int id = readInt("Enter Donor ID: ");
        Tree *root = NULL;
        for (Node *p = head; p; p = p->next) root = bstInsert(root, p->d.id);
        if (bstSearch(root, id)) {
            printDonorHeader();
            printDonorRow(findDonor(id)->d);
        } else {
            printf("Donor not found!\n");
        }
        bstFree(root);
        return;
    }

    char blood[5];
    int area = 0, found = 0;
    if (c == 2) {
        readText("Blood Group: ", blood, sizeof(blood));
    } else if (c == 3) {
        printAreas();
        area = readInt("Select Area: ");
        if (!isValidArea(area)) {
            printf("Invalid area!\n");
            return;
        }
    } else {
        printf("Invalid choice!\n");
        return;
    }

    for (Node *p = head; p; p = p->next) {
        if ((c == 2 && strcmp(p->d.blood, blood) == 0) ||
            (c == 3 && p->d.area == area)) {
            if (!found) printDonorHeader();
            printDonorRow(p->d);
            found = 1;
        }
    }
    if (!found) printf("No matching donor found!\n");
}

/* ================= QUEUE & MAX HEAP (REQUESTS) ================= */

void enqueue(Request r) {
    if (qCount == MAX) {
        printf("Normal Queue full!\n");
        return;
    }
    rear = (rear + 1) % MAX;
    normalQ[rear] = r;
    qCount++;
}

Request dequeue(void) {
    Request r = normalQ[front];
    front = (front + 1) % MAX;
    qCount--;
    if (qCount == 0) {
        front = 0;
        rear = -1;
    }
    return r;
}

void swapReq(Request *a, Request *b) {
    Request t = *a;
    *a = *b;
    *b = t;
}

void heapPush(Request r) {
    if (heapSize == MAX) {
        printf("Emergency Heap full!\n");
        return;
    }
    int i = heapSize++;
    emergencyHeap[i] = r;
    while (i > 0 && emergencyHeap[(i - 1) / 2].priority < emergencyHeap[i].priority) {
        swapReq(&emergencyHeap[(i - 1) / 2], &emergencyHeap[i]);
        i = (i - 1) / 2;
    }
}

Request heapPop(void) {
    Request r = emergencyHeap[0];
    emergencyHeap[0] = emergencyHeap[--heapSize];
    int i = 0;
    while (1) {
        int l = 2 * i + 1, rt = 2 * i + 2, largest = i;
        if (l < heapSize && emergencyHeap[l].priority > emergencyHeap[largest].priority) largest = l;
        if (rt < heapSize && emergencyHeap[rt].priority > emergencyHeap[largest].priority) largest = rt;
        if (largest == i) break;
        swapReq(&emergencyHeap[i], &emergencyHeap[largest]);
        i = largest;
    }
    return r;
}

void requeueRequest(Request r) {
    if (r.type == 2) heapPush(r);
    else enqueue(r);
}

void addRequest(int type) {
    if ((type == 1 && qCount == MAX) || (type == 2 && heapSize == MAX)) {
        printf("Request storage full!\n");
        return;
    }

    Request r;
    r.id = nextRequestID++;
    r.type = type;
    r.priority = 0;

    readText("Patient Name: ", r.patient, sizeof(r.patient));
    readText("Required Blood Group: ", r.blood, sizeof(r.blood));

    printAreas();
    r.area = readInt("Patient Area: ");
    if (!isValidArea(r.area)) {
        printf("Invalid area!\n");
        nextRequestID--;
        return;
    }

    if (type == 2) {
        r.priority = readInt("Emergency Priority (1-10): ");
        if (r.priority < 1 || r.priority > 10) {
            printf("Invalid priority!\n");
            nextRequestID--;
            return;
        }
        heapPush(r);
    } else {
        enqueue(r);
    }
    printf("Request added! ID: %d\n", r.id);
}

void displayRequests(void) {
    if (qCount == 0 && heapSize == 0) {
        printf("No active requests!\n");
        return;
    }
    printf("\n--- Normal Requests (FIFO) ---\n");
    for (int i = 0; i < qCount; i++) {
        Request rq = normalQ[(front + i) % MAX];
        printf("ID: %d | %s | Blood: %s | Area: %s\n",
               rq.id, rq.patient, rq.blood, areas[rq.area - 1]);
    }
    printf("\n--- Emergency Requests (Max Heap) ---\n");
    for (int i = 0; i < heapSize; i++) {
        Request rq = emergencyHeap[i];
        printf("ID: %d | %s | Blood: %s | Area: %s | Priority: %d\n",
               rq.id, rq.patient, rq.blood, areas[rq.area - 1], rq.priority);
    }
}

/* ================= GRAPH, SORTING & ASSIGNMENT ================= */

void getDistances(int start, int dist[]) {
    int visited[AREAS] = {0}, q[AREAS], f = 0, r = 0;
    for (int i = 0; i < AREAS; i++) dist[i] = 999;
    dist[start] = 0;
    visited[start] = 1;
    q[r++] = start;

    while (f < r) {
        int u = q[f++];
        for (int v = 0; v < AREAS; v++) {
            if (graph[u][v] && !visited[v]) {
                visited[v] = 1;
                dist[v] = dist[u] + 1;
                q[r++] = v;
            }
        }
    }
}

void sortCandidates(Candidate a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (a[j].distance > a[j + 1].distance) {
                Candidate tmp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = tmp;
            }
        }
    }
}

void assignDonor(void) {
    if (heapSize == 0 && qCount == 0) {
        printf("No active requests!\n");
        return;
    }

    Request r = (heapSize > 0) ? heapPop() : dequeue();
    Date today;
    int dist[AREAS], n = 0, found = 0;
    Candidate a[LIMIT];

    getToday(&today);
    getDistances(r.area - 1, dist);

    for (Node *p = head; p; p = p->next) {
        if (strcmp(p->d.blood, r.blood) == 0) {
            a[n++] = (Candidate){p->d, dist[p->d.area - 1]};
        }
    }

    if (n == 0) {
        printf("No matching donor for %s! Request stays active.\n", r.blood);
        requeueRequest(r);
        return;
    }

    sortCandidates(a, n);
    printf("\n%-5s %-18s %-8s %-16s %-10s\n",
           "ID", "NAME", "BLOOD", "AREA", "DISTANCE");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-18s %-8s %-16s %-10d\n",
               a[i].d.id, a[i].d.name, a[i].d.blood, areas[a[i].d.area - 1], a[i].distance);
    }

    int selected = readInt("\n0. Cancel | Enter Donor ID: ");
    if (selected == 0) {
        requeueRequest(r);
        printf("Cancelled.\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        if (a[i].d.id == selected) {
            found = 1;
            break;
        }
    }

    Node *p = found ? findDonor(selected) : NULL;
    if (!p) {
        printf("Invalid donor selection!\n");
        requeueRequest(r);
        return;
    }

    p->d.hasDonated = 1;
    p->d.donations++;

    if (historyCount < LIMIT) {
        History h = {r, p->d.id, "", today};
        strcpy(h.donorName, p->d.name);
        history[historyCount++] = h;
    }

    printf("Assigned! Patient: %s | Donor: %s | Date: ", r.patient, p->d.name);
    printDate(today);
    printf("\n");
}

void displayHistory(void) {
    if (historyCount == 0) {
        printf("No completed donations yet!\n");
        return;
    }
    printf("\n--- Completed History ---\n");
    for (int i = 0; i < historyCount; i++) {
        printf("Req #%d | Patient: %s | Blood: %s | Donor: %s (ID %d) | Date: ",
               history[i].r.id, history[i].r.patient, history[i].r.blood,
               history[i].donorName, history[i].donorID);
        printDate(history[i].donationDate);
        printf("\n");
    }
}

void displayNetwork(void) {
    printf("\n%-18s", "AREA");
    for (int i = 0; i < AREAS; i++) printf("%d ", i + 1);
    printf("\n");
    for (int i = 0; i < AREAS; i++) {
        printf("%-18s", areas[i]);
        for (int j = 0; j < AREAS; j++) printf("%d ", graph[i][j]);
        printf("\n");
    }
}

void graphBFS(void) {
    printAreas();
    int start = readInt("Start Area: ");
    if (!isValidArea(start)) {
        printf("Invalid area!\n");
        return;
    }
    start--;

    int visited[AREAS] = {0}, dist[AREAS], q[AREAS], f = 0, r = 0;
    for (int i = 0; i < AREAS; i++) dist[i] = -1;
    visited[start] = 1;
    dist[start] = 0;
    q[r++] = start;

    printf("\n--- BFS ---\n");
    while (f < r) {
        int u = q[f++];
        printf("Level %d | %s\n", dist[u], areas[u]);
        for (int v = 0; v < AREAS; v++) {
            if (graph[u][v] && !visited[v]) {
                visited[v] = 1;
                dist[v] = dist[u] + 1;
                q[r++] = v;
            }
        }
    }
}

void dfsVisit(int u, int visited[]) {
    visited[u] = 1;
    printf("%s\n", areas[u]);
    for (int v = 0; v < AREAS; v++) {
        if (graph[u][v] && !visited[v]) dfsVisit(v, visited);
    }
}

void graphDFS(void) {
    printAreas();
    int start = readInt("Start Area: ");
    if (!isValidArea(start)) {
        printf("Invalid area!\n");
        return;
    }
    int visited[AREAS] = {0};
    printf("\n--- DFS ---\n");
    dfsVisit(start - 1, visited);
}

/* ================= MENUS & MAIN ================= */

void requestMenu(void) {
    int c;
    do {
        printf("\n1.Normal Req  2.Emergency Req  3.View Req  4.Assign Donor  5.History  6.Back\n");
        c = readInt("Choice: ");
        switch (c) {
            case 1: addRequest(1); break;
            case 2: addRequest(2); break;
            case 3: displayRequests(); break;
            case 4: assignDonor(); break;
            case 5: displayHistory(); break;
            case 6: break;
            default: printf("Invalid choice!\n");
        }
    } while (c != 6);
}

void networkMenu(void) {
    int c;
    do {
        printf("\n1.Matrix  2.BFS  3.DFS  4.Back\n");
        c = readInt("Choice: ");
        switch (c) {
            case 1: displayNetwork(); break;
            case 2: graphBFS(); break;
            case 3: graphDFS(); break;
            case 4: break;
            default: printf("Invalid choice!\n");
        }
    } while (c != 4);
}

int login(void) {
    char id[30], pass[30];
    for (int i = 1; i <= 3; i++) {
        printf("\n=== Admin Login (%d/3) ===\n", i);
        readText("User ID: ", id, sizeof(id));
        readText("Password: ", pass, sizeof(pass));
        if (strcmp(id, "admin") == 0 && strcmp(pass, "1234") == 0) {
            printf("Login successful!\n");
            return 1;
        }
        printf("Wrong credentials!\n");
    }
    printf("Access denied!\n");
    return 0;
}

int main(void) {
    if (!login()) return 0;

    int choice;
    do {
        printf("\n=== Blood Donation System ===\n");
        printf("1.Register  2.Update  3.Display  4.Search  5.Requests  6.Network  7.Exit\n");
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: registerDonor(); break;
            case 2: updateDonor(); break;
            case 3: displayDonors(); break;
            case 4: searchDonor(); break;
            case 5: requestMenu(); break;
            case 6: networkMenu(); break;
            case 7: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 7);

    freeDonors();
    return 0;
}
