#include <stdio.h>
#include <string.h>
#include <math.h>

#define MAX 20
#define INF 9999
#define M_PI 3.14159265358979323846

char cities[MAX][30];
double lat[MAX], lon[MAX];
int cityCount = 0;

/* ---------------- Haversine Function ---------------- */
double haversine(double lat1, double lon1, double lat2, double lon2) {
    double R = 6371; // Earth radius in km
    double dLat = (lat2 - lat1) * M_PI / 180;
    double dLon = (lon2 - lon1) * M_PI / 180;

    lat1 = lat1 * M_PI / 180;
    lat2 = lat2 * M_PI / 180;

    double a = sin(dLat/2)*sin(dLat/2) +
               cos(lat1)*cos(lat2) *
               sin(dLon/2)*sin(dLon/2);

    double c = 2 * atan2(sqrt(a), sqrt(1-a));

    return R * c;
}

/* ---------------- Find or Add City ---------------- */
int getCityIndex(char name[]) {
    for (int i = 0; i < cityCount; i++) {
        if (strcmp(cities[i], name) == 0)
            return i;
    }

    strcpy(cities[cityCount], name);
    cityCount++;
    return cityCount - 1;
}

/* ---------------- Find City ---------------- */
int findCityIndex(char name[]) {
    for (int i = 0; i < cityCount; i++) {
        if (strcmp(cities[i], name) == 0)
            return i;
    }
    return -1;
}

/* ---------------- Find Minimum Distance ---------------- */
int findMin(int distance[], int visited[], int n) {
    int min = INF, index = -1;

    for (int i = 0; i < n; i++) {
        if (!visited[i] && distance[i] < min) {
            min = distance[i];
            index = i;
        }
    }
    return index;
}

/* ---------------- Print Path ---------------- */
void printPath(int parent[], int j) {
    if (parent[j] == -1)
        return;

    printPath(parent, parent[j]);
    printf(" -> %s", cities[j]);
}

/* ---------------- Dijkstra Algorithm ---------------- */
void dijkstra(int graph[MAX][MAX], int n, int source, int destination) {
    int distance[MAX], visited[MAX], parent[MAX];

    for (int i = 0; i < n; i++) {
        distance[i] = INF;
        visited[i] = 0;
        parent[i] = -1;
    }

    distance[source] = 0;

    for (int count = 0; count < n - 1; count++) {
        int u = findMin(distance, visited, n);
        if (u == -1) break;

        visited[u] = 1;

        for (int v = 0; v < n; v++) {
            if (!visited[v] &&
                graph[u][v] != INF &&
                distance[u] + graph[u][v] < distance[v]) {

                distance[v] = distance[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    if (distance[destination] == INF) {
        printf("\nNo path exists between %s and %s\n",
               cities[source], cities[destination]);
    } else {
        printf("\nShortest distance from %s to %s = %.2f km\n",
               cities[source], cities[destination], (double)distance[destination]);

        printf("Path: %s", cities[source]);
        printPath(parent, destination);
        printf("\n");
    }
}

/* ---------------- MAIN FUNCTION ---------------- */
int main() {
    FILE *fp;
    char line[100];
    char name[30];
    double latitude, longitude;

    int graph[MAX][MAX];

    /* Initialize graph */
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            if (i == j)
                graph[i][j] = 0;
            else
                graph[i][j] = INF;
        }
    }

    /* Open dataset file */
    fp = fopen("cities.csv", "r");
    if (fp == NULL) {
        printf("Error: Cannot open file!\n");
        return 1;
    }

    /* Skip header */
    fgets(line, sizeof(line), fp);

    /* Read dataset: city,lat,lon */
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%29[^,],%lf,%lf", name, &latitude, &longitude) == 3) {
            int index = getCityIndex(name);
            lat[index] = latitude;
            lon[index] = longitude;
        }
    }

    fclose(fp);

    /* Build graph using Haversine */
    for (int i = 0; i < cityCount; i++) {
        for (int j = 0; j < cityCount; j++) {
            if (i != j) {
                double dist = haversine(lat[i], lon[i], lat[j], lon[j]);

                /* OPTIONAL: limit unrealistic long connections */
                if (dist <= 800)   // adjust threshold
                    graph[i][j] = (int)dist;
                else
                    graph[i][j] = INF;
            }
        }
    }

    /* Show cities */
    printf("Available Cities:\n");
    for (int i = 0; i < cityCount; i++) {
        printf("%s\n", cities[i]);
    }

    char src[30], dest[30];
    int source, destination;

    printf("\nEnter source city: ");
    scanf("%29s", src);

    printf("Enter destination city: ");
    scanf("%29s", dest);

    source = findCityIndex(src);
    destination = findCityIndex(dest);

    if (source == -1 || destination == -1) {
        printf("Invalid city name!\n");
        return 1;
    }

    dijkstra(graph, cityCount, source, destination);

    return 0;
}