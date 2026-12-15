#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100
#define LIMIT 500
#define AREAS 6

/* ================= SYSTEM MODELS ================= */

typedef struct {
    int year, month, day;
} Date;

typedef struct {
    int id, area, donations, hasDonated;
    char name[40], blood[5], phone[16];
} Donor;

typedef struct DonorNode {
    Donor d;
    struct DonorNode *next;
} DonorNode;

typedef struct IdNode {
    int id;
    DonorNode *ref;
    struct IdNode *left, *right;
} IdNode;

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

typedef struct {
    int histIndex;
    int prevDonations;
    int prevHasDonated;
} UndoRecord;

typedef struct {
    Donor d;
    int distance;
} Candidate;

/* ================= SYSTEM STATE ================= */

DonorNode *donorHead = NULL;
IdNode *idIndexRoot = NULL;
int donorCount = 0, nextDonorID = 1;

Request normalQ[MAX], emergencyHeap[MAX];
int front = 0, rear = -1, qCount = 0, heapSize = 0;

History history[LIMIT];
int historyCount = 0, nextRequestID = 1;

UndoRecord undoStack[LIMIT];
int undoTop = -1;

const char areas[AREAS][20] = {
    "Dhaka North", "Dhaka South", "Gazipur",
    "Narayanganj", "Narsingdi", "GUB Campus"
};

const int areaGraph[AREAS][AREAS] = {
    {0, 1, 1, 0, 0, 1},
    {1, 0, 0, 1, 0, 1},
    {1, 0, 0, 0, 1, 1},
    {0, 1, 0, 0, 1, 1},
    {0, 0, 1, 1, 0, 1},
    {1, 1, 1, 1, 1, 0}
};

/* ================= INPUT & UTILITY HELPERS ================= */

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
    printf("\n--- GUB & Nearby Areas ---\n");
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
        printf("4 months not completed yet. Apply once eligible.\n");
        return 0;
    }
    return 1;
}

/* ================= DONOR INDEX & REGISTRY ================= */

IdNode *insertIdIndex(IdNode *root, int id, DonorNode *ref) {
    if (!root) {
        IdNode *node = malloc(sizeof(IdNode));
        if (!node) return NULL;
        node->id = id;
        node->ref = ref;
        node->left = node->right = NULL;
        return node;
    }
    if (id < root->id) root->left = insertIdIndex(root->left, id, ref);
    else if (id > root->id) root->right = insertIdIndex(root->right, id, ref);
    return root;
}

DonorNode *findDonorByID(int id) {
    IdNode *curr = idIndexRoot;
    while (curr) {
        if (id == curr->id) return curr->ref;
        curr = (id < curr->id) ? curr->left : curr->right;
    }
    return NULL;
}

void freeIdIndex(IdNode *root) {
    if (!root) return;
    freeIdIndex(root->left);
    freeIdIndex(root->right);
    free(root);
}

void addDonorToRegistry(Donor d) {
    DonorNode *node = malloc(sizeof(DonorNode));
    if (!node) {
        printf("Memory allocation failed!\n");
        return;
    }
    node->d = d;
    node->next = donorHead;
    donorHead = node;
    donorCount++;
    idIndexRoot = insertIdIndex(idIndexRoot, d.id, node);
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
        printf("Donor registry limit reached!\n");
        return;
    }

    Donor d;
    d.id = nextDonorID;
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

    if (!askFourMonthsCompleted()) return;

    nextDonorID++;
    addDonorToRegistry(d);
    printf("Donor registered! ID: %d\n", d.id);
}

void updateDonor(void) {
    int id = readInt("Enter Donor ID: ");
    DonorNode *p = findDonorByID(id);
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

    printf("Donor info updated!\n");
}

void displayDonors(void) {
    if (!donorHead) {
        printf("No donors registered yet!\n");
        return;
    }
    printDonorHeader();
    for (DonorNode *p = donorHead; p; p = p->next) printDonorRow(p->d);
    printf("Total Donors: %d\n", donorCount);
}

