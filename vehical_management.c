/* main.c
   Vehicle Service Management System
   - Structure + Singly Linked List
   - File handling (save/load)
   - Free-text booking status
   - Search by Owner / Vehicle / Status
   - Update / Delete / Sort / Count
   - Safe input with fgets()
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32) || defined(_WIN64)
  #include <ctype.h>
  #define STRICMP _stricmp
#else
  #include <strings.h>
  #define STRICMP strcasecmp
#endif

/* ===== constants for buffer sizes ===== */
#define OWNER_SZ  50
#define VEH_SZ    50
#define MODEL_SZ  30
#define STATUS_SZ 30
#define LINE_SZ   256

/* ===== structure ===== */
struct Vehicle {
    char owner[OWNER_SZ];
    char vehicleName[VEH_SZ];
    char model[MODEL_SZ];
    float cost;
    char status[STATUS_SZ];   // free-text booking status
    struct Vehicle* next;
};

/* ===== utility functions ===== */

/* Clear input buffer after scanf */
void clearBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

/* Remove newline inserted by fgets */
void removeNewline(char *s) {
    s[strcspn(s, "\n")] = '\0';
}

/* Portable case-insensitive compare wrapper */
int ci_compare(const char *a, const char *b) {
#if defined(_WIN32) || defined(_WIN64)
    return STRICMP(a, b);
#else
    return STRICMP(a, b);
#endif
}

/* ===== linked-list helpers ===== */

/* Create node */
struct Vehicle* createRecord(const char owner[], const char vehicle[],
                             const char model[], float cost, const char status[]) {
    struct Vehicle *node = (struct Vehicle*) malloc(sizeof(struct Vehicle));
    if (!node) {
        printf("Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    strncpy(node->owner, owner, OWNER_SZ-1); node->owner[OWNER_SZ-1] = '\0';
    strncpy(node->vehicleName, vehicle, VEH_SZ-1); node->vehicleName[VEH_SZ-1] = '\0';
    strncpy(node->model, model, MODEL_SZ-1); node->model[MODEL_SZ-1] = '\0';
    node->cost = cost;
    strncpy(node->status, status, STATUS_SZ-1); node->status[STATUS_SZ-1] = '\0';
    node->next = NULL;
    return node;
}

/* Add record to end */
void addRecord(struct Vehicle **head, const char owner[], const char vehicle[],
               const char model[], float cost, const char status[]) {
    struct Vehicle *newNode = createRecord(owner, vehicle, model, cost, status);
    if (*head == NULL) {
        *head = newNode;
    } else {
        struct Vehicle *t = *head;
        while (t->next) t = t->next;
        t->next = newNode;
    }
    printf("Record added successfully.\n");
}

/* Display all records */
void displayRecords(const struct Vehicle *head) {
    if (!head) {
        printf("No records found.\n");
        return;
    }
    printf("\n--- VEHICLE SERVICE RECORDS ---\n");
    const struct Vehicle *t = head;
    int idx = 1;
    while (t) {
        printf("\nRecord #%d\n", idx++);
        printf("Owner       : %s\n", t->owner);
        printf("Vehicle Name: %s\n", t->vehicleName);
        printf("Model       : %s\n", t->model);
        printf("Cost        : %.2f\n", t->cost);
        printf("Status      : %s\n", t->status);
        t = t->next;
    }
}

/* Count records */
int countRecords(const struct Vehicle *head) {
    int c = 0;
    while (head) { c++; head = head->next; }
    return c;
}

/* Search by owner (case-insensitive exact match) */
void searchByOwner(const struct Vehicle *head, const char owner[]) {
    int found = 0;
    while (head) {
        if (ci_compare(head->owner, owner) == 0) {
            if (!found) { printf("\nSearch results:\n"); }
            found = 1;
            printf("\nOwner: %s\nVehicle: %s\nModel: %s\nCost: %.2f\nStatus: %s\n",
                   head->owner, head->vehicleName, head->model, head->cost, head->status);
        }
        head = head->next;
    }
    if (!found) printf("No record found for owner: %s\n", owner);
}

/* Search by vehicle name (case-insensitive exact match) */
void searchByVehicle(const struct Vehicle *head, const char vehicle[]) {
    int found = 0;
    while (head) {
        if (ci_compare(head->vehicleName, vehicle) == 0) {
            if (!found) { printf("\nSearch results:\n"); }
            found = 1;
            printf("\nOwner: %s\nVehicle: %s\nModel: %s\nCost: %.2f\nStatus: %s\n",
                   head->owner, head->vehicleName, head->model, head->cost, head->status);
        }
        head = head->next;
    }
    if (!found) printf("No record found for vehicle: %s\n", vehicle);
}

/* Search by status (case-insensitive, shows all matching) */
void searchByStatus(const struct Vehicle *head, const char status[]) {
    int found = 0;
    while (head) {
        if (ci_compare(head->status, status) == 0) {
            if (!found) { printf("\nSearch results:\n"); }
            found = 1;
            printf("\nOwner: %s\nVehicle: %s\nModel: %s\nCost: %.2f\nStatus: %s\n",
                   head->owner, head->vehicleName, head->model, head->cost, head->status);
        }
        head = head->next;
    }
    if (!found) printf("No record found with status: %s\n", status);
}

/* Find node pointer by vehicle name (case-insensitive) - returns first match */
struct Vehicle* findByVehicle(struct Vehicle *head, const char vehicle[]) {
    while (head) {
        if (ci_compare(head->vehicleName, vehicle) == 0) return head;
        head = head->next;
    }
    return NULL;
}

/* Update record (found by vehicle name) */
void updateRecord(struct Vehicle *head, const char vehicle[]) {
    struct Vehicle *node = findByVehicle(head, vehicle);
    if (!node) {
        printf("Record not found for vehicle: %s\n", vehicle);
        return;
    }
    printf("Record found. Enter new values (press enter to keep existing):\n");

    char buf[LINE_SZ];

    printf("Current Model: %s\nNew Model: ", node->model);
    if (fgets(buf, sizeof(buf), stdin)) {
        removeNewline(buf);
        if (strlen(buf) > 0) {
            strncpy(node->model, buf, MODEL_SZ-1);
            node->model[MODEL_SZ-1] = '\0';
        }
    }

    printf("Current Cost: %.2f\nNew Cost (enter number or blank to keep): ", node->cost);
    if (fgets(buf, sizeof(buf), stdin)) {
        removeNewline(buf);
        if (strlen(buf) > 0) {
            float newCost = atof(buf);
            node->cost = newCost;
        }
    }

    printf("Current Status: %s\nNew Status: ", node->status);
    if (fgets(buf, sizeof(buf), stdin)) {
        removeNewline(buf);
        if (strlen(buf) > 0) {
            strncpy(node->status, buf, STATUS_SZ-1);
            node->status[STATUS_SZ-1] = '\0';
        }
    }

    printf("Record updated successfully.\n");
}

/* Delete record by vehicle name */
void deleteRecord(struct Vehicle **headRef, const char vehicle[]) {
    struct Vehicle *head = *headRef;
    if (!head) { printf("No records to delete.\n"); return; }

    /* if head matches */
    if (ci_compare(head->vehicleName, vehicle) == 0) {
        struct Vehicle *tmp = head;
        *headRef = head->next;
        free(tmp);
        printf("Record deleted successfully.\n");
        return;
    }

    struct Vehicle *prev = head;
    struct Vehicle *cur = head->next;
    while (cur) {
        if (ci_compare(cur->vehicleName, vehicle) == 0) {
            prev->next = cur->next;
            free(cur);
            printf("Record deleted successfully.\n");
            return;
        }
        prev = cur;
        cur = cur->next;
    }
    printf("Record not found for vehicle: %s\n", vehicle);
}

/* Swap helper for sort (swap all fields of nodes a and b) */
void swapNodesData(struct Vehicle *a, struct Vehicle *b) {
    char tmpOwner[OWNER_SZ], tmpVeh[VEH_SZ], tmpModel[MODEL_SZ], tmpStatus[STATUS_SZ];
    float tmpCost;

    strncpy(tmpOwner, a->owner, OWNER_SZ);
    strncpy(a->owner, b->owner, OWNER_SZ);
    strncpy(b->owner, tmpOwner, OWNER_SZ);

    strncpy(tmpVeh, a->vehicleName, VEH_SZ);
    strncpy(a->vehicleName, b->vehicleName, VEH_SZ);
    strncpy(b->vehicleName, tmpVeh, VEH_SZ);

    strncpy(tmpModel, a->model, MODEL_SZ);
    strncpy(a->model, b->model, MODEL_SZ);
    strncpy(b->model, tmpModel, MODEL_SZ);

    tmpCost = a->cost;
    a->cost = b->cost;
    b->cost = tmpCost;

    strncpy(tmpStatus, a->status, STATUS_SZ);
    strncpy(a->status, b->status, STATUS_SZ);
    strncpy(b->status, tmpStatus, STATUS_SZ);
}

/* Sort by owner name (ascending, case-insensitive) */
void sortByOwner(struct Vehicle **headRef) {
    if (!*headRef || !(*headRef)->next) { printf("Not enough records to sort.\n"); return; }
    struct Vehicle *i, *j;
    for (i = *headRef; i != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (ci_compare(i->owner, j->owner) > 0) {
                swapNodesData(i, j);
            }
        }
    }
    printf("Sorted by owner name.\n");
}

/* Sort by cost (ascending) */
void sortByCost(struct Vehicle **headRef) {
    if (!*headRef || !(*headRef)->next) { printf("Not enough records to sort.\n"); return; }
    struct Vehicle *i, *j;
    for (i = *headRef; i != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (i->cost > j->cost) {
                swapNodesData(i, j);
            }
        }
    }
    printf("Sorted by cost.\n");
}

/* Free whole list */
void freeList(struct Vehicle **headRef) {
    struct Vehicle *cur = *headRef;
    while (cur) {
        struct Vehicle *tmp = cur;
        cur = cur->next;
        free(tmp);
    }
    *headRef = NULL;
}

/* ===== file handling =====
   File format (one line per record):
   owner|vehicleName|model|cost|status\n
   Field widths in fscanf must match buffer sizes to prevent overflow
*/
void saveToFile(const struct Vehicle *head, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) { perror("Failed to open file for writing"); return; }
    while (head) {
        /* Use '|' as delimiter; preserve spaces */
        fprintf(fp, "%s|%s|%s|%.2f|%s\n",
                head->owner, head->vehicleName, head->model, head->cost, head->status);
        head = head->next;
    }
    fclose(fp);
    printf("Data saved to '%s'.\n", filename);
}

/* Load file and append records to list (does not clear existing list) */
void loadFromFile(struct Vehicle **headRef, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) { printf("No saved data file '%s' found.\n", filename); return; }

    char owner[OWNER_SZ], vehicle[VEH_SZ], model[MODEL_SZ], status[STATUS_SZ];
    float cost;
    /* Use fscanf with field-width specifiers to avoid overflow */
    /* returns number of items assigned; expect 5 */
    while (fscanf(fp, "%49[^|]|%49[^|]|%29[^|]|%f|%29[^\n]\n",
                  owner, vehicle, model, &cost, status) == 5) {
        addRecord(headRef, owner, vehicle, model, cost, status);
    }
    fclose(fp);
    printf("Data loaded from '%s'.\n", filename);
}

/* ===== main menu ===== */
int main(void) {
    struct Vehicle *head = NULL;
    const char *filename = "records.txt";
    int choice;

    while (1) {
        printf("\n---- VEHICLE SERVICE SYSTEM ----\n");
        printf("1. Add Record\n");
        printf("2. Display Records\n");
        printf("3. Search\n");
        printf("4. Update Record (by Vehicle Name)\n");
        printf("5. Delete Record (by Vehicle Name)\n");
        printf("6. Count Records\n");
        printf("7. Sort Records\n");
        printf("8. Save to File\n");
        printf("9. Load from File (append)\n");
        printf("10. Clear All Records (in memory)\n");
        printf("11. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Try again.\n");
            clearBuffer();
            continue;
        }
        clearBuffer();

        if (choice == 1) {
            char owner[OWNER_SZ], vehicle[VEH_SZ], model[MODEL_SZ], status[STATUS_SZ];
            float cost;

            printf("Owner Name: ");
            fgets(owner, sizeof(owner), stdin); removeNewline(owner);

            printf("Vehicle Name: ");
            fgets(vehicle, sizeof(vehicle), stdin); removeNewline(vehicle);

            printf("Model: ");
            fgets(model, sizeof(model), stdin); removeNewline(model);

            printf("Cost: ");
            if (fgets(status, sizeof(status), stdin)) { /* reuse status buffer for temporary input */
                removeNewline(status);
                if (strlen(status) == 0) { cost = 0.0f; }
                else cost = (float) atof(status);
            } else cost = 0.0f;

            printf("Status (e.g. Booked / Not Booked / Pending): ");
            fgets(status, sizeof(status), stdin); removeNewline(status);

            addRecord(&head, owner, vehicle, model, cost, status);

        } else if (choice == 2) {
            displayRecords(head);

        } else if (choice == 3) {
            int s;
            printf("Search by:\n 1. Owner Name\n 2. Vehicle Name\n 3. Booking Status\nChoice: ");
            if (scanf("%d", &s) != 1) { clearBuffer(); printf("Invalid input.\n"); continue; }
            clearBuffer();

            if (s == 1) {
                char owner[OWNER_SZ];
                printf("Enter Owner Name: ");
                fgets(owner, sizeof(owner), stdin); removeNewline(owner);
                searchByOwner(head, owner);
            } else if (s == 2) {
                char vehicle[VEH_SZ];
                printf("Enter Vehicle Name: ");
                fgets(vehicle, sizeof(vehicle), stdin); removeNewline(vehicle);
                searchByVehicle(head, vehicle);
            } else if (s == 3) {
                char status[STATUS_SZ];
                printf("Enter Booking Status to search (exact text, case-insensitive): ");
                fgets(status, sizeof(status), stdin); removeNewline(status);
                searchByStatus(head, status);
            } else {
                printf("Invalid search option.\n");
            }

        } else if (choice == 4) {
            char vehicle[VEH_SZ];
            printf("Enter Vehicle Name to update: ");
            fgets(vehicle, sizeof(vehicle), stdin); removeNewline(vehicle);
            updateRecord(head, vehicle);

        } else if (choice == 5) {
            char vehicle[VEH_SZ];
            printf("Enter Vehicle Name to delete: ");
            fgets(vehicle, sizeof(vehicle), stdin); removeNewline(vehicle);
            deleteRecord(&head, vehicle);

        } else if (choice == 6) {
            printf("Total records: %d\n", countRecords(head));

        } else if (choice == 7) {
            int s;
            printf("Sort by:\n 1. Owner Name\n 2. Cost\nChoice: ");
            if (scanf("%d", &s) != 1) { clearBuffer(); printf("Invalid input.\n"); continue; }
            clearBuffer();
            if (s == 1) sortByOwner(&head);
            else if (s == 2) sortByCost(&head);
            else printf("Invalid sort option.\n");

        } else if (choice == 8) {
            saveToFile(head, filename);

        } else if (choice == 9) {
            loadFromFile(&head, filename);

        } else if (choice == 10) {
            freeList(&head);
            printf("All in-memory records cleared.\n");

        } else if (choice == 11) {
            freeList(&head);
            printf("Exiting. Goodbye!\n");
            break;

        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}
