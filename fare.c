/*
 * Davao City Jeepney Fare Calculator
 * Traditional jeepney routes between Southern and Central Davao.
 *
 * The passenger picks a route, a boarding stop and a drop-off stop.
 * The fare is computed from the distance actually ridden.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BASE_FARE_CENTAVOS 1400   /* Minimum fare for the first 4 km. */
#define BASE_DISTANCE_KM 4
#define PER_KM_CENTAVOS 200       /* Fare for each succeeding km. */
#define DISCOUNT_PERCENT 20       /* Student, senior citizen and PWD. */
#define ROUNDING_CENTAVOS 25      /* Fares are rounded up to the next 25 centavos. */
#define BOX_INNER 51              /* Width of every boxed screen. */
#define MAX_STOPS 12
#define PASSENGER_COUNT 4

/* A passenger keeps a name string and the discount they receive. */
typedef struct {
    char name[24]; /* This character array stores the passenger type name. */
    int discountPercent;
} Passenger;

/* A stop keeps its name and its distance from the start of the route. */
typedef struct {
    char name[32];  /* This character array stores the stop name. */
    int kmTenths;   /* Distance from the first stop, in tenths of a km (7.4 km = 74). */
} Stop;

/* A route keeps its names and an array of stops in riding order. */
typedef struct {
    char name[24];
    char direction[24];
    int stopCount;
    Stop stops[MAX_STOPS]; /* This array lists the stops of the route in order. */
} Route;

/* This array lists the four passenger types used by the program. */
const Passenger PASSENGERS[PASSENGER_COUNT] = {
    {"Regular", 0},
    {"Student", DISCOUNT_PERCENT},
    {"Senior citizen", DISCOUNT_PERCENT},
    {"PWD", DISCOUNT_PERCENT}
};

/* This array lists the six routes. Distances are in tenths of a km. */
const Route ROUTES[] = {
    {"Toril - Roxas", "Southern to Central", 10, {
        {"Toril", 0},
        {"Ulas", 74},
        {"Bangkal", 90},
        {"Matina Crossing", 109},
        {"SM City Davao / Ecoland", 139},
        {"Bolton Bridge", 147},
        {"Felcris Centrale", 156},
        {"Quezon Boulevard", 170},
        {"Claveria / C.M. Recto Avenue", 203},
        {"Roxas Avenue", 206}
    }},
    {"Roxas - Toril", "Central to Southern", 9, {
        {"Roxas Avenue", 0},
        {"Ponciano (C. Bangoy) Street", 10},
        {"Elpidio Quirino Avenue", 23},
        {"Bankerohan (Quirino Extension)", 38},
        {"Generoso (Bankerohan) Bridge", 42},
        {"Matina Crossing", 63},
        {"Bangkal", 82},
        {"Ulas", 98},
        {"Toril", 173}
    }},
    {"Mintal - Roxas", "Southern to Central", 10, {
        {"Mintal", 0},
        {"Catalunan Pequeno", 48},
        {"Ulas", 74},
        {"Bangkal", 90},
        {"Matina Crossing", 109},
        {"SM City Davao / Ecoland", 139},
        {"Bolton Bridge", 147},
        {"Felcris Centrale", 156},
        {"Quezon Boulevard", 170},
        {"Roxas Avenue", 188}
    }},
    {"Roxas - Mintal", "Central to Southern", 10, {
        {"Roxas Avenue", 0},
        {"Ponciano Street", 10},
        {"Quirino Avenue", 23},
        {"Quirino Extension / Bankerohan", 38},
        {"Bankerohan Bridge", 42},
        {"Matina Crossing", 63},
        {"Bangkal", 82},
        {"Ulas", 98},
        {"Catalunan Pequeno", 124},
        {"Mintal", 172}
    }},
    {"Toril - Ecoland", "Southern to Central", 5, {
        {"Toril", 0},
        {"Ulas", 76},
        {"Bangkal", 79},
        {"Matina Crossing", 107},
        {"SM City Davao / Ecoland", 149},
    }},
    {"Ecoland - Toril", "Central to Southern", 5, {
        {"SM City Davao / Ecoland", 0},
        {"Matina Crossing", 37},
        {"Bangkal", 82},
        {"Ulas", 98},
        {"Toril", 109},
    }}
};

#define ROUTE_COUNT ((int)(sizeof ROUTES / sizeof ROUTES[0]))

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

/* Rounds centavos up to the next 25 centavos (11.20 becomes 11.25). */
int roundFare(int centavos)
{
    return ((centavos + ROUNDING_CENTAVOS - 1) / ROUNDING_CENTAVOS)
           * ROUNDING_CENTAVOS;
}

