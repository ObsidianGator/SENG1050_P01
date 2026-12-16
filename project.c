/*
* FILE : project.c
* PROJECT : SENG1050_P01
* PROGRAMMER : Ethan Halstead
* FIRST VERSION : 2026-10-15
* DESCRIPTION :
* This file is the only file of the program.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Macros
#define TABLE_SIZE 127
#define MAX_COUNTRY_LENGTH 20
#define FIND_CHEAPEST 1
#define FIND_MOST_EXPENSIVE 2
#define FIND_LIGHTEST 3
#define FIND_HEAVIEST 4

//Structure Definitions
typedef struct Parcel {
    char* destination;
    int weight;
    float valuation;
    struct Parcel* left;
    struct Parcel* right;
} Parcel;

typedef struct {
    Parcel* buckets[TABLE_SIZE];
} HashTable;


//Function Prototypes
void initializeTable(HashTable* table);
unsigned long djb2hash(unsigned char* str);
int getBucketIndex(const char* country);
Parcel* createParcel(const char* destination, int weight, float valuation);
void insertParcel(Parcel** root, Parcel* newParcel);
void loadFile(HashTable* table, const char* filename);
void readCountry(char* country, size_t size);
int readInteger(const char* prompt);
void clearInputBuffer(void);
void printParcel(const Parcel* parcel);
void displayParcels(Parcel* root, const char* country);
void displayParcelsByWeight(Parcel* root, const char* country, int weight, char comparison);
int calculateTotals(Parcel* root, const char* country, int* totalWeight, float* totalValuation, int count);
void findParcelByValuation(Parcel* root, const char* country, Parcel** result, int criteria);
Parcel* findParcelByWeight(Parcel* root, int criteria);
void freeTable(HashTable* table);
void freeTree(Parcel* root);


/*
* FUNCTION : main
* DESCRIPTION : the starting point of the program that calls everywhere else
* PARAMETERS : N/A
* RETURNS : int
*/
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
            int index;
            int weight;
            char comparison;

            readCountry(country, sizeof(country));

            weight = readInteger("Enter weight in grams: ");

            printf("Enter H for heavier or L for lighter: ");
            scanf_s(" %c", &comparison, 1);
            clearInputBuffer();

            if (comparison != 'H' && comparison != 'h' && comparison != 'L' && comparison != 'l') {
                printf("Invalid comparison choice.\n");
            }
            else {
                index = getBucketIndex(country);

                displayParcelsByWeight(table.buckets[index], country, weight, comparison);
            }

            break;
        }

        case 3:
        {
            int index;
            int count = 0;
            int totalWeight = 0;
            float totalValuation = 0.0f;

            readCountry(country, sizeof(country));

            index = getBucketIndex(country);

            count = calculateTotals(table.buckets[index], country, &totalWeight, &totalValuation, count);
            totalWeight = totalWeight / count;
            totalValuation = totalValuation / count;
            printf("Average parcel load: %d grams\n", totalWeight);
            printf("Average valuation: $%.2f\n", totalValuation);

            break;
        }

        case 4:
        {
            int index;
            Parcel* cheapest = NULL;
            Parcel* mostExpensive = NULL;

            readCountry(country, sizeof(country));

            index = getBucketIndex(country);

            findParcelByValuation(table.buckets[index], country, &cheapest, FIND_CHEAPEST);

            findParcelByValuation(table.buckets[index], country, &mostExpensive, FIND_MOST_EXPENSIVE);

            if (cheapest == NULL || mostExpensive == NULL) {
                printf("No parcels found for that country.\n");
            }
            else {
                printf("Cheapest parcel: %s, %d grams, $%.2f\n", cheapest->destination, cheapest->weight, cheapest->valuation);
                printf("Most expensive parcel: %s, %d grams, $%.2f\n", mostExpensive->destination, mostExpensive->weight, mostExpensive->valuation);
            }

            break;
        }

        case 5:
        {
            int index;
            Parcel* lightest;
            Parcel* heaviest;

            readCountry(country, sizeof(country));

            index = getBucketIndex(country);

            lightest = findParcelByWeight(table.buckets[index], FIND_LIGHTEST);

            heaviest = findParcelByWeight(table.buckets[index], FIND_HEAVIEST
            );

            if (lightest == NULL || heaviest == NULL) {
                printf("No parcels found for that country.\n");
            }
            else {
                printf("Lightest parcel: %s, %d grams, $%.2f\n", lightest->destination, lightest->weight, lightest->valuation);
                printf("Heaviest parcel: %s, %d grams, $%.2f\n", heaviest->destination, heaviest->weight, heaviest->valuation);
            }

            break;
        }

        case 6:
            break;

        default:
            printf("Invalid menu choice.\n");
            break;
        }
    }
    freeTable(&table);

    return 0;
}

