#include <stdio.h>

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


int main(void)
{
    int choice = 0;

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