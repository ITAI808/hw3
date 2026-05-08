#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct
{
    int weight;
    int profit;
    double ratio;

} Item;

Item items[1000];
int nj;
int Cj;
int maxprofit;


int sort(const void *a, const void *b)
{
    Item *x = (Item *)a;
    Item *y = (Item *)b;

    if (x->ratio < y->ratio)
        return 1;

    if (x->ratio > y->ratio)
        return -1;

    return 0;
}


int greedy1(Item arr[], int n, int C)
{
    qsort(arr, n, sizeof(Item), sort);

    int totalweight = 0;
    int totalprofit = 0;

    for (int i = 0; i < n; i++)
    {
        if (totalweight + arr[i].weight <= C)
        {
            totalweight += arr[i].weight;
            totalprofit += arr[i].profit;
        }
    }

    return totalprofit;
}



int greedy2(Item arr[], int n, int C)
{
    int greedyProfit = greedy1(arr, n, C);

    int best = 0;

    for (int i = 0; i < n; i++)
    {
        if (arr[i].weight <= C)
        {
            if (arr[i].profit > best)
            {
                best = arr[i].profit;
            }
        }
    }

    if (greedyProfit > best)
        return greedyProfit;

    return best;
}



double bound(int i, int weight, int profit)
{
    if (weight >= Cj)
        return 0;

    double result = profit;

    int totalweight = weight;

    int j = i + 1;

    while (j < nj &&
           totalweight + items[j].weight <= Cj)
    {
        totalweight += items[j].weight;
        result += items[j].profit;

        j++;
    }

    if (j < nj)
    {
        result += (Cj - totalweight) * items[j].ratio;
    }

    return result;
}



void backtracking(int i, int profit, int weight)
{
    if (weight <= Cj && profit > maxprofit)
    {
        maxprofit = profit;

    }

    if (bound(i, weight, profit) > maxprofit)
    {
        if (i + 1 >= nj)
            return;


        backtracking(i + 1, profit + items[i + 1].profit,weight + items[i + 1].weight);


        backtracking(i + 1, profit, weight);
    }
}

int main(int argc, char *argv[])
{

    FILE *inputFile = fopen(argv[1], "r");

    if (inputFile == NULL)
    {
        printf("could not open input file\n");
        return 1;
    }

    FILE *outputFile = fopen(argv[2], "w");

    if (outputFile == NULL)
    {
        printf("could not open output file\n");
        return 1;
    }

    int mode = atoi(argv[3]);

    while (fscanf(inputFile, "%d %d", &nj, &Cj) == 2)
    {
        for (int i = 0; i < nj; i++)
        {
            fscanf(inputFile, "%d %d", &items[i].weight, &items[i].profit);
            items[i].ratio = (double)items[i].profit / items[i].weight;
        }

        clock_t start = clock();

        int result = 0;

  
        if (mode == 0)
        {
            result = greedy1(items, nj, Cj);
        }


        else if (mode == 1)
        {
            result = greedy2(items, nj, Cj);
        }

    
        else if (mode == 2)
        {
            qsort(items, nj, sizeof(Item), sort);

            maxprofit = greedy2(items, nj, Cj);


            backtracking(-1, 0, 0);

            result = maxprofit;
        }

        clock_t end = clock();

        double time =
            ((double)(end - start)) * 1000 / CLOCKS_PER_SEC;

        fprintf(outputFile,
                "%d %d %.6f\n",
                nj,
                result,
                time);
    }

    fclose(inputFile);
    fclose(outputFile);

    return 0;
}