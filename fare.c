/*
 * Davao City Jeepney Fare Calculator
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BASE_FARE_CENTAVOS 1400
#define BASE_DISTANCE_KM 4
#define PER_KM_CENTAVOS 200
#define DISCOUNT_PERCENT 20
#define MAX_DISTANCE_KM 10000

/* A passenger keeps a name string and the discount they receive. */
typedef struct {
    char name[24]; /* This character array stores the passenger type name. */
    int discountPercent;
} Passenger;

/* This array lists the four passenger types used by the program. */
const Passenger PASSENGERS[] = {
    {"Regular", 0},
    {"Student", DISCOUNT_PERCENT},
    {"Senior citizen", DISCOUNT_PERCENT},
    {"PWD", DISCOUNT_PERCENT}
};

/* Reads one line; the prompt and input buffer are character arrays. */
int readInputLine(const char prompt[], char buffer[], int bufferSize)
{
    int character;

    printf("%s", prompt);
    fflush(stdout);
    if (fgets(buffer, bufferSize, stdin) == NULL) {
        return 0;
    }

    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
        while ((character = getchar()) != '\n' && character != EOF) {
        }
        return -1;
    }
    return 1;
}

/* Reads an integer in range and uses a pointer to return the answer. */
int readInteger(const char prompt[], int minimum, int maximum, int *answer)
{
    char line[128]; /* This array holds the line typed by the user. */
    int status;
    long value;
    char *end; /* strtol uses this pointer to show where the number ends. */

    for (;;) {
        status = readInputLine(prompt, line, sizeof(line));
        if (status == 0) {
            return 0;
        }
        if (status < 0) {
            printf("Error: input is too long. Please try again.\n");
            continue;
        }

        value = strtol(line, &end, 10);
        while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n') {
            end++;
        }
        if (end != line && *end == '\0'
                && value >= minimum && value <= maximum) {
            *answer = (int)value;
            return 1;
        }
        printf("Error: enter a whole number from %d to %d.\n",
               minimum, maximum);
    }
}

/* Reads a positive distance in kilometers and returns it through a pointer. */
int readDistance(double *distance)
{
    char line[128]; /* This array holds the distance typed by the user. */
    int status;
    double value;
    char *end; /* strtod uses this pointer to show where the number ends. */

    for (;;) {
        status = readInputLine("Enter distance in kilometers: ",
                               line, sizeof(line));
        if (status == 0) {
            return 0;
        }
        if (status < 0) {
            printf("Error: input is too long. Please try again.\n");
            continue;
        }

        value = strtod(line, &end);
        while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n') {
            end++;
        }
        if (end != line && *end == '\0'
                && value > 0.0 && value <= MAX_DISTANCE_KM) {
            *distance = value;
            return 1;
        }
        printf("Error: enter a number greater than 0 and no more than "
               "%d km.\n", MAX_DISTANCE_KM);
    }
}

/* Rounds cents to the nearest whole peso. */
int roundToPeso(int centavos)
{
    return ((centavos + 50) / 100) * 100;
}

/* Calculates a fare, rounding every partial kilometer up to a full one. */
int calculateFare(double distance, int discountPercent)
{
    int billableKm = (int)distance;
    int fare = BASE_FARE_CENTAVOS;
    int discountedFare;

    if (distance > billableKm) {
        billableKm++;
    }
    if (billableKm > BASE_DISTANCE_KM) {
        fare += (billableKm - BASE_DISTANCE_KM) * PER_KM_CENTAVOS;
    }
    discountedFare = (fare / 100) * (100 - discountPercent)
                   + ((fare % 100) * (100 - discountPercent)) / 100;
    return roundToPeso(discountedFare);
}

/* Prints an amount in pesos from a value stored as centavos. */
void printPesos(int centavos)
{
    printf("PHP %d.%02d", centavos / 100, centavos % 100);
}

/* Shows the repeating menu and its four available choices. */
void showMenu(void)
{
    printf("\n+--------------------------------+\n");
    printf("| Davao Jeepney Fare Calculator  |\n");
    printf("+--------------------------------+\n");
    printf("| 1. Compute a fare              |\n");
    printf("| 2. Fare matrix                 |\n");
    printf("| 3. Discount information        |\n");
    printf("| 4. Exit                        |\n");
    printf("+--------------------------------+\n");
}

