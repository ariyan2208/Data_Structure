
#include <stdio.h>

int main()
{
    int n, source, i, j;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    int adj[n][n], visited[n];
    int parent[n], level[n], queue[n];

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
        parent[i] = -1;
        level[i] = -1;
    }

    int front = 0, rear = 0;

    visited[source] = 1;
    level[source] = 0;
    queue[rear++] = source;

    printf("\nBFS Traversal: ");

    while(front < rear)
    {
        int current = queue[front++];

        printf("%d ", current);

        for(i = 0; i < n; i++)
        {
            if(adj[current][i] == 1 && visited[i] == 0)
            {
                visited[i] = 1;
                parent[i] = current;
                level[i] = level[current] + 1;

                queue[rear++] = i;
            }
        }
    }

    printf("\n\nNode\tParent\tLevel\n");

    for(i = 0; i < n; i++)
    {
        if(visited[i] == 1)
        {
            printf("%d\t%d\t%d\n",
                   i, parent[i], level[i]);
        }
    }

    return 0;
}
