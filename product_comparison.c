#include <stdio.h>
#include <string.h>

struct Product {
    char name[50];
    float price;
};

void displayProducts(struct Product p[], int n) {
    int i;

    printf("\n----- PRODUCT LIST -----\n");
    printf("%-20s %s\n", "Product", "Price");
    printf("-------------------------------\n");

    for (i = 0; i < n; i++) {
        printf("%-20s Rs. %.2f\n", p[i].name, p[i].price);
    }
}

void searchProduct(struct Product p[], int n) {
    char searchName[50];
    int i, found = 0;

    printf("\nEnter product name to search: ");
    scanf(" %49[^\n]", searchName);

    for (i = 0; i < n; i++) {
        if (strcmp(p[i].name, searchName) == 0) {
            printf("\nProduct Found!\n");
            printf("Name: %s\n", p[i].name);
            printf("Price: Rs. %.2f\n", p[i].price);
            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("\nProduct not found!\n");
    }
}

void swap(struct Product *a, struct Product *b) {
    struct Product temp = *a;
    *a = *b;
    *b = temp;
}

int partition(struct Product p[], int low, int high) {
    float pivot = p[high].price;
    int i = low - 1;
    int j;

    for (j = low; j < high; j++) {
        if (p[j].price < pivot) {
            i++;
            swap(&p[i], &p[j]);
        }
    }

    swap(&p[i + 1], &p[high]);
    return i + 1;
}

void quickSort(struct Product p[], int low, int high) {
    if (low < high) {
        int pi = partition(p, low, high);

        quickSort(p, low, pi - 1);
        quickSort(p, pi + 1, high);
    }
}

void insertionSort(struct Product p[], int n) {
    int i, j;
    struct Product key;

    for (i = 1; i < n; i++) {
        key = p[i];
        j = i - 1;

        while (j >= 0 && p[j].price < key.price) {
            p[j + 1] = p[j];
            j--;
        }

        p[j + 1] = key;
    }
}

int main() {
    struct Product products[5] = {
        {"Keyboard", 800},
        {"Mouse", 450},
        {"Headphones", 1200},
        {"Monitor", 8500},
        {"Speaker", 1500}
    };

    struct Product sorted[5];
    int choice, i;

    do {
        printf("\n================================\n");
        printf(" PRODUCT PRICE COMPARISON SYSTEM\n");
        printf("================================\n");
        printf("1. Display All Products\n");
        printf("2. Search a Product\n");
        printf("3. Sort by Price (Low to High)\n");
        printf("4. Sort by Price (High to Low)\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input! Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                displayProducts(products, 5);
                break;

            case 2:
                searchProduct(products, 5);
                break;

            case 3:
                for (i = 0; i < 5; i++)
                    sorted[i] = products[i];

                quickSort(sorted, 0, 4);
                printf("\nProducts sorted using Quick Sort:\n");
                displayProducts(sorted, 5);
                break;

            case 4:
                for (i = 0; i < 5; i++)
                    sorted[i] = products[i];

                insertionSort(sorted, 5);
                printf("\nProducts sorted using Insertion Sort:\n");
                displayProducts(sorted, 5);
                break;

            case 5:
                printf("\nThank you for using the system!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 5);

    return 0;
}