/*
* FUNCTION : initializeTable
* DESCRIPTION : Initializes the hash table to have all its buckets points to NULL
* PARAMETERS : HashTable* table
* RETURNS : N/A
*/
void initializeTable(HashTable* table)
{
    int i;

    for (i = 0; i < TABLE_SIZE; i++) {
        table->buckets[i] = NULL;
    }
}

/*
* FUNCTION : djb2hash
* DESCRIPTION : Hash equation from the linked website
* PARAMETERS : unsigned char* str
* RETURNS : unsigned long
*/
unsigned long djb2hash(unsigned char* str)
{
    unsigned long hash = 5381;
    int c;

    while (c = *str++)
        hash = ((hash << 5) + hash) + c;

    return hash;
}

/*
* FUNCTION : getBucketIndex
* DESCRIPTION : gets the index of the bucket by calling the hash function.
* PARAMETERS : const char* country
* RETURNS : int
*/
int getBucketIndex(const char* country)
{
    return (int)(djb2hash(country) % TABLE_SIZE);
}

/*
* FUNCTION : createParcel
* DESCRIPTION : creates a new parcel with the given data
* PARAMETERS : const char* destination, int weight, float valuation
* RETURNS : Parcel*
*/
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

/*
* FUNCTION : insertParcel
* DESCRIPTION : Inserts a given parcel into the bst from the root
* PARAMETERS : Parcel** root, Parcel* newParcel
* RETURNS : N/A
*/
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

/*
* FUNCTION : loadFile
* DESCRIPTION : Loads the file contents into the hash table and in tern, bst
* PARAMETERS : HashTable* table, const char* filename
* RETURNS : N/A
*/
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

/*
* FUNCTION : readCountry
* DESCRIPTION : reads the user input for a country
* PARAMETERS : char* country, size_t size
* RETURNS : N/A
*/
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

/*
* FUNCTION : readInteger
* DESCRIPTION : reads the user input for an int
* PARAMETERS : const char* prompt
* RETURNS : N/A
*/
int readInteger(const char* prompt)
{
    int value;
    int result;

    while (1) {
        printf("%s", prompt);

        result = scanf_s("%d", &value);

        if (result == 1) {
            clearInputBuffer();
            return value;
        }

        printf("Invalid integer.\n");
        clearInputBuffer();
    }
}

/*
* FUNCTION : clearInputBuffer
* DESCRIPTION : clears the input buffer for any extra input leftover
* PARAMETERS : N/A
* RETURNS : N/A
*/
void clearInputBuffer(void)
{
    int character;

    while ((character = getchar()) != '\n' && character != EOF) {
    }
}

/*
* FUNCTION : printParcel
* DESCRIPTION : prints the contents of a give parcel to the user
* PARAMETERS : const Parcel* parcel
* RETURNS : N/A
*/
void printParcel(const Parcel* parcel)
{
    printf("Destination: %s\n", parcel->destination);
    printf("Weight: %d grams\n", parcel->weight);
    printf("Valuation: $%.2f\n", parcel->valuation);
}

