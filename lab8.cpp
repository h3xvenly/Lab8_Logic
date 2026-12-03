#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <queue>

using namespace std;

//вершины нумеруются с 0 до n - 1

int n;              //количество вершин
int** G;            //матрица смежности
int* NUM;           //1 - вершина посещена, 0 - нет
int show = 1;       //1 - выводить вершины, 0 - нет (для замера времени)

//узел списка (для списков смежности и для очереди)
struct node
{
    int data;
    struct node* next;
};

struct node** adj;  //adj[i] - начало списка соседей вершины i

//своя очередь на списке
struct node* head = NULL;   //отсюда берем
struct node* last = NULL;   //сюда добавляем


void check_memory(void* p)
{
    if (p == NULL)
    {
        printf("Ошибка: не удалось выделить память\n");
        exit(1);
    }
}

void create_graph()
{
    //массив указателей на строки
    G = (int**)malloc(n * sizeof(int*));
    check_memory(G);

    //сами строки
    for (int i = 0; i < n; i++)
    {
        G[i] = (int*)malloc(n * sizeof(int));
        check_memory(G[i]);
    }

    NUM = (int*)malloc(n * sizeof(int));
    check_memory(NUM);
}

void free_graph()
{
    //сначала строки, потом массив указателей
    for (int i = 0; i < n; i++)
        free(G[i]);
    free(G);
    free(NUM);
}


int q_empty()
{
    if (head == NULL)
        return 1;
    else
        return 0;
}

void q_push(int x)
{
    struct node* p = (struct node*)malloc(sizeof(struct node));
    check_memory(p);
    p->data = x;
    p->next = NULL;

    if (head == NULL)
    {
        //очередь была пустой
        head = p;
        last = p;
    }
    else
    {
        //цепляем в конец
        last->next = p;
        last = p;
    }
}

int q_pop()
{
    struct node* p = head;      //запоминаем первый узел
    int x = p->data;

    head = p->next;
    if (head == NULL)
        last = NULL;            //очередь опустела

    free(p);
    return x;
}


void generate()
{
    for (int i = 0; i < n; i++)
    {
        G[i][i] = 0;            //диагональ - нули

        for (int j = i + 1; j < n; j++)
        {
            int value = rand() % 2;
            G[i][j] = value;
            G[j][i] = value;    //симметрия
        }
    }
}

void print_matrix()
{
    printf("\t");
    for (int j = 0; j < n; j++)
        printf("%d\t", j);
    printf("\n");

    for (int i = 0; i < n; i++)
    {
        printf("%d:\t", i);
        for (int j = 0; j < n; j++)
            printf("%d\t", G[i][j]);
        printf("\n");
    }
}


void make_lists()
{
    adj = (struct node**)malloc(n * sizeof(struct node*));
    check_memory(adj);

    for (int i = 0; i < n; i++)
    {
        adj[i] = NULL;

        //вставка в начало, j с конца - чтобы список был по возрастанию
        for (int j = n - 1; j >= 0; j--)
        {
            if (G[i][j] == 1)
            {
                struct node* p = (struct node*)malloc(sizeof(struct node));
                check_memory(p);
                p->data = j;
                p->next = adj[i];
                adj[i] = p;
            }
        }
    }
}

void print_lists()
{
    for (int i = 0; i < n; i++)
    {
        printf("%d: ", i);

        struct node* p = adj[i];
        while (p != NULL)
        {
            printf("%d ", p->data);
            p = p->next;
        }
        printf("\n");
    }
}

void free_lists()
{
    for (int i = 0; i < n; i++)
    {
        struct node* p = adj[i];
        while (p != NULL)
        {
            struct node* next_node = p->next;   //запоминаем до free
            free(p);
            p = next_node;
        }
    }
    free(adj);
}


void reset_visited()
{
    for (int i = 0; i < n; i++)
        NUM[i] = 0;
}

//матрица + queue из библиотеки
void BFS_std(int start)
{
    queue<int> Q;

    Q.push(start);
    NUM[start] = 1;         //помечаем при добавлении в очередь

    while (!Q.empty())
    {
        int v = Q.front();
        Q.pop();

        if (show == 1)
            printf("%d ", v);

        for (int i = 0; i < n; i++)
        {
            if (G[v][i] == 1 && NUM[i] == 0)
            {
                Q.push(i);
                NUM[i] = 1;
            }
        }
    }
}

