#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAX_CITIZENS = 1000;
const int MAX_CLAIMS = 100;
const int MAX_CONFLICTS = 1000;

struct Citizen {
    string id, name, gender, dob, city;
    string father, mother, spouse, family;
};

struct Claim {
    string claimID, citizenID, type;
    string father, mother, spouse, name, dob, source;
};

struct Conflict {
    string type, citizenID, details;
    string originalValue, claimedValue, status;
};

struct EdgeNode {
    int to;
    EdgeNode *next;
};

Citizen citizens[MAX_CITIZENS];
Claim claims[MAX_CLAIMS];
Conflict conflicts[MAX_CONFLICTS];
EdgeNode *graph[MAX_CITIZENS] = {NULL};

int citizenCount = 0;
int claimCount = 0;
int conflictCount = 0;

bool isNull(string value) {
    return value == "" || value == "NULL" || value == "null";
}

int searchCitizen(string id) {
    for (int i = 0; i < citizenCount; i++) {
        if (citizens[i].id == id)
            return i;
    }
    return -1;
}

// Reads exactly nine comma-separated fields from one CSV line.
bool splitLine(string line, string fields[], int fieldCount) {
    int field = 0;
    int start = 0;

    for (int i = 0; i <= (int)line.length(); i++) {
        if (line[i] == ',' || line[i] == '\0') {
            if (field >= fieldCount)
                return false;

            fields[field] = line.substr(start, i - start);
            field++;
            start = i + 1;
        }
    }

    return field == fieldCount;
}

bool loadCitizens() {
    ifstream file("citizen_records_1000.csv");

    if (!file.is_open()) {
        cout << "Cannot open citizen_records_1000.csv\n";
        return false;
    }

    string line, fields[9];
    getline(file, line); // Skip heading
    citizenCount = 0;

    while (getline(file, line) && citizenCount < MAX_CITIZENS) {
        if (!splitLine(line, fields, 9)) {
            cout << "Skipped an invalid citizen row.\n";
            continue;
        }

        citizens[citizenCount].id = fields[0];
        citizens[citizenCount].name = fields[1];
        citizens[citizenCount].gender = fields[2];
        citizens[citizenCount].dob = fields[3];
        citizens[citizenCount].city = fields[4];
        citizens[citizenCount].father = fields[5];
        citizens[citizenCount].mother = fields[6];
        citizens[citizenCount].spouse = fields[7];
        citizens[citizenCount].family = fields[8];
        citizenCount++;
    }

    file.close();
    cout << "Loaded " << citizenCount << " citizen records.\n";
    return true;
}

bool loadClaims() {
    ifstream file("incoming_relationship_claims.csv");

    if (!file.is_open()) {
        cout << "Cannot open incoming_relationship_claims.csv\n";
        return false;
    }

    string line, fields[9];
    getline(file, line); // Skip heading
    claimCount = 0;

    while (getline(file, line) && claimCount < MAX_CLAIMS) {
        if (!splitLine(line, fields, 9)) {
            cout << "Skipped an invalid claim row.\n";
            continue;
        }

        claims[claimCount].claimID = fields[0];
        claims[claimCount].citizenID = fields[1];
        claims[claimCount].type = fields[2];
        claims[claimCount].father = fields[3];
        claims[claimCount].mother = fields[4];
        claims[claimCount].spouse = fields[5];
        claims[claimCount].name = fields[6];
        claims[claimCount].dob = fields[7];
        claims[claimCount].source = fields[8];
        claimCount++;
    }

    file.close();
    cout << "Loaded " << claimCount << " incoming claims.\n";
    return true;
}

void displayCitizen(int index) {
    if (index < 0 || index >= citizenCount)
        return;

    Citizen c = citizens[index];

    cout << "\nID: " << c.id
         << "\nName: " << c.name
         << "\nGender: " << c.gender
         << "\nDOB: " << c.dob
         << "\nCity: " << c.city
         << "\nFather: " << c.father
         << "\nMother: " << c.mother
         << "\nSpouse: " << c.spouse
         << "\nFamily: " << c.family << "\n";
}