/* Prints a boxed receipt using a pointer to the selected passenger. */
void showReceipt(double distance, const Passenger *passenger)
{
    int regularFare = calculateFare(distance, 0);
    int totalFare = calculateFare(distance, passenger->discountPercent);
    char fareText[32]; /* This array holds a fare string for a fixed-width line. */

    printf("\n+--------------------------------------+\n");
    printf("|%-38s|\n", "              FARE RECEIPT            ");
    printf("+--------------------------------------+\n");
    printf("| Distance       : %8.2f km%-8s |\n", distance, "");
    printf("| Passenger type : %-19s |\n", passenger->name);
    snprintf(fareText, sizeof(fareText), "PHP %d.%02d",
             regularFare / 100, regularFare % 100);
    printf("| Regular fare   : %-19s |\n", fareText);
    printf("| Discount       : %2d%%%16s |\n",
           passenger->discountPercent, "");
    snprintf(fareText, sizeof(fareText), "PHP %d.%02d",
             totalFare / 100, totalFare % 100);
    printf("| TOTAL FARE     : %-19s |\n", fareText);
    printf("+--------------------------------------+\n");
}

/* Shows fares for trips from one through ten whole kilometers. */
void showFareMatrix(void)
{
    int kilometer;
    char distanceText[16]; /* These arrays hold text for fixed-width table cells. */
    char regularFareText[32];
    char discountedFareText[32];

    printf("\n+--------------------------------------+\n");
    printf("|%-38s|\n", "          FARE MATRIX (1-10 km)");
    printf("+----------+----------------+----------+\n");
    printf("|%-10s|%-16s|%-10s|\n",
           " Distance", " Regular fare", " Discount");
    printf("+----------+----------------+----------+\n");
    for (kilometer = 1; kilometer <= 10; kilometer++) {
        int regularFare = calculateFare(kilometer, 0);
        int discountedFare = calculateFare(kilometer, DISCOUNT_PERCENT);

        snprintf(distanceText, sizeof(distanceText), " %d km", kilometer);
        snprintf(regularFareText, sizeof(regularFareText), " PHP %d.%02d",
                 regularFare / 100, regularFare % 100);
        snprintf(discountedFareText, sizeof(discountedFareText),
                 " PHP %d.%02d", discountedFare / 100, discountedFare % 100);
        printf("|%-10s|%-16s|%-10s|\n",
               distanceText, regularFareText, discountedFareText);
    }
    printf("+----------+----------------+----------+\n");
}

/* Explains which passengers receive a discount. */
void showDiscountInformation(void)
{
    printf("\n+--------------------------------------+\n");
    printf("|%-38s|\n", "          DISCOUNT INFORMATION");
    printf("+--------------------------------------+\n");
    printf("| %-36s |\n", "Students receive a 20% discount.");
    printf("| %-36s |\n", "Senior citizens receive 20% off.");
    printf("| %-36s |\n", "PWD passengers receive 20% off.");
    printf("| %-36s |\n", "Regular passengers pay full fare.");
    printf("+--------------------------------------+\n");
}

/* Runs the menu until Exit is chosen or the input stream ends. */
int main(void)
{
    int choice;
    int passengerChoice;
    double distance;

    for (;;) {
        showMenu();
        if (!readInteger("Choose an option (1-4): ", 1, 4, &choice)) {
            break;
        }

        if (choice == 1) {
            if (!readDistance(&distance)) {
                break;
            }
            printf("\nPassenger types:\n");
            printf("1. Regular\n2. Student\n3. Senior citizen\n4. PWD\n");
            if (!readInteger("Choose passenger type (1-4): ",
                             1, 4, &passengerChoice)) {
                break;
            }
            /* This pointer selects the passenger record from the array. */
            const Passenger *passenger = &PASSENGERS[passengerChoice - 1];
            showReceipt(distance, passenger);
        } else if (choice == 2) {
            showFareMatrix();
        } else if (choice == 3) {
            showDiscountInformation();
        } else {
            break;
        }
    }

    printf("Thank you for using the fare calculator.\n");
    return 0;
}