//списки смежности + queue из библиотеки
void BFS_list(int start)
{
    queue<int> Q;

    Q.push(start);
    NUM[start] = 1;

    while (!Q.empty())
    {
        int v = Q.front();
        Q.pop();

        if (show == 1)
            printf("%d ", v);

        struct node* p = adj[v];
        while (p != NULL)
        {
            int u = p->data;
            if (NUM[u] == 0)
            {
                Q.push(u);
                NUM[u] = 1;
            }
            p = p->next;
        }
    }
}

//матрица + своя очередь
void BFS_own(int start)
{
    q_push(start);
    NUM[start] = 1;

    while (!q_empty())
    {
        int v = q_pop();

        if (show == 1)
            printf("%d ", v);

        for (int i = 0; i < n; i++)
        {
            if (G[v][i] == 1 && NUM[i] == 0)
            {
                q_push(i);
                NUM[i] = 1;
            }
        }
    }
}

//сначала обход от выбранной вершины, потом от остальных непосещенных (граф может быть несвязным)
void BFS_std_all(int start)
{
    reset_visited();
    BFS_std(start);
    for (int i = 0; i < n; i++)
    {
        if (NUM[i] == 0)
            BFS_std(i);
    }
}

void BFS_list_all(int start)
{
    reset_visited();
    BFS_list(start);
    for (int i = 0; i < n; i++)
    {
        if (NUM[i] == 0)
            BFS_list(i);
    }
}

void BFS_own_all(int start)
{
    reset_visited();
    BFS_own(start);
    for (int i = 0; i < n; i++)
    {
        if (NUM[i] == 0)
            BFS_own(i);
    }
}

//разница между двумя моментами времени в миллисекундах
//(секунды и наносекунды переводим в миллисекунды)
double diff_ms(struct timespec a, struct timespec b)
{
    return (b.tv_sec - a.tv_sec) * 1000.0 + (b.tv_nsec - a.tv_nsec) / 1000000.0;
}


int main()
{
    setlocale(LC_ALL, "ru");
    srand(time(NULL));      //чтобы граф каждый раз был разный

    int start;
    struct timespec t1, t2;
    double ms;

    printf("Введите количество вершин: ");
    scanf("%d", &n);
    if (n <= 0)
    {
        printf("Количество вершин должно быть больше нуля\n");
        return 1;
    }

    create_graph();
    generate();

    printf("Матрица смежности:\n");
    print_matrix();

    printf("Введите вершину, с которой начать обход (от 0 до %d): ", n - 1);
    scanf("%d", &start);
    if (start < 0 || start >= n)
    {
        printf("Такой вершины нет\n");
        free_graph();
        return 1;
    }

    //обход по матрице, std::queue
    printf("\nОбход в ширину (матрица, std::queue): ");
    show = 1;
    BFS_std_all(start);
    printf("\n");

    //повторяем обход без вывода, чтобы печать не влияла на время
    show = 0;
    clock_gettime(CLOCK_MONOTONIC, &t1);
    BFS_std_all(start);
    clock_gettime(CLOCK_MONOTONIC, &t2);
    ms = diff_ms(t1, t2);
    printf("Время: %.6f мс (%.3f мкс)\n", ms, ms * 1000);

    //обход по спискам смежности
    make_lists();
    printf("\nСписки смежности:\n");
    print_lists();
    printf("Обход в ширину (списки смежности): ");
    show = 1;
    BFS_list_all(start);
    printf("\n");

    show = 0;
    clock_gettime(CLOCK_MONOTONIC, &t1);
    BFS_list_all(start);
    clock_gettime(CLOCK_MONOTONIC, &t2);
    ms = diff_ms(t1, t2);
    printf("Время: %.6f мс (%.3f мкс)\n", ms, ms * 1000);
    free_lists();

    //обход по матрице, своя очередь
    printf("\nОбход в ширину (матрица, своя очередь): ");
    show = 1;
    BFS_own_all(start);
    printf("\n");

    show = 0;
    clock_gettime(CLOCK_MONOTONIC, &t1);
    BFS_own_all(start);
    clock_gettime(CLOCK_MONOTONIC, &t2);
    ms = diff_ms(t1, t2);
    printf("Время: %.6f мс (%.3f мкс)\n", ms, ms * 1000);

    free_graph();

    return 0;
}