#include <stdio.h>
#include <stdlib.h>
#include <time.h>

long long comparatii = 0;
long long schimbari = 0;

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
    schimbari++;
}

void heapify(int arr[], int n, int i) {
    int largest = i;
    int st = 2 * i + 1;
    int dr = 2 * i + 2;

    if (st < n) {
        comparatii++;
        if (arr[st] > arr[largest])
            largest = st;
    }

    if (dr < n) {
        comparatii++;
        if (arr[dr] > arr[largest])
            largest = dr;
    }

    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(int arr[], int n) {

    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);
        heapify(arr, i, 0);
    }
}

void afisare(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

void randomArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        arr[i] = rand() % 100000;
}

void ascendingArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        arr[i] = i;
}

void descendingArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        arr[i] = n - i;
}

int compareQsort(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

void analizaHeap(int arr[], int n) {

    comparatii = 0;
    schimbari = 0;

    clock_t start = clock();

    heapSort(arr, n);

    clock_t stop = clock();

    double timp = (double)(stop - start) / CLOCKS_PER_SEC;

    printf("\n--- Heap Sort ---\n");
    printf("Elemente: %d\n", n);
    printf("Comparatii: %lld\n", comparatii);
    printf("Schimbari: %lld\n", schimbari);
    printf("Timp executie: %.5f secunde\n", timp);
}

void analizaQsort(int arr[], int n) {

    clock_t start = clock();

    qsort(arr, n, sizeof(int), compareQsort);

    clock_t stop = clock();

    double timp = (double)(stop - start) / CLOCKS_PER_SEC;

    printf("\n--- qsort() ---\n");
    printf("Elemente: %d\n", n);
    printf("Timp executie: %.5f secunde\n", timp);
}

int main() {

    srand(time(NULL));

    int opt;
    int n;

    do {

        printf("\n============================\n");
        printf("1. Tablou demonstrativ\n");
        printf("2. Tablou aleatoriu\n");
        printf("3. Tablou sortat crescator\n");
        printf("4. Tablou sortat descrescator\n");
        printf("5. Analiza qsort()\n");
        printf("0. Iesire\n");
        printf("============================\n");
        printf("Optiunea: ");
        scanf("%d", &opt);

        if (opt == 1) {

            printf("n = ");
            scanf("%d", &n);

            if (n < 5 || n > 20) {
                printf("n trebuie intre 5 si 20!\n");
                continue;
            }

            int arr[20];

            printf("Introduceti elementele:\n");

            for (int i = 0; i < n; i++)
                scanf("%d", &arr[i]);

            printf("\nTablou initial:\n");
            afisare(arr, n);

            analizaHeap(arr, n);

            printf("\nTablou sortat:\n");
            afisare(arr, n);
        }

        else if (opt >= 2 && opt <= 5) {

            printf("Alegeti n (10000 / 100000 / 1000000): ");
            scanf("%d", &n);

            int *arr = (int*)malloc(n * sizeof(int));

            if (arr == NULL) {
                printf("Memorie insuficienta!\n");
                return 1;
            }

            if (opt == 2)
                randomArray(arr, n);

            else if (opt == 3)
                ascendingArray(arr, n);

            else
                descendingArray(arr, n);

            if (opt == 5)
                analizaQsort(arr, n);
            else
                analizaHeap(arr, n);

            free(arr);
        }

    } while (opt != 0);

    return 0;
}