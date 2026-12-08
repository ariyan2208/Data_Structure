
#include <stdio.h>

int main()
{
    int n, source, destination;
    int i, j;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    int adj[n][n];
    int visited[n], parent[n], queue[n];
    int path[n];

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

    int front = 0, rear = 0;

    visited[source] = 1;
    queue[rear++] = source;

    while(front < rear)
    {
        int current = queue[front++];

        if(current == destination)
            break;

        for(i = 0; i < n; i++)
        {
            if(adj[current][i] == 1 && visited[i] == 0)
            {
                visited[i] = 1;
                parent[i] = current;
                queue[rear++] = i;
            }
        }
    }

    if(visited[destination] == 0)
    {
        printf("No path exists.\n");
    }
    else
    {
        int count = 0;
        int current = destination;

        while(current != -1)
        {
            path[count++] = current;
            current = parent[current];
        }

        printf("Shortest Path: ");

        for(i = count - 1; i >= 0; i--)
        {
            printf("%d", path[i]);

            if(i > 0)
                printf(" -> ");
        }

        printf("\n");
    }

    return 0;
}