/* Calculates a fare from the exact distance, given in tenths of a km. */
int calculateFare(int distanceTenths, int discountPercent)
{
    int fare = BASE_FARE_CENTAVOS;
    int discountedFare;

    if (distanceTenths > BASE_DISTANCE_KM * 10) {
        /* Every tenth of a km beyond the first 4 km costs 20 centavos. */
        fare += (distanceTenths - BASE_DISTANCE_KM * 10)
                * (PER_KM_CENTAVOS / 10);
    }
    discountedFare = fare * (100 - discountPercent) / 100;
    return roundFare(discountedFare);
}

/* Writes an amount in pesos into text from a value stored as centavos. */
void formatPesos(char text[], int size, int centavos)
{
    snprintf(text, size, "PHP %d.%02d", centavos / 100, centavos % 100);
}

/* Prints a number of dashes. */
void printDashes(int count)
{
    int i;

    for (i = 0; i < count; i++) {
        putchar('-');
    }
}

/* Prints the top, middle or bottom border of a boxed screen. */
void printRule(void)
{
    putchar('+');
    printDashes(BOX_INNER);
    printf("+\n");
}

/* Prints a title centered inside a boxed screen. */
void printCentered(const char text[])
{
    int length = (int)strlen(text);
    int left = (BOX_INNER - length) / 2;
    int right = BOX_INNER - length - left;

    printf("|%*s%s%*s|\n", left, "", text, right, "");
}

/* Prints one line of text inside a boxed screen. */
void printLine(const char text[])
{
    printf("| %-49s |\n", text);
}

/* Prints one labeled row of the receipt. */
void printRow(const char label[], const char value[])
{
    printf("| %-14s : %-32s |\n", label, value);
}

/* Prints a border for the fare matrix table. */
void printMatrixRule(void)
{
    putchar('+');
    printDashes(13);
    putchar('+');
    printDashes(18);
    putchar('+');
    printDashes(18);
    printf("+\n");
}

/* Shows the repeating menu and its five available choices. */
void showMenu(void)
{
    printf("\n");
    printRule();
    printCentered("DAVAO JEEPNEY FARE CALCULATOR");
    printRule();
    printLine("1. Compute a fare");
    printLine("2. View routes and stops");
    printLine("3. Fare matrix (1-10 km)");
    printLine("4. Discount information");
    printLine("5. Exit");
    printRule();
}

/* Lists the routes with numbers so the passenger can choose one. */
void listRoutes(void)
{
    int i;

    printf("\nRoutes:\n");
    for (i = 0; i < ROUTE_COUNT; i++) {
        printf("%d. %s (%s)\n", i + 1, ROUTES[i].name, ROUTES[i].direction);
    }
}

/* Lists the stops of a route from one stop number to another. */
void listStops(const Route *route, int firstNumber, int lastNumber)
{
    int number;

    for (number = firstNumber; number <= lastNumber; number++) {
        printf("%2d. %s\n", number, route->stops[number - 1].name);
    }
}

/* Shows every route with its stops and their distances from the start. */
void showRoutes(void)
{
    int i;
    int s;
    char title[64]; /* This array holds a title for a fixed-width line. */
    char stopLine[64];

    for (i = 0; i < ROUTE_COUNT; i++) {
        snprintf(title, sizeof(title), "%s (%s)",
                 ROUTES[i].name, ROUTES[i].direction);
        printf("\n");
        printRule();
        printCentered(title);
        printRule();
        for (s = 0; s < ROUTES[i].stopCount; s++) {
            const Stop *stop = &ROUTES[i].stops[s];

            snprintf(stopLine, sizeof(stopLine), "%2d. %-31s %3d.%d km",
                     s + 1, stop->name, stop->kmTenths / 10,
                     stop->kmTenths % 10);
            printLine(stopLine);
        }
        printRule();
    }
}

/* Prints a boxed receipt using pointers to the route and the passenger. */
void showReceipt(const Route *route, int boardIndex, int dropIndex,
                 const Passenger *passenger)
{
    int distanceTenths = route->stops[dropIndex].kmTenths
                       - route->stops[boardIndex].kmTenths;
    int regularFare = calculateFare(distanceTenths, 0);
    int totalFare = calculateFare(distanceTenths, passenger->discountPercent);
    char text[48]; /* This array holds a value for a fixed-width line. */

    printf("\n");
    printRule();
    printCentered("FARE RECEIPT");
    printRule();
    printRow("Route", route->name);
    printRow("Direction", route->direction);
    printRow("Boarding stop", route->stops[boardIndex].name);
    printRow("Drop-off stop", route->stops[dropIndex].name);
    snprintf(text, sizeof(text), "%d.%d km",
             distanceTenths / 10, distanceTenths % 10);
    printRow("Distance", text);
    printRow("Passenger type", passenger->name);
    formatPesos(text, sizeof(text), regularFare);
    printRow("Regular fare", text);
    snprintf(text, sizeof(text), "%d%%", passenger->discountPercent);
    printRow("Discount", text);
    formatPesos(text, sizeof(text), totalFare);
    printRow("TOTAL FARE", text);
    printRule();
}