void addConflict(string type, string id, string details,
                 string original = "-", string claimed = "-",
                 string status = "UNRESOLVED") {
    if (conflictCount >= MAX_CONFLICTS)
        return;

    conflicts[conflictCount].type = type;
    conflicts[conflictCount].citizenID = id;
    conflicts[conflictCount].details = details;
    conflicts[conflictCount].originalValue = original;
    conflicts[conflictCount].claimedValue = claimed;
    conflicts[conflictCount].status = status;
    conflictCount++;
}

void addEdge(int from, int to) {
    EdgeNode *node = new EdgeNode;
    node->to = to;
    node->next = graph[from];
    graph[from] = node;
}

void clearGraph() {
    for (int i = 0; i < MAX_CITIZENS; i++) {
        EdgeNode *current = graph[i];

        while (current != NULL) {
            EdgeNode *nextNode = current->next;
            delete current;
            current = nextNode;
        }

        graph[i] = NULL;
    }
}

void buildGraph() {
    clearGraph();

    for (int i = 0; i < citizenCount; i++) {
        int fatherIndex = -1;
        int motherIndex = -1;

        if (!isNull(citizens[i].father))
            fatherIndex = searchCitizen(citizens[i].father);

        if (!isNull(citizens[i].mother))
            motherIndex = searchCitizen(citizens[i].mother);

        if (fatherIndex != -1 && fatherIndex != i)
            addEdge(fatherIndex, i);

        if (motherIndex != -1 && motherIndex != i)
            addEdge(motherIndex, i);
    }

    cout << "Parent-child graph constructed.\n";
}

void showParentsChildrenSiblingsSpouse(int index) {
    Citizen c = citizens[index];

    cout << "\n--- FAMILY CONNECTIONS ---\n";

    int fatherIndex = isNull(c.father) ? -1 : searchCitizen(c.father);
    int motherIndex = isNull(c.mother) ? -1 : searchCitizen(c.mother);
    int spouseIndex = isNull(c.spouse) ? -1 : searchCitizen(c.spouse);

    cout << "Father: ";
    if (fatherIndex == -1)
        cout << (isNull(c.father) ? "Not provided" : "ID not found") << "\n";
    else
        cout << citizens[fatherIndex].name << " (" << citizens[fatherIndex].id << ")\n";

    cout << "Mother: ";
    if (motherIndex == -1)
        cout << (isNull(c.mother) ? "Not provided" : "ID not found") << "\n";
    else
        cout << citizens[motherIndex].name << " (" << citizens[motherIndex].id << ")\n";

    cout << "Spouse: ";
    if (spouseIndex == -1)
        cout << (isNull(c.spouse) ? "Not provided" : "ID not found") << "\n";
    else
        cout << citizens[spouseIndex].name << " (" << citizens[spouseIndex].id << ")\n";

    bool found = false;
    cout << "Children:\n";

    for (int i = 0; i < citizenCount; i++) {
        if (citizens[i].father == c.id || citizens[i].mother == c.id) {
            cout << "  " << citizens[i].name << " (" << citizens[i].id << ")\n";
            found = true;
        }
    }

    if (!found)
        cout << "  None found\n";

    found = false;
    cout << "Siblings:\n";

    for (int i = 0; i < citizenCount; i++) {
        if (i != index && !isNull(c.father) && !isNull(c.mother) &&
            citizens[i].father == c.father &&
            citizens[i].mother == c.mother) {
            cout << "  " << citizens[i].name << " (" << citizens[i].id << ")\n";
            found = true;
        }
    }

    if (!found)
        cout << "  None found\n";
}

void showAncestors(int index, int depth, bool visited[]) {
    if (depth > 20 || visited[index])
        return;

    visited[index] = true;

    int parentIndex[2];
    parentIndex[0] = isNull(citizens[index].father) ? -1 : searchCitizen(citizens[index].father);
    parentIndex[1] = isNull(citizens[index].mother) ? -1 : searchCitizen(citizens[index].mother);

    for (int i = 0; i < 2; i++) {
        int parent = parentIndex[i];

        if (parent != -1 && !visited[parent]) {
            for (int j = 0; j < depth; j++)
                cout << "  ";

            cout << "-> " << citizens[parent].name
                 << " [" << citizens[parent].id << "]\n";

            showAncestors(parent, depth + 1, visited);
        }
    }
}

