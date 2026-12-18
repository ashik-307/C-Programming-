
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

int graph[MAX + 1][MAX + 1];
int visited[MAX + 1];
int parent[MAX + 1], level[MAX + 1];
int discovery[MAX + 1], finishing[MAX + 1];

int timer = 0, treeCount = 0;
int order[MAX + 1], orderCount = 0;

int edgeU[MAX * MAX], edgeV[MAX * MAX];
int edgeCount;

void DFS(int u)
{
    int v;

    visited[u] = 1;
    discovery[u] = ++timer;

    order[orderCount++] = u;

    for (v = 1; v <= MAX; v++)
    {
        if (graph[u][v] == 1 && visited[v] == 0)
        {
            parent[v] = u;
            level[v] = level[u] + 1;

            DFS(v);
        }
    }

    finishing[u] = ++timer;
}

int isDescendant(int u, int v)
{
    return discovery[u] < discovery[v] &&
           finishing[v] < finishing[u];
}

void printPath(int source, int destination)
{
    int path[MAX + 1];
    int count = 0;
    int current = destination;
    int i;

    if (discovery[destination] == 0 ||
        (destination != source && parent[destination] == -1))
    {
        printf("Path: No path found\n");
        return;
    }

    while (current != -1)
    {
        path[count++] = current;

        if (current == source)
            break;

        current = parent[current];
    }

    if (path[count - 1] != source)
    {
        printf("Path: No path found\n");
        return;
    }

    printf("Path:");

    for (i = count - 1; i >= 0; i--)
        printf(" %d", path[i]);

    printf("\n");
}

int main()
{
    FILE *fp;
    int n, m;
    int source, destination;
    int i, u, v;
    int isDAG = 1;

    fp = fopen("input.txt", "r");

    if (fp == NULL)
    {
        printf("Error: input.txt file not found.\n");
        return 1;
    }

    fscanf(fp, "%d %d", &n, &m);

    if (n < 1 || n > MAX || m < 0 || m > MAX * MAX)
    {
        printf("Invalid graph input.\n");
        fclose(fp);
        return 1;
    }

    edgeCount = m;

    for (i = 0; i < m; i++)
    {
        fscanf(fp, "%d %d", &u, &v);

        if (u < 1 || u > n || v < 1 || v > n)
        {
            printf("Invalid edge input.\n");
            fclose(fp);
            return 1;
        }

        graph[u][v] = 1;
        edgeU[i] = u;
        edgeV[i] = v;
    }

    fscanf(fp, "%d %d", &source, &destination);
    fclose(fp);

    if (source < 1 || source > n ||
        destination < 1 || destination > n)
    {
        printf("Invalid source or destination.\n");
        return 1;
    }

    for (i = 1; i <= n; i++)
    {
        parent[i] = -1;
        level[i] = 0;
    }

    treeCount = 1;
    DFS(source);

    for (i = 1; i <= n; i++)
    {
        if (visited[i] == 0)
        {
            treeCount++;
            parent[i] = -1;
            level[i] = 0;
            DFS(i);
        }
    }

    printf("DFS:");

    for (i = 0; i < orderCount; i++)
        printf(" %d", order[i]);

    printf("\n\n");

    printf("Vertex  Parent  Level  Discovery  Finishing\n");

    for (i = 1; i <= n; i++)
    {
        printf("%-7d %-7d %-6d %-10d %d\n",
               i, parent[i], level[i],
               discovery[i], finishing[i]);
    }

    printPath(source, destination);

    printf("DFS Trees: %d\n", treeCount);
    printf("Edge Classification:\n");

    for (i = 0; i < edgeCount; i++)
    {
        u = edgeU[i];
        v = edgeV[i];

        if (parent[v] == u)
        {
            printf("%d -> %d: Tree\n", u, v);
        }
        else if (u == v ||
                 (discovery[v] < discovery[u] &&
                  finishing[u] < finishing[v]))
        {
            printf("%d -> %d: Back\n", u, v);
            isDAG = 0;
        }
        else if (isDescendant(u, v))
        {
            printf("%d -> %d: Forward\n", u, v);
        }
        else
        {
            printf("%d -> %d: Cross\n", u, v);
        }
    }

    if (isDAG)
    {
        printf("DAG: Yes\n");

        for (i = 0; i < n; i++)
        {
            int j, maxIndex = i;

            for (j = i + 1; j < n; j++)
            {
                if (finishing[order[j]] >
                    finishing[order[maxIndex]])
                {
                    maxIndex = j;
                }
            }

            u = order[i];
            order[i] = order[maxIndex];
            order[maxIndex] = u;
        }

        printf("Topological Order:");

        for (i = 0; i < n; i++)
            printf(" %d", order[i]);

        printf("\n");
    }
    else
    {
        printf("DAG: No\n");
    }

    return 0;
}
