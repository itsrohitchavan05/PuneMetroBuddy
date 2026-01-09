#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define M 28   // total number of stations
#define INF 1e9

float dist[M];
int visited[M];
int parent[M];

// -------- Station Structure --------
typedef struct station {
    short int id;
    char name[40];

    short int line;
    // 1 = Aqua
    // 2 = Purple
    // 3 = Interchange

    short int connections[4];
    float distance[4];
    short int connection_count;
} station;


// -------- Create Station --------
station createStation(short int id, char name[], short int line) {
    station s;
    s.id = id;
    strcpy(s.name, name);
    s.line = line;
    s.connection_count = 0;
    return s;
}


// -------- Add Connection --------
void addConnection(station *s, short int neighbor_id, float distance) {
    s->connections[s->connection_count] = neighbor_id;
    s->distance[s->connection_count] = distance;
    s->connection_count++;
    return;
}


// -------- Initialize Stations --------
void initStations(station stations[]) {

    // ---------- PURPLE LINE ----------
    stations[0]  = createStation(0,  "PCMC", 2);
    stations[1]  = createStation(1,  "Sant Tukaram Nagar", 2);
    stations[2]  = createStation(2,  "Bhosari (Nashik Phata)", 2);
    stations[3]  = createStation(3,  "Kasarwadi", 2);
    stations[4]  = createStation(4,  "Phugewadi", 2);
    stations[5]  = createStation(5,  "Dapodi", 2);
    stations[6]  = createStation(6,  "Bapodi", 2);
    stations[7]  = createStation(7,  "Khadki", 2);
    stations[8]  = createStation(8,  "Shivajinagar", 2);
    stations[9]  = createStation(9,  "District Court", 3); // Interchange
    stations[10] = createStation(10, "Kasba Peth", 2);
    stations[11] = createStation(11, "Mandai", 2);
    stations[12] = createStation(12, "Swargate", 2);

    // ---------- AQUA LINE ----------
    stations[13] = createStation(13, "Vanaz", 1);
    stations[14] = createStation(14, "Anand Nagar", 1);
    stations[15] = createStation(15, "Ideal Colony", 1);
    stations[16] = createStation(16, "Nal Stop", 1);
    stations[17] = createStation(17, "Garware College", 1);
    stations[18] = createStation(18, "Deccan Gymkhana", 1);
    stations[19] = createStation(19, "Chhatrapati Sambhaji Udyan", 1);
    stations[20] = createStation(20, "PMC", 1);
    stations[21] = createStation(21, "Mangalwar Peth", 1);
    stations[22] = createStation(22, "Pune Railway Station", 1);
    stations[23] = createStation(23, "Ruby Hall Clinic", 1);
    stations[24] = createStation(24, "Bund Garden", 1);
    stations[25] = createStation(25, "Yerawada", 1);
    stations[26] = createStation(26, "Kalyani Nagar", 1);
    stations[27] = createStation(27, "Ramwadi", 1);

    // Purple Line distances
    addConnection(&stations[0], 1, 1.1f);
    addConnection(&stations[1], 0, 1.1f);

    addConnection(&stations[1], 2, 1.4f);
    addConnection(&stations[2], 1, 1.4f);

    addConnection(&stations[2], 3, 1.0f);
    addConnection(&stations[3], 2, 1.0f);

    addConnection(&stations[3], 4, 0.9f);
    addConnection(&stations[4], 3, 0.9f);

    addConnection(&stations[4], 5, 1.3f);
    addConnection(&stations[5], 4, 1.3f);

    addConnection(&stations[5], 6, 1.2f);
    addConnection(&stations[6], 5, 1.2f);

    addConnection(&stations[6], 7, 1.1f);
    addConnection(&stations[7], 6, 1.1f);

    addConnection(&stations[7], 8, 1.8f);
    addConnection(&stations[8], 7, 1.8f);

    addConnection(&stations[8], 9, 1.0f);
    addConnection(&stations[9], 8, 1.0f);

    addConnection(&stations[9], 10, 0.8f);
    addConnection(&stations[10], 9, 0.8f);

    addConnection(&stations[10], 11, 0.9f);
    addConnection(&stations[11], 10, 0.9f);

    addConnection(&stations[11], 12, 1.2f);
    addConnection(&stations[12], 11, 1.2f);

    // Aqua Line distances
    addConnection(&stations[13], 14, 1.0f);
    addConnection(&stations[14], 13, 1.0f);

    addConnection(&stations[14], 15, 0.8f);
    addConnection(&stations[15], 14, 0.8f);

    addConnection(&stations[15], 16, 0.9f);
    addConnection(&stations[16], 15, 0.9f);

    addConnection(&stations[16], 17, 0.7f);
    addConnection(&stations[17], 16, 0.7f);

    addConnection(&stations[17], 18, 1.0f);
    addConnection(&stations[18], 17, 1.0f);

    addConnection(&stations[18], 19, 0.6f);
    addConnection(&stations[19], 18, 0.6f);

    addConnection(&stations[19], 20, 0.8f);
    addConnection(&stations[20], 19, 0.8f);

    // PMC -> District Court
    addConnection(&stations[20], 9, 1.2f);
    addConnection(&stations[9], 20, 1.2f);

    // District Court -> Mangalwar Peth
    addConnection(&stations[9], 21, 0.7f);
    addConnection(&stations[21], 9, 0.7f);

    addConnection(&stations[21], 22, 1.1f);
    addConnection(&stations[22], 21, 1.1f);

    addConnection(&stations[22], 23, 1.0f);
    addConnection(&stations[23], 22, 1.0f);

    addConnection(&stations[23], 24, 1.3f);
    addConnection(&stations[24], 23, 1.3f);

    addConnection(&stations[24], 25, 1.2f);
    addConnection(&stations[25], 24, 1.2f);

    addConnection(&stations[25], 26, 1.5f);
    addConnection(&stations[26], 25, 1.5f);

    addConnection(&stations[26], 27, 1.4f);
    addConnection(&stations[27], 26, 1.4f);

    return;
}

