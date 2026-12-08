
#include <stdio.h>

int adj[100][100];
int visited[100];
int parent[100];
int n;

int DFS(int node, int destination)
{
    int i;

    visited[node] = 1;

    if(node == destination)
    {
        return 1;
    }

    for(i = 0; i < n; i++)
    {
        if(adj[node][i] == 1 && visited[i] == 0)
        {
            parent[i] = node;

            if(DFS(i, destination))
            {
                return 1;
            }
        }
    }

    return 0;
}

int main()
{
    int i, j, source, destination;
    int path[100], count = 0;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            scanf("%d", &adj[i][j]);
        }
    }

    printf("Enter source node: ");
    scanf("%d", &source);

    printf("Enter destination node: ");
    scanf("%d", &destination);

    for(i = 0; i < n; i++)
    {
        visited[i] = 0;
        parent[i] = -1;
    }

    if(DFS(source, destination))
    {
        int current = destination;

        while(current != -1)
        {
            path[count++] = current;
            current = parent[current];
        }

        printf("DFS Path: ");

        for(i = count - 1; i >= 0; i--)
        {
            printf("%d", path[i]);

            if(i > 0)
            {
                printf(" -> ");
            }
        }
    }
    else
    {
        printf("No path exists.");
    }

    printf("\n");

    return 0;
}
