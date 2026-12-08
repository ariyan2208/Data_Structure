
#include <stdio.h>

int main()
{
    int n, source, i, j;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    int adj[n][n], visited[n], queue[n];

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

    int front = 0, rear = 0;

    visited[source] = 1;
    queue[rear++] = source;

    printf("BFS Traversal: ");

    while(front < rear)
    {
        int current = queue[front++];

        printf("%d ", current);

        for(i = 0; i < n; i++)
        {
            if(adj[current][i] == 1 && visited[i] == 0)
            {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }

    return 0;
}