// -------- Print Stations (Testing) --------
void printStations(station stations[], int n) {
    for (int i = 0; i < n; i++) {
        printf("Station %d (%s):\n", stations[i].id, stations[i].name);

        for (int j = 0; j < stations[i].connection_count; j++) {
            int neighbor = stations[i].connections[j];
            float dist = stations[i].distance[j];

            printf("  -> %d (%s) : %.2f km\n",
                   neighbor,
                   stations[neighbor].name,
                   dist);
        }
        printf("\n");
    }
}

void findNearestStation(station stations[], int stationId, int totalStations) {
    if (stationId < 0 || stationId >= totalStations) {
        printf("Invalid station ID\n");
        return;
    }

    station s = stations[stationId];

    if (s.connection_count == 0) {
        printf("No connected stations.\n");
        return;
    }

    int nearestId = s.connections[0];
    float minDist = s.distance[0];

    for (int i = 1; i < s.connection_count; i++) {
        if (s.distance[i] < minDist) {
            minDist = s.distance[i];
            nearestId = s.connections[i];
        }
    }

    printf("Nearest station to %s is %s (%.2f km)\n", s.name, stations[nearestId].name, minDist);
    return;
}

int getMinDistance(float dist[], int visited[], int n) {
    float min = INF;
    int index = -1;

    for (int i = 0; i < n; i++) {
        if (!visited[i] && dist[i] < min) {
            min = dist[i];
            index = i;
        }
    }
    return index;
}

void printPath(int parent[], int v, station stations[]) {
    if (parent[v] == -1) {
        printf("%s", stations[v].name);
        return;
    }

    printPath(parent, parent[v], stations);
    printf(" -> %s", stations[v].name);
}