void showDescendants(int index, int depth, bool visited[]) {
    if (depth > 20 || visited[index])
        return;

    visited[index] = true;

    for (int i = 0; i < citizenCount; i++) {
        if (citizens[i].father == citizens[index].id ||
            citizens[i].mother == citizens[index].id) {
            if (!visited[i]) {
                for (int j = 0; j < depth; j++)
                    cout << "  ";

                cout << "-> " << citizens[i].name
                     << " [" << citizens[i].id << "]\n";

                showDescendants(i, depth + 1, visited);
            }
        }
    }
}

void breadthFirstDescendants(int start) {
    int queue[MAX_CITIZENS];
    int visited[MAX_CITIZENS] = {0};
    int front = 0, rear = 0;

    queue[rear++] = start;
    visited[start] = 1;

    cout << "\nBFS descendant traversal: ";

    while (front < rear) {
        int current = queue[front++];
        cout << citizens[current].id << " ";

        for (EdgeNode *p = graph[current]; p != NULL; p = p->next) {
            if (!visited[p->to]) {
                visited[p->to] = 1;
                queue[rear++] = p->to;
            }
        }
    }

    cout << "\n";
}

void detectCycleDFS(int current, int color[], bool &cycle) {
    color[current] = 1;

    for (EdgeNode *p = graph[current]; p != NULL; p = p->next) {
        int next = p->to;

        if (color[next] == 1)
            cycle = true;
        else if (color[next] == 0)
            detectCycleDFS(next, color, cycle);
    }

    color[current] = 2;
}

int yearOf(string date) {
    if (date.length() < 4)
        return 0;

    for (int i = 0; i < 4; i++) {
        if (date[i] < '0' || date[i] > '9')
            return 0;
    }

    return (date[0] - '0') * 1000 +
           (date[1] - '0') * 100 +
           (date[2] - '0') * 10 +
           (date[3] - '0');
}

void checkParent(int childIndex, string parentID, string role) {
    int parentIndex = searchCitizen(parentID);
    string childID = citizens[childIndex].id;

    if (parentIndex == -1) {
        addConflict("MISSING PARENT", childID,
                    role + " ID does not exist", parentID);
        return;
    }

    if (parentIndex == childIndex) {
        addConflict("SELF-PARENT", childID,
                    "Citizen is recorded as own " + role, parentID);
    }

    int parentYear = yearOf(citizens[parentIndex].dob);
    int childYear = yearOf(citizens[childIndex].dob);

    if (parentYear != 0 && childYear != 0 &&
        (parentYear > childYear || childYear - parentYear < 15)) {
        addConflict("CHRONOLOGICAL INCONSISTENCY", childID,
                    role + " age difference is impossible or implausible",
                    parentID, "Review required");
    }

    if (role == "Father" && citizens[parentIndex].gender != "M")
        addConflict("GENDER-ROLE INCONSISTENCY", childID,
                    "Father record does not have gender M",
                    parentID, "Review required");

    if (role == "Mother" && citizens[parentIndex].gender != "F")
        addConflict("GENDER-ROLE INCONSISTENCY", childID,
                    "Mother record does not have gender F",
                    parentID, "Review required");
}

void detectConflicts() {
    conflictCount = 0;

    // Check duplicate citizen IDs.
    for (int i = 0; i < citizenCount; i++) {
        for (int j = i + 1; j < citizenCount; j++) {
            if (citizens[i].id == citizens[j].id) {
                addConflict("DUPLICATE CITIZEN ID", citizens[i].id,
                            "ID occurs in more than one original record");
            }
        }
    }

    // Check original family relationships.
    for (int i = 0; i < citizenCount; i++) {
        Citizen c = citizens[i];

        if (isNull(c.father))
            addConflict("MISSING RELATIONSHIP", c.id,
                        "Father information not provided");
        else
            checkParent(i, c.father, "Father");

        if (isNull(c.mother))
            addConflict("MISSING RELATIONSHIP", c.id,
                        "Mother information not provided");
        else
            checkParent(i, c.mother, "Mother");

        if (!isNull(c.father) && c.father == c.mother) {
            addConflict("SAME PARENT ASSIGNED TWICE", c.id,
                        "Same ID appears as father and mother", c.father);
        }

        if (isNull(c.spouse)) {
            addConflict("MISSING RELATIONSHIP", c.id,
                        "Spouse information not provided");
        } else {
            int spouseIndex = searchCitizen(c.spouse);

            if (spouseIndex == -1) {
                addConflict("SPOUSE CONFLICT", c.id,
                            "Spouse ID does not exist", c.spouse);
            } else if (citizens[spouseIndex].spouse != c.id) {
                addConflict("SPOUSE CONFLICT", c.id,
                            "Spouse record does not point back to this citizen",
                            c.spouse, citizens[spouseIndex].spouse);
            }
        }
    }

    // Compare incoming claims without changing original records.
    for (int i = 0; i < claimCount; i++) {
        Claim cl = claims[i];
        int index = searchCitizen(cl.citizenID);

        if (cl.type == "DUPLICATE_IDENTITY") {
            string originalName = "not found";

            if (index != -1)
                originalName = citizens[index].name;

            addConflict("DUPLICATE IDENTITY CLAIM", cl.citizenID,
                        "Incoming claim supplies an alternative identity",
                        "Original: " + originalName,
                        "Claim: " + cl.name);
        } else if (index == -1) {
            addConflict("CLAIM FOR UNKNOWN CITIZEN", cl.citizenID,
                        "Incoming claim citizen ID not found");
        } else if (cl.type == "PARENT_UPDATE") {
            if (!isNull(cl.father) && cl.father != citizens[index].father) {
                addConflict("CONFLICTING PARENT INFORMATION", cl.citizenID,
                            "Incoming father claim differs from original",
                            citizens[index].father, cl.father);
            }

            if (!isNull(cl.mother) && cl.mother != citizens[index].mother) {
                addConflict("CONFLICTING PARENT INFORMATION", cl.citizenID,
                            "Incoming mother claim differs from original",
                            citizens[index].mother, cl.mother);
            }
        } else if (cl.type == "SPOUSE_UPDATE" &&
                   !isNull(cl.spouse) &&
                   cl.spouse != citizens[index].spouse) {
            addConflict("SPOUSE CONFLICT", cl.citizenID,
                        "Incoming spouse claim differs from original",
                        citizens[index].spouse, cl.spouse);
        }
    }

    buildGraph();

    int color[MAX_CITIZENS] = {0};
    bool cycle = false;

    for (int i = 0; i < citizenCount; i++) {
        if (color[i] == 0)
            detectCycleDFS(i, color, cycle);
    }

    if (cycle) {
        addConflict("CIRCULAR RELATIONSHIP", "MULTIPLE",
                    "A directed parent-child cycle was detected; affected edges require review");
    }

    cout << "Conflict scan complete. Findings: " << conflictCount << "\n";
}

void showConflicts() {
    if (conflictCount == 0) {
        cout << "No conflicts found, or conflict detection has not been run.\n";
        return;
    }

    cout << "\n========== CONFLICT REPORT ==========\n";

    for (int i = 0; i < conflictCount; i++) {
        cout << "\n" << i + 1 << ". [" << conflicts[i].type << "]"
             << " Citizen: " << conflicts[i].citizenID
             << "\n   " << conflicts[i].details
             << "\n   Original: " << conflicts[i].originalValue
             << " | Claim/Note: " << conflicts[i].claimedValue
             << "\n   Status: " << conflicts[i].status << "\n";
    }

    cout << "=====================================\n";
}

void updateConflictStatus() {
    if (conflictCount == 0) {
        cout << "Run conflict detection first.\n";
        return;
    }

    int number, status;

    cout << "Enter conflict number (1-" << conflictCount << "): ";
    cin >> number;

    if (number < 1 || number > conflictCount) {
        cout << "Invalid conflict number.\n";
        return;
    }

    cout << "1. Verified\n2. Rejected\n3. Unresolved\n";
    cout << "Choose validation outcome: ";
    cin >> status;

    if (status == 1)
        conflicts[number - 1].status = "VERIFIED";
    else if (status == 2)
        conflicts[number - 1].status = "REJECTED";
    else if (status == 3)
        conflicts[number - 1].status = "UNRESOLVED";
    else {
        cout << "Invalid status.\n";
        return;
    }

    cout << "Validation outcome saved. Original CSV record is unchanged.\n";
}