/*
* FUNCTION : displayParcels
* DESCRIPTION : displays all the parcels for a given country
* PARAMETERS : Parcel* root, const char* country
* RETURNS : N/A
*/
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

/*
* FUNCTION : displayParcelsByWeight
* DESCRIPTION : Displays all the parcels of a given country that are higher or lower than a given weight
* PARAMETERS : Parcel* root, const char* country, int weight, char comparison
* RETURNS : N/A
*/
void displayParcelsByWeight(Parcel* root, const char* country, int weight, char comparison)
{
    if (root == NULL) {
        return;
    }

    displayParcelsByWeight(root->left, country, weight, comparison);

    if (strcmp(root->destination, country) == 0) {
        if ((comparison == 'H' || comparison == 'h') && root->weight > weight) {
            printParcel(root);
        }

        if ((comparison == 'L' || comparison == 'l') && root->weight < weight) {
            printParcel(root);
        }
    }

    displayParcelsByWeight(root->right, country, weight, comparison);
}

/*
* FUNCTION : calculateTotals
* DESCRIPTION : Calculates the total parcel weight and value for a given country
* PARAMETERS : Parcel* root, const char* country, int* totalWeight, float* totalValuation
* RETURNS : N/A
*/
int calculateTotals(Parcel* root, const char* country, int* totalWeight, float* totalValuation, int count)
{
    if (root == NULL) { 
        return count;
    }
    count += 1;
    count = calculateTotals(root->left, country, totalWeight, totalValuation, count);

    if (strcmp(root->destination, country) == 0) {
        *totalWeight += root->weight;
        *totalValuation += root->valuation;
    }

    count = calculateTotals(root->right, country, totalWeight, totalValuation, count);
    return count;
}

/*
* FUNCTION : findParcelByValuation
* DESCRIPTION : finds either the cheapest or most expensive parcel for a given country
* PARAMETERS : Parcel* root, const char* country, Parcel** result, int criteria
* RETURNS : N/A
*/
void findParcelByValuation(Parcel* root, const char* country, Parcel** result, int criteria)
{
    if (root == NULL) {
        return;
    }

    findParcelByValuation(root->left, country, result, criteria);

    if (strcmp(root->destination, country) == 0) {
        if (*result == NULL) {
            *result = root;
        }
        else if (criteria == FIND_CHEAPEST && root->valuation < (*result)->valuation) {
            *result = root;
        }
        else if (criteria == FIND_MOST_EXPENSIVE && root->valuation > (*result)->valuation) {
            *result = root;
        }
    }

    findParcelByValuation(root->right, country, result, criteria);
}

/*
* FUNCTION : findParcelByWeight
* DESCRIPTION : Finds either the heaviest or lightest parcel for a given country
* PARAMETERS : Parcel* root, int criteria
* RETURNS : Parcel*
*/
Parcel* findParcelByWeight(Parcel* root, int criteria)
{
    if (root == NULL) {
        return NULL;
    }

    if (criteria == FIND_LIGHTEST) {
        while (root->left != NULL) {
            root = root->left;
        }
    }
    else if (criteria == FIND_HEAVIEST) {
        while (root->right != NULL) {
            root = root->right;
        }
    }

    return root;
}

/*
* FUNCTION : freeTable
* DESCRIPTION : frees the hash table from memory
* PARAMETERS : HashTable* table
* RETURNS : N/A
*/
void freeTable(HashTable* table)
{
    int i;

    for (i = 0; i < TABLE_SIZE; i++) {
        freeTree(table->buckets[i]);
        table->buckets[i] = NULL;
    }
}

/*
* FUNCTION : freeTree
* DESCRIPTION : frees a bst from memory
* PARAMETERS : Parcel* root
* RETURNS : N/A
*/
void freeTree(Parcel* root)
{
    if (root == NULL) {
        return;
    }

    freeTree(root->left);
    freeTree(root->right);

    free(root->destination);
    free(root);
}