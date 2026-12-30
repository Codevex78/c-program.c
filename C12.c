#include <stdio.h>
#include <string.h>

#define MAX 10

int graph[MAX][MAX];
int visited[MAX];
char city[MAX][20];
int n;

void dfs(int v)
{
    int i;

    visited[v] = 1;
    printf("%s ", city[v]);

    for (i = 0; i < n; i++)
    {
        if (graph[v][i] == 1 && visited[i] == 0)
            dfs(i);
    }
}

void createGraph()
{
    int i, j, e, u, v;

    printf("Enter number of cities: ");
    scanf("%d", &n);

    printf("Enter City Names:\n");
    for (i = 0; i < n; i++)
        scanf("%s", city[i]);

    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            graph[i][j] = 0;

    printf("Enter number of roads: ");
    scanf("%d", &e);

    printf("Enter road connections using city numbers\n");
    for (i = 0; i < e; i++)
    {
        scanf("%d%d", &u, &v);
        graph[u][v] = 1;
        graph[v][u] = 1;
    }

    printf("Graph Created\n");
}

void displayGraph()
{
    int i, j;

    printf("\nAdjacency Matrix:\n\n");

    printf("\t");
    for (i = 0; i < n; i++)
        printf("%s\t", city[i]);

    printf("\n");

    for (i = 0; i < n; i++)
    {
        printf("%s\t", city[i]);
        for (j = 0; j < n; j++)
            printf("%d\t", graph[i][j]);
        printf("\n");
    }
}

void reachable()
{
    int i, start;

    printf("Enter Starting City Number: ");
    scanf("%d", &start);

    for (i = 0; i < n; i++)
        visited[i] = 0;

    printf("Reachable Cities: ");
    dfs(start);
    printf("\n");
}

void connected()
{
    int i, source, destination;

    printf("Enter Source City Number: ");
    scanf("%d", &source);

    printf("Enter Destination City Number: ");
    scanf("%d", &destination);

    for (i = 0; i < n; i++)
        visited[i] = 0;

    dfs(source);
    printf("\n");

    if (visited[destination])
        printf("Cities are Connected\n");
    else
        printf("Cities are Not Connected\n");
}

int main()
{
    int ch;

    do
    {
        printf("\n1. Create Graph");
        printf("\n2. Display Graph");
        printf("\n3. Reachable Cities");
        printf("\n4. Check Connectivity");
        printf("\n5. Exit");
        printf("\nEnter Choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
        case 1:
            createGraph();
            break;

        case 2:
            displayGraph();
            break;

        case 3:
            reachable();
            break;

        case 4:
            connected();
            break;

        case 5:
            printf("Program Ended\n");
            break;

        default:
            printf("Invalid Choice\n");
        }
    } while (ch != 5);

    return 0;
}