void conflictSummary() {
    int verified = 0, rejected = 0, unresolved = 0;

    for (int i = 0; i < conflictCount; i++) {
        if (conflicts[i].status == "VERIFIED")
            verified++;
        else if (conflicts[i].status == "REJECTED")
            rejected++;
        else
            unresolved++;
    }

    cout << "\nCONFLICT SUMMARY\n"
         << "Verified: " << verified
         << "\nRejected: " << rejected
         << "\nUnresolved: " << unresolved
         << "\nTotal: " << conflictCount << "\n";
}

void showFamilyGroup() {
    string group;

    cout << "Enter Family_Group (e.g. FAM001): ";
    cin >> group;

    cout << "\nFAMILY GROUP " << group << "\n";
    bool found = false;

    for (int i = 0; i < citizenCount; i++) {
        if (citizens[i].family == group) {
            cout << citizens[i].name << " [" << citizens[i].id << "]"
                 << " Father=" << citizens[i].father
                 << " Mother=" << citizens[i].mother
                 << " Spouse=" << citizens[i].spouse << "\n";
            found = true;
        }
    }

    if (!found)
        cout << "No citizens found in this family group.\n";
}

void menu() {
    cout << "\n======= FAMILY TREE & CONFLICT SYSTEM =======\n"
         << "1. Load citizen records and incoming claims\n"
         << "2. Search and display citizen\n"
         << "3. Explore family connections\n"
         << "4. Display ancestors and descendants\n"
         << "5. Display family group\n"
         << "6. Build graph and run BFS traversal\n"
         << "7. Detect relationship conflicts\n"
         << "8. Display conflict report\n"
         << "9. Conflict summary\n"
         << "10. Update conflict validation outcome\n"
         << "0. Exit\n"
         << "Choose: ";
}

int main() {
    int choice;
    bool loaded = false;

    do {
        menu();
        cin >> choice;

        if (choice == 1) {
            loaded = loadCitizens();

            if (loaded)
                loadClaims();
        } else if (choice >= 2 && choice <= 10 && !loaded) {
            cout << "Please load the dataset first (option 1).\n";
        } else if (choice == 2) {
            string id;
            cout << "Enter Citizen ID: ";
            cin >> id;

            int index = searchCitizen(id);

            if (index == -1)
                cout << "Citizen not found.\n";
            else
                displayCitizen(index);
        } else if (choice == 3) {
            string id;
            cout << "Enter Citizen ID: ";
            cin >> id;

            int index = searchCitizen(id);

            if (index == -1)
                cout << "Citizen not found.\n";
            else
                showParentsChildrenSiblingsSpouse(index);
        } else if (choice == 4) {
            string id;
            cout << "Enter Citizen ID: ";
            cin >> id;

            int index = searchCitizen(id);

            if (index == -1) {
                cout << "Citizen not found.\n";
            } else {
                bool ancestorVisited[MAX_CITIZENS] = {false};
                bool descendantVisited[MAX_CITIZENS] = {false};

                cout << "\nAncestors of " << citizens[index].name << ":\n";
                showAncestors(index, 0, ancestorVisited);

                cout << "\nDescendants:\n";
                showDescendants(index, 0, descendantVisited);
            }
        } else if (choice == 5) {
            showFamilyGroup();
        } else if (choice == 6) {
            buildGraph();

            string id;
            cout << "Enter starting Citizen ID for BFS: ";
            cin >> id;

            int index = searchCitizen(id);

            if (index == -1)
                cout << "Citizen not found.\n";
            else
                breadthFirstDescendants(index);
        } else if (choice == 7) {
            detectConflicts();
        } else if (choice == 8) {
            showConflicts();
        } else if (choice == 9) {
            conflictSummary();
        } else if (choice == 10) {
            updateConflictStatus();
        } else if (choice == 0) {
            cout << "Exiting system. Original CSV records were not modified.\n";
        } else {
            cout << "Invalid option. Try again.\n";
        }

    } while (choice != 0);

    clearGraph();
    return 0;
}