void findShortestRoute(station stations[], int src, int dest, int n) {

    float dist[M];
    int visited[M];
    int parent[M];

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visited[i] = 0;
        parent[i] = -1;
    }

    dist[src] = 0;

    for (int count = 0; count < n - 1; count++) {

        int u = getMinDistance(dist, visited, n);
        if (u == -1) break;

        visited[u] = 1;

        for (int i = 0; i < stations[u].connection_count; i++) {
            int v = stations[u].connections[i];
            float w = stations[u].distance[i];

            if (!visited[v] && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
            }
        }
    }

    // ---- PRINT RESULT ----
    if (dist[dest] == INF) {
        printf("No route found.\n");
        return;
    }

    printf("Shortest distance: %.2f km\n", dist[dest]);
    printf("Route: ");
    printPath(parent, dest, stations);
    printf("\n");
}

void displayAllStations(station stations[], int n) {
    printf("\nList of Metro Stations:\n");
    for (int i = 0; i < n; i++) {
        printf("%2d : %s\n", stations[i].id, stations[i].name);
    }
}

void showConnectedStations(station stations[], int id) {
    if (id < 0 || id >= 28) {
        printf("Invalid station ID\n");
        return;
    }

    printf("\nStations directly connected to %s:\n", stations[id].name);

    for (int i = 0; i < stations[id].connection_count; i++) {
        int v = stations[id].connections[i];
        printf("-> %s (%.2f km)\n",
               stations[v].name,
               stations[id].distance[i]);
    }
}

int getStationIdByName(station stations[], int n, char name[]) {
    for (int i = 0; i < n; i++) {
        if (strcasecmp(stations[i].name, name) == 0) {
            return stations[i].id;
        }
    }
    return -1;  // not found
}

// -------- Main Function --------
int main() {
    station stations[28];
    int choice;

    initStations(stations);

    while (1) {
        char input[20];
        int choice;

        printf("\n====== PUNE METRO BUDDY ======\n");
        printf("1. Display all stations\n");
        printf("2. Show directly connected stations\n");
        printf("3. Find nearest station\n");
        printf("4. Find shortest route\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        // Read menu choice safely
        if (!fgets(input, sizeof(input), stdin)) {
            printf("Input error.\n");
            continue;
        }

        if (sscanf(input, "%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            continue;
        }

        // ---------- OPTION 1 ----------
        if (choice == 1) {
            displayAllStations(stations, 28);
        }

        // ---------- OPTION 2 ----------
        else if (choice == 2) {
            char name[50];
            int id;

            printf("Enter station name: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = '\0';

            id = getStationIdByName(stations, 28, name);

            if (id == -1) {
                printf("Station not found.\n");
            } else {
                showConnectedStations(stations, id);
            }
        }

        // ---------- OPTION 3 ----------
        else if (choice == 3) {
            char name[50];
            int id;

            printf("Enter station name: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = '\0';

            id = getStationIdByName(stations, 28, name);

            if (id == -1) {
                printf("Invalid station name.\n");
            } else {
                findNearestStation(stations, id, 28);
            }
        }

        // ---------- OPTION 4 ----------
        else if (choice == 4) {
            char srcName[50], destName[50];
            int src, dest;

            printf("Enter source station name: ");
            fgets(srcName, sizeof(srcName), stdin);
            srcName[strcspn(srcName, "\n")] = '\0';

            printf("Enter destination station name: ");
            fgets(destName, sizeof(destName), stdin);
            destName[strcspn(destName, "\n")] = '\0';

            src = getStationIdByName(stations, 28, srcName);
            dest = getStationIdByName(stations, 28, destName);

            if (src == -1) {
                printf("Source station not found.\n");
                continue;
            }
            if (dest == -1) {
                printf("Destination station not found.\n");
                continue;
            }
            if (src == dest) {
                printf("Source and destination are the same.\n");
                printf("Distance: 0.00 km\n");
                printf("Route: %s\n", stations[src].name);
                continue;
            }

            findShortestRoute(stations, src, dest, 28);
        }

        // ---------- OPTION 5 ----------
        else if (choice == 5) {
            printf("Exiting Pune Metro Buddy. Thank you!\n");
            break;
        }

        // ---------- INVALID CHOICE ----------
        else {
            printf("Invalid choice. Please enter a number between 1 and 5.\n");
        }
        
    }
    return 0;
}