/* Shows fares for trips from one through ten whole kilometers. */
void showFareMatrix(void)
{
    int kilometer;
    char distanceText[16]; /* These arrays hold text for fixed-width table cells. */
    char regularFareText[32];
    char discountedFareText[32];

    printf("\n");
    printRule();
    printCentered("FARE MATRIX (1-10 km)");
    printMatrixRule();
    printf("|%-13s|%-18s|%-18s|\n",
           " Distance", " Regular fare", " Discounted");
    printMatrixRule();
    for (kilometer = 1; kilometer <= 10; kilometer++) {
        int regularFare = calculateFare(kilometer * 10, 0);
        int discountedFare = calculateFare(kilometer * 10, DISCOUNT_PERCENT);
        char fareText[24];

        snprintf(distanceText, sizeof(distanceText), " %d km", kilometer);
        formatPesos(fareText, sizeof(fareText), regularFare);
        snprintf(regularFareText, sizeof(regularFareText), " %s", fareText);
        formatPesos(fareText, sizeof(fareText), discountedFare);
        snprintf(discountedFareText, sizeof(discountedFareText), " %s",
                 fareText);
        printf("|%-13s|%-18s|%-18s|\n",
               distanceText, regularFareText, discountedFareText);
    }
    printMatrixRule();
}

/* Explains which passengers receive a discount. */
void showDiscountInformation(void)
{
    char text[64];

    printf("\n");
    printRule();
    printCentered("DISCOUNT INFORMATION");
    printRule();
    snprintf(text, sizeof(text), "Students receive a %d%% discount.",
             DISCOUNT_PERCENT);
    printLine(text);
    snprintf(text, sizeof(text), "Senior citizens receive %d%% off.",
             DISCOUNT_PERCENT);
    printLine(text);
    snprintf(text, sizeof(text), "PWD passengers receive %d%% off.",
             DISCOUNT_PERCENT);
    printLine(text);
    printLine("Regular passengers pay full fare.");
    printLine("Fares are rounded up to the next 25 centavos.");
    printRule();
}

/* Runs the menu until Exit is chosen or the input stream ends. */
int main(void)
{
    int choice;
    int routeChoice;
    int boardNumber;
    int dropNumber;
    int passengerChoice;
    int i;
    const Route *route;
    const Passenger *passenger;

    for (;;) {
        showMenu();
        if (!readInteger("Choose an option (1-5): ", 1, 5, &choice)) {
            break;
        }

        if (choice == 1) {
            listRoutes();
            if (!readInteger("Choose a route: ", 1, ROUTE_COUNT,
                             &routeChoice)) {
                break;
            }
            /* This pointer selects the route record from the array. */
            route = &ROUTES[routeChoice - 1];

            printf("\nBoarding stops on %s:\n", route->name);
            listStops(route, 1, route->stopCount - 1);
            if (!readInteger("Enter boarding stop number: ", 1,
                             route->stopCount - 1, &boardNumber)) {
                break;
            }

            printf("\nDrop-off stops after %s:\n",
                   route->stops[boardNumber - 1].name);
            listStops(route, boardNumber + 1, route->stopCount);
            if (!readInteger("Enter drop-off stop number: ", boardNumber + 1,
                             route->stopCount, &dropNumber)) {
                break;
            }

            printf("\nPassenger types:\n");
            for (i = 0; i < PASSENGER_COUNT; i++) {
                printf("%d. %s\n", i + 1, PASSENGERS[i].name);
            }
            if (!readInteger("Choose passenger type (1-4): ",
                             1, PASSENGER_COUNT, &passengerChoice)) {
                break;
            }
            /* This pointer selects the passenger record from the array. */
            passenger = &PASSENGERS[passengerChoice - 1];

            showReceipt(route, boardNumber - 1, dropNumber - 1, passenger);
        } else if (choice == 2) {
            showRoutes();
        } else if (choice == 3) {
            showFareMatrix();
        } else if (choice == 4) {
            showDiscountInformation();
        } else {
            break;
        }
    }

    printf("Thank you for using the fare calculator.\n");
    return 0;
}