void searchDonor(void) {
    printf("\n1.By Donor ID  2.By Blood Group  3.By Area\n");
    int c = readInt("Choice: ");

    if (c == 1) {
        int id = readInt("Enter Donor ID: ");
        DonorNode *p = findDonorByID(id);
        if (!p) {
            printf("Donor not found!\n");
            return;
        }
        printDonorHeader();
        printDonorRow(p->d);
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

    for (DonorNode *p = donorHead; p; p = p->next) {
        if ((c == 2 && strcmp(p->d.blood, blood) == 0) ||
            (c == 3 && p->d.area == area)) {
            if (!found) printDonorHeader();
            printDonorRow(p->d);
            found = 1;
        }
    }
    if (!found) printf("No matching donor found!\n");
}

void cleanupDonors(void) {
    while (donorHead) {
        DonorNode *p = donorHead;
        donorHead = donorHead->next;
        free(p);
    }
    freeIdIndex(idIndexRoot);
    idIndexRoot = NULL;
    donorCount = 0;
}

/* ================= BLOOD REQUESTS & TRIAGE ================= */

void enqueueNormal(Request r) {
    if (qCount == MAX) {
        printf("Standard request queue full!\n");
        return;
    }
    rear = (rear + 1) % MAX;
    normalQ[rear] = r;
    qCount++;
}

Request dequeueNormal(void) {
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

void pushEmergency(Request r) {
    if (heapSize == MAX) {
        printf("Emergency triage queue full!\n");
        return;
    }
    int i = heapSize++;
    emergencyHeap[i] = r;
    while (i > 0 && emergencyHeap[(i - 1) / 2].priority < emergencyHeap[i].priority) {
        swapReq(&emergencyHeap[(i - 1) / 2], &emergencyHeap[i]);
        i = (i - 1) / 2;
    }
}

Request popEmergency(void) {
    Request r = emergencyHeap[0];
    emergencyHeap[0] = emergencyHeap[--heapSize];
    int i = 0;
    while (1) {
        int l = 2 * i + 1, rt = 2 * i + 2, top = i;
        if (l < heapSize && emergencyHeap[l].priority > emergencyHeap[top].priority) top = l;
        if (rt < heapSize && emergencyHeap[rt].priority > emergencyHeap[top].priority) top = rt;
        if (top == i) break;
        swapReq(&emergencyHeap[i], &emergencyHeap[top]);
        i = top;
    }
    return r;
}

void returnRequest(Request r) {
    if (r.type == 2) pushEmergency(r);
    else enqueueNormal(r);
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
        r.priority = readInt("Emergency Severity (1-10): ");
        if (r.priority < 1 || r.priority > 10) {
            printf("Invalid severity!\n");
            nextRequestID--;
            return;
        }
        pushEmergency(r);
    } else {
        enqueueNormal(r);
    }
    printf("Request logged! ID: %d\n", r.id);
}

void displayRequests(void) {
    if (qCount == 0 && heapSize == 0) {
        printf("No pending requests!\n");
        return;
    }
    printf("\n--- Emergency Requests (High Priority First) ---\n");
    for (int i = 0; i < heapSize; i++) {
        Request rq = emergencyHeap[i];
        printf("ID: %d | %s | Blood: %s | Area: %s | Severity: %d\n",
               rq.id, rq.patient, rq.blood, areas[rq.area - 1], rq.priority);
    }
    printf("\n--- Standard Requests (Arrival Order) ---\n");
    for (int i = 0; i < qCount; i++) {
        Request rq = normalQ[(front + i) % MAX];
        printf("ID: %d | %s | Blood: %s | Area: %s\n",
               rq.id, rq.patient, rq.blood, areas[rq.area - 1]);
    }
}

/* ================= DISPATCH, UNDO STACK & AREA ROUTING ================= */

void getAreaDistances(int start, int dist[]) {
    int visited[AREAS] = {0}, q[AREAS], f = 0, r = 0;
    for (int i = 0; i < AREAS; i++) dist[i] = 999;
    dist[start] = 0;
    visited[start] = 1;
    q[r++] = start;

    while (f < r) {
        int u = q[f++];
        for (int v = 0; v < AREAS; v++) {
            if (areaGraph[u][v] && !visited[v]) {
                visited[v] = 1;
                dist[v] = dist[u] + 1;
                q[r++] = v;
            }
        }
    }
}

void sortByProximity(Candidate a[], int n) {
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

void pushUndo(UndoRecord rec) {
    if (undoTop < LIMIT - 1) undoStack[++undoTop] = rec;
}

void undoLastAssignment(void) {
    if (undoTop < 0) {
        printf("Nothing to undo!\n");
        return;
    }

    UndoRecord rec = undoStack[undoTop--];
    History h = history[rec.histIndex];
    DonorNode *p = findDonorByID(h.donorID);

    if (p) {
        p->d.donations = rec.prevDonations;
        p->d.hasDonated = rec.prevHasDonated;
    }

    if (rec.histIndex == historyCount - 1) {
        historyCount--;
    }

    returnRequest(h.r);
    printf("Undid assignment for Request #%d (%s) and restored Donor ID %d.\n",
           h.r.id, h.r.patient, h.donorID);
}

void assignDonor(void) {
    if (heapSize == 0 && qCount == 0) {
        printf("No pending requests!\n");
        return;
    }

    Request r = (heapSize > 0) ? popEmergency() : dequeueNormal();
    Date today;
    int dist[AREAS], n = 0, validChoice = 0;
    Candidate list[LIMIT];

    getToday(&today);
    getAreaDistances(r.area - 1, dist);

    for (DonorNode *p = donorHead; p; p = p->next) {
        if (strcmp(p->d.blood, r.blood) == 0) {
            list[n++] = (Candidate){p->d, dist[p->d.area - 1]};
        }
    }

    if (n == 0) {
        printf("No donor found for %s! Request kept pending.\n", r.blood);
        returnRequest(r);
        return;
    }

    sortByProximity(list, n);
    printf("\n%-5s %-18s %-8s %-16s %-10s\n",
           "ID", "NAME", "BLOOD", "AREA", "HOPS");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-18s %-8s %-16s %-10d\n",
               list[i].d.id, list[i].d.name, list[i].d.blood,
               areas[list[i].d.area - 1], list[i].distance);
    }

    int selected = readInt("\n0. Cancel | Enter Donor ID: ");
    if (selected == 0) {
        returnRequest(r);
        printf("Assignment cancelled.\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        if (list[i].d.id == selected) {
            validChoice = 1;
            break;
        }
    }

    DonorNode *p = validChoice ? findDonorByID(selected) : NULL;
    if (!p) {
        printf("Invalid donor selection!\n");
        returnRequest(r);
        return;
    }

    int prevDonations = p->d.donations;
    int prevHasDonated = p->d.hasDonated;

    p->d.hasDonated = 1;
    p->d.donations++;

    if (historyCount < LIMIT) {
        History h = {r, p->d.id, "", today};
        strcpy(h.donorName, p->d.name);
        history[historyCount] = h;
        pushUndo((UndoRecord){historyCount, prevDonations, prevHasDonated});
        historyCount++;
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
    printf("\n--- Donation Log ---\n");
    for (int i = 0; i < historyCount; i++) {
        printf("Req #%d | Patient: %s | Blood: %s | Donor: %s (ID %d) | Date: ",
               history[i].r.id, history[i].r.patient, history[i].r.blood,
               history[i].donorName, history[i].donorID);
        printDate(history[i].donationDate);
        printf("\n");
    }
}

void displayAreaMap(void) {
    printf("\n%-18s", "AREA");
    for (int i = 0; i < AREAS; i++) printf("%d ", i + 1);
    printf("\n");
    for (int i = 0; i < AREAS; i++) {
        printf("%-18s", areas[i]);
        for (int j = 0; j < AREAS; j++) printf("%d ", areaGraph[i][j]);
        printf("\n");
    }
}

void checkNearbyAreas(void) {
    printAreas();
    int start = readInt("Select Starting Area: ");
    if (!isValidArea(start)) {
        printf("Invalid area!\n");
        return;
    }
    int dist[AREAS];
    getAreaDistances(start - 1, dist);

    printf("\n--- Reachability from %s ---\n", areas[start - 1]);
    for (int i = 0; i < AREAS; i++) {
        if (dist[i] == 999) printf("%s: Unreachable\n", areas[i]);
        else printf("%s: %d hop(s)\n", areas[i], dist[i]);
    }
}

/* ================= MENUS & ENTRY POINT ================= */

void requestDesk(void) {
    int c;
    do {
        printf("\n1.Standard Req  2.Emergency Req  3.Pending List  4.Assign Donor  5.Undo Last  6.History  7.Back\n");
        c = readInt("Choice: ");
        switch (c) {
            case 1: addRequest(1); break;
            case 2: addRequest(2); break;
            case 3: displayRequests(); break;
            case 4: assignDonor(); break;
            case 5: undoLastAssignment(); break;
            case 6: displayHistory(); break;
            case 7: break;
            default: printf("Invalid choice!\n");
        }
    } while (c != 7);
}

void areaDesk(void) {
    int c;
    do {
        printf("\n1.Connection Matrix  2.Nearby Areas  3.Back\n");
        c = readInt("Choice: ");
        switch (c) {
            case 1: displayAreaMap(); break;
            case 2: checkNearbyAreas(); break;
            case 3: break;
            default: printf("Invalid choice!\n");
        }
    } while (c != 3);
}

int adminLogin(void) {
    char id[30], pass[30];
    for (int i = 1; i <= 3; i++) {
        printf("\n=== GUB Blood Bank Login (%d/3) ===\n", i);
        readText("Admin ID: ", id, sizeof(id));
        readText("Password: ", pass, sizeof(pass));
        if (strcmp(id, "gubbds") == 0 && strcmp(pass, "2208") == 0) {
            printf("Login successful!\n");
            return 1;
        }
        printf("Wrong credentials!\n");
    }
    printf("Access denied!\n");
    return 0;
}

int main(void) {
    if (!adminLogin()) return 0;

    int choice;
    do {
        printf("\n=== GUB Blood Donation Management System ===\n");
        printf("1.Register Donor  2.Update Donor  3.All Donors  4.Search Donor  5.Requests  6.Areas  7.Exit\n");
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: registerDonor(); break;
            case 2: updateDonor(); break;
            case 3: displayDonors(); break;
            case 4: searchDonor(); break;
            case 5: requestDesk(); break;
            case 6: areaDesk(); break;
            case 7: printf("Closing system...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 7);

    cleanupDonors();
    return 0;
}
