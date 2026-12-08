
#include <stdio.h>

int adj[100][100];
int visited[100];
int n;

void DFS(int node)
{
    int i;

    visited[node] = 1;
    printf("%d ", node);

    for(i = 0; i < n; i++)
    {
        if(adj[node][i] == 1 && visited[i] == 0)
        {
            DFS(i);
        }
    }
}

int main()
{
    int i, j, source;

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

    for(i = 0; i < n; i++)
    {
        visited[i] = 0;
    }

    printf("DFS Traversal: ");
    DFS(source);

    return 0;
}
