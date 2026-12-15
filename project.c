#include <stdio.h>
#include <string.h>

#define TABLE_SIZE 127
#define MAX_COUNTRY_LENGTH 20

typedef struct {
    char* destination;
    int weight;
    float valuation;
    struct Parcel* left;
    struct Parcel* right;
} Parcel;

typedef struct {
    Parcel* buckets[TABLE_SIZE];
} HashTable;



void initializeTable(HashTable* table);

unsigned long hash(const char* text);

int getBucketIndex(const char* country);

Parcel* createParcel(const char* destination, int weight, float valuation);

void insertParcel(Parcel** root, Parcel* newParcel);

void loadFile(HashTable* table, const char* filename);

void readCountry(char* country, size_t size);

void clearInputBuffer(void);

void displayParcels(Parcel* root, const char* country);


int main(void)
{
    HashTable table;
    int choice = 0;
    char country[MAX_COUNTRY_LENGTH + 1];

    initializeTable(&table);

    loadFile(&table, "couriers.txt");

    while (choice != 6) {
        printf("\n1. Display all parcels for a country\n");
        printf("2. Display parcels heavier or lighter than a weight\n");
        printf("3. Display the total parcel load and valuation\n");
        printf("4. Display the cheapest and most expensive parcel\n");
        printf("5. Display the lightest and heaviest parcel\n");
        printf("6. Exit\n");

        choice = readInteger("Enter choice: ");

        switch (choice) {
        case 1:
        {
            int index;
            readCountry(country, sizeof(country));
            index = getBucketIndex(country);
            displayParcels(table.buckets[index], country);

            break;
        }

        case 2:
        {
            
            break;
        }

        case 3:
        {
            break;
        }

        case 4:
        {
            
            break;
        }

        case 5:
        {
            
            break;
        }

        case 6:
            break;

        default:
            printf("Invalid menu choice.\n");
            break;
        }
    }
    return 0;
}


void initializeTable(HashTable* table)
{
    int i;

    for (i = 0; i < TABLE_SIZE; i++) {
        table->buckets[i] = NULL;
    }
}


unsigned long hash(unsigned char* str)
{
    unsigned long hash = 5381;
    int c;

    while (c = *str++)
        hash = ((hash << 5) + hash) + c;

    return hash;
}


int getBucketIndex(const char* country)
{
    return (int)(hash(country) % TABLE_SIZE);
}


Parcel* createParcel(const char* destination, int weight, float valuation)
{
    Parcel* newParcel;
    size_t destinationLength;

    newParcel = malloc(sizeof(Parcel));

    if (newParcel == NULL) {
        return NULL;
    }

    destinationLength = strlen(destination) + 1;

    newParcel->destination = malloc(destinationLength);

    if (newParcel->destination == NULL) {
        free(newParcel);
        return NULL;
    }

    if (strcpy_s(newParcel->destination, destinationLength, destination) != 0) {
        free(newParcel->destination);
        free(newParcel);
        return NULL;
    }

    newParcel->weight = weight;
    newParcel->valuation = valuation;
    newParcel->left = NULL;
    newParcel->right = NULL;

    return newParcel;
}


void insertParcel(Parcel** root, Parcel* newParcel)
{
    if (*root == NULL) {
        *root = newParcel;
    }
    else if (newParcel->weight < (*root)->weight) {
        insertParcel(&((*root)->left), newParcel);
    }
    else if (newParcel->weight > (*root)->weight) {
        insertParcel(&((*root)->right), newParcel);
    }
    else {
        free(newParcel->destination);
        free(newParcel);
    }
}



void loadFile(HashTable* table, const char* filename)
{
    FILE* file = NULL;
    errno_t fileError;

    char destination[MAX_COUNTRY_LENGTH + 1];
    int weight;
    float valuation;
    int index;
    Parcel* newParcel;

    fileError = fopen_s(&file, filename, "r");

    if (fileError != 0 || file == NULL) {
        printf("Error: could not open %s.\n", filename);
        return;
    }

    while (fscanf_s(file, " %20[^,],%d,%f", destination, sizeof(destination), &weight, &valuation) == 3) {

        newParcel = createParcel(destination, weight, valuation);

        if (newParcel == NULL) {
            printf("Error: memory allocation failed.\n");
            fclose(file);
            return;
        }

        index = getBucketIndex(destination);

        insertParcel(&(table->buckets[index]), newParcel);
    }

    fclose(file);
}


void readCountry(char* country, size_t size)
{
    int result;

    printf("Enter country name: ");

    result = scanf_s(" %20[^\n]", country, (unsigned)size);

    clearInputBuffer();

    if (result != 1) {
        country[0] = '\0';
    }
}

void clearInputBuffer(void)
{
    int character;

    while ((character = getchar()) != '\n' && character != EOF) {
    }
}

void displayParcels(Parcel* root, const char* country)
{
    if (root == NULL) {
        return;
    }

    displayParcels(root->left, country);

    if (strcmp(root->destination, country) == 0) {
        printParcel(root);
    }

    displayParcels(root->right, country);
}
