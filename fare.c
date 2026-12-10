/*
 * Davao City Jeepney Fare Calculator
 * Route guide and fare calculator for selected Davao City jeepney corridors.
 *
 * The passenger selects a route, boarding stop, drop-off stop, and
 * passenger type. The fare is based on the distance actually travelled.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BASE_FARE_CENTAVOS 1400
#define BASE_DISTANCE_KM 4
#define PER_KM_CENTAVOS 200
#define DISCOUNT_PERCENT 20
#define ROUNDING_CENTAVOS 25
#define BOX_INNER 51
#define MAX_STOPS 12
#define PASSENGER_COUNT 4

typedef struct {
    char name[24];
    int discountPercent;
} Passenger;

typedef struct {
    char name[48];
    int kmTenths;
} Stop;

typedef struct {
    char name[32];
    char category[32];
    char direction[32];
    int stopCount;
    Stop stops[MAX_STOPS];
} Route;

const Passenger PASSENGERS[PASSENGER_COUNT] = {
    {"Regular", 0},
    {"Student", DISCOUNT_PERCENT},
    {"Senior citizen", DISCOUNT_PERCENT},
    {"PWD", DISCOUNT_PERCENT}
};

/*
 * Distances are cumulative distances from the first stop, stored in tenths
 * of a kilometer. Each direction has its own stop sequence and distances.
 */
const Route ROUTES[] = {
    /* 1. Southern <-> Central Davao */
    {"Toril - Roxas", "Southern-Central", "Southern to Central", 10, {
        {"Toril", 0}, {"Ulas", 74}, {"Bangkal", 90},
        {"Matina Crossing", 109}, {"SM City Davao / Ecoland", 139},
        {"Bolton Bridge", 147}, {"Felcris Centrale", 156},
        {"Quezon Boulevard", 170}, {"Claveria / C.M. Recto Avenue", 203},
        {"Roxas Avenue", 206}
    }},
    {"Roxas - Toril", "Southern-Central", "Central to Southern", 9, {
        {"Roxas Avenue", 0}, {"Ponciano (C. Bangoy) Street", 10},
        {"Elpidio Quirino Avenue", 23},
        {"Bankerohan (Quirino Extension)", 38},
        {"Generoso (Bankerohan) Bridge", 42}, {"Matina Crossing", 63},
        {"Bangkal", 82}, {"Ulas", 98}, {"Toril", 173}
    }},
    {"Mintal - Roxas", "Southern-Central", "Southern to Central", 10, {
        {"Mintal", 0}, {"Catalunan Pequeno", 48}, {"Ulas", 74},
        {"Bangkal", 90}, {"Matina Crossing", 109},
        {"SM City Davao / Ecoland", 139}, {"Bolton Bridge", 147},
        {"Felcris Centrale", 156}, {"Quezon Boulevard", 170},
        {"Roxas Avenue", 188}
    }},
    {"Roxas - Mintal", "Southern-Central", "Central to Southern", 10, {
        {"Roxas Avenue", 0}, {"Ponciano (C. Bangoy) Street", 10},
        {"Elpidio Quirino Avenue", 23},
        {"Quirino Extension / Bankerohan", 38},
        {"Bankerohan Bridge", 42}, {"Matina Crossing", 63},
        {"Bangkal", 82}, {"Ulas", 98}, {"Catalunan Pequeno", 124},
        {"Mintal", 172}
    }},
    {"Toril - Ecoland", "Southern-Central", "Southern to Central", 5, {
        {"Toril", 0}, {"Ulas", 76}, {"Bangkal", 79},
        {"Matina Crossing", 107}, {"SM City Davao / Ecoland", 149}
    }},
    {"Ecoland - Toril", "Southern-Central", "Central to Southern", 5, {
        {"SM City Davao / Ecoland", 0}, {"Matina Crossing", 37},
        {"Bangkal", 82}, {"Ulas", 98}, {"Toril", 190}
    }},
    {"Matina Crossing - Agdao", "Southern-Central", "Southern to Central", 6, {
        {"Matina Crossing", 0}, {"MacArthur Highway", 5},
        {"Pichon Street / Magallanes", 46},
        {"Claveria / C.M. Recto Avenue", 54},
        {"R. Magsaysay Avenue", 67}, {"Agdao Public Market", 83}
    }},
    {"Agdao - Matina Crossing", "Southern-Central", "Central to Southern", 6, {
        {"Agdao Public Market", 0}, {"R. Magsaysay Avenue", 18},
        {"San Pedro Street", 30}, {"Quezon Boulevard", 39},
        {"Pichon Street / Magallanes", 43}, {"Matina Crossing", 97}
    }},

    /* 2. Central <-> Northern Davao */
    {"Claveria - Sasa", "Central-Northern", "Central to Northern", 11, {
        {"Claveria (C.M. Recto Avenue)", 0}, {"J.P. Laurel Avenue", 12},
        {"Bajada", 21}, {"Gaisano Mall of Davao (G-Mall Bajada)", 26},
        {"Abreeza Mall", 39}, {"SSS Bajada (J.P. Laurel Avenue)", 45},
        {"Robinsons Cybergate / DCWD area", 51}, {"SM Lanang", 68},
        {"Damosa (Lanang)", 76},
        {"Pampanga / Crossing Airport (Maharlika Highway)", 98},
        {"Sasa", 153}
    }},
    {"Sasa - Claveria", "Central-Northern", "Northern to Central", 9, {
        {"Sasa", 0}, {"Azuela Cove area", 42}, {"R. Castillo Street", 58},
        {"Agdao Flyover", 74}, {"Leon Garcia Street", 81},
        {"Magsaysay Park", 85}, {"Quezon Boulevard", 105},
        {"Rizal Street", 128}, {"Claveria (C.M. Recto Avenue)", 135}
    }},
    {"Buhangin - Bankerohan", "Central-Northern", "Northern to Central", 9, {
        {"Buhangin", 0}, {"Buhangin Road", 12}, {"Dacudao Avenue", 31},
        {"Vinzon Street / Cabaguio Avenue", 38},
        {"Agdao Flyover / Leon Garcia Street", 52},
        {"F. Bangoy Street / Lapu-Lapu Street", 61},
        {"Gempesaw Street / Sta. Ana Avenue", 69},
        {"R. Magsaysay Avenue", 75}, {"Bankerohan", 95}
    }},
    {"Bankerohan - Buhangin", "Central-Northern", "Central to Northern", 9, {
        {"Bankerohan", 0}, {"R. Magsaysay Avenue", 23},
        {"Sta. Ana Avenue / Gempesaw Street", 29},
        {"F. Bangoy Street / Lapu-Lapu Street", 37},
        {"Leon Garcia Street / Agdao Flyover", 46},
        {"Cabaguio Avenue / Vinzon Street", 60},
        {"Dacudao Avenue", 67}, {"Buhangin Road", 86},
        {"Buhangin", 98}
    }},
    {"Panacan - Claveria", "Central-Northern", "Northern to Central", 9, {
        {"Panacan", 0}, {"Sasa", 35}, {"J.P. Laurel Avenue", 96},
        {"Cabaguio Avenue", 111},
        {"Agdao Flyover / Leon Garcia Street", 134},
        {"Leon Garcia Street", 145},
        {"Guerrero Street / Aurora Quezon Street", 157},
        {"Roxas Avenue", 174}, {"Claveria / C.M. Recto Avenue", 186}
    }},
    {"Claveria - Panacan", "Central-Northern", "Central to Northern", 9, {
        {"Claveria / C.M. Recto Avenue", 0}, {"Roxas Avenue", 12},
        {"Aurora Quezon Street / Guerrero Street", 29},
        {"R. Magsaysay Avenue", 41},
        {"Leon Garcia Street / Agdao Flyover", 52},
        {"Cabaguio Avenue", 75}, {"J.P. Laurel Avenue", 90},
        {"Sasa", 151}, {"Panacan", 189}
    }},

    /* 3. Western <-> Central Davao */
    {"Calinan - Roxas", "Western-Central", "Western to Central", 12, {
        {"Calinan", 0}, {"Tugbok", 78}, {"Mintal", 132},
        {"Catalunan Pequeno", 180}, {"Ulas", 206}, {"Bangkal", 222},
        {"Matina Crossing", 250},
        {"Quimpo Boulevard / SM City Davao Ecoland", 288},
        {"Bolton Bridge", 316}, {"Felcris Centrale", 323},
        {"Quezon Boulevard", 348}, {"Roxas Avenue", 377}
    }},
    {"Roxas - Calinan", "Western-Central", "Central to Western", 12, {
        {"Roxas Avenue", 0}, {"Ponciano / C. Bangoy Street", 10},
        {"Quirino Avenue", 23}, {"Quirino Extension / Bankerohan", 38},
        {"Bankerohan Bridge", 42}, {"Matina Crossing", 83},
        {"Bangkal", 111}, {"Ulas", 127}, {"Catalunan Pequeno", 153},
        {"Mintal", 201}, {"Tugbok", 255}, {"Calinan", 385}
    }},

    /* 4. Eastern <-> Central Davao */
    {"Bankerohan - Agdao", "Eastern-Central", "Central to Eastern", 10, {
        {"Bankerohan", 0}, {"Magallanes Street (Pichon Street)", 8},
        {"Ramon Magsaysay Avenue", 22}, {"J.P. Laurel Avenue", 31},
        {"Guzman Street", 40}, {"F. Bangoy Street", 46},
        {"Monteverde Street", 53}, {"Sobrecarey Street", 59},
        {"Leon Garcia Street", 64}, {"Agdao Public Market", 71}
    }},
    {"Agdao - Bankerohan", "Eastern-Central", "Eastern to Central", 6, {
        {"Agdao Public Market", 0}, {"Leon Garcia Street", 8},
        {"Aurora Quezon Street", 25}, {"Quezon Boulevard", 34},
        {"San Pedro Street", 41}, {"Bankerohan", 52}
    }},
    {"Maa - Bankerohan", "Eastern-Central", "Eastern to Central", 5, {
        {"Maa Crossing", 0}, {"Maa Road", 25},
        {"S&R / NCCC Mall Maa", 55}, {"Bankerohan Bridge", 71},
        {"Bankerohan", 78}
    }},
    {"Bankerohan - Maa", "Eastern-Central", "Central to Eastern", 5, {
        {"Bankerohan", 0}, {"Bankerohan Bridge", 7},
        {"S&R / NCCC Mall Maa", 17}, {"Maa Road", 30},
        {"Maa Crossing", 44}
    }},
    {"Maa - Agdao", "Eastern-Central", "Eastern to Central", 8, {
        {"Maa Crossing / Magtuod", 0}, {"S&R / NCCC Mall Maa", 18},
        {"Quirino Avenue", 34}, {"Pichon Street / Magallanes", 42},
        {"Claveria / C.M. Recto Avenue", 51},
        {"R. Magsaysay Avenue", 62},
        {"Sta. Ana Avenue / Lapu-Lapu Street", 72},
        {"Agdao Flyover / Agdao Market", 83}
    }},
    {"Agdao - Maa", "Eastern-Central", "Central to Eastern", 10, {
        {"Agdao Market / Agdao Flyover", 0},
        {"Lapu-Lapu Street / Sta. Ana Avenue", 11},
        {"R. Magsaysay Avenue", 21}, {"Ponciano / Bangoy Street", 30},
        {"Rizal Street", 34}, {"Pelayo Street", 38},
        {"San Pedro Street", 41}, {"Quirino Avenue", 49},
        {"NCCC Mall Maa / S&R", 66}, {"Maa Crossing / Magtuod", 85}
    }},
    {"Matina Pangi - Roxas", "Eastern-Central", "Eastern to Central", 10, {
        {"Matina Pangi", 0}, {"CenterPoint Plaza", 25},
        {"Matina Crossing / MacArthur Highway", 31},
        {"Bankerohan", 67},
        {"Quirino Avenue / Gaisano Mall Bajada", 92},
        {"Sta. Ana Avenue / Guerrero Street", 111},
        {"R. Magsaysay Avenue / Uyanguren", 115},
        {"Magsaysay Park", 118},
        {"Quezon Boulevard / San Pedro Street", 138},
        {"Roxas Avenue", 149}
    }},
    {"Roxas - Matina Pangi", "Eastern-Central", "Central to Eastern", 8, {
        {"Roxas Avenue", 0},
        {"San Pedro Street / Quezon Boulevard", 11},
        {"Magsaysay Park", 29},
        {"Sta. Ana Avenue / Gaisano Mall Bajada", 55},
        {"Quirino Avenue", 80},
        {"McArthur Highway / Matina Crossing", 116},
        {"CenterPoint Plaza", 122}, {"Matina Pangi", 147}
    }},

    /* 5. Northern <-> Southern Davao */
    {"Panacan - SM City Davao", "Northern-Southern", "Northern to Southern", 12, {
        {"Panacan", 0}, {"Sasa / Sasa Wharf", 38}, {"SM Lanang", 89},
        {"Damosa / Lanang", 95}, {"Robinsons Cybergate / DCWD", 105},
        {"Abreeza Mall", 116}, {"Victoria Plaza", 121},
        {"Gaisano Mall Bajada", 134}, {"Acacia / Ponciano Street", 145},
        {"Roxas Avenue / Claveria", 156}, {"Quezon Boulevard", 165},
        {"SM City Davao / Ecoland", 248}
    }},
    {"SM City Davao - Panacan", "Northern-Southern", "Southern to Northern", 12, {
        {"SM City Davao / Ecoland", 0}, {"Quezon Boulevard", 61},
        {"Claveria / C.M. Recto Avenue", 73}, {"Ponciano Street", 81},
        {"Gaisano Mall Bajada", 96}, {"Victoria Plaza", 109},
        {"Abreeza Mall", 114}, {"Robinsons Cybergate / DCWD", 125},
        {"Damosa / Lanang", 135}, {"SM Lanang", 141},
        {"Sasa Wharf / Sasa Pier", 192}, {"Panacan", 230}
    }}
};

#define ROUTE_COUNT ((int)(sizeof ROUTES / sizeof ROUTES[0]))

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

int readInteger(const char prompt[], int minimum, int maximum, int *answer)
{
    char line[128];
    int status;
    long value;
    char *end;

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

int roundFare(int centavos)
{
    return ((centavos + ROUNDING_CENTAVOS - 1) / ROUNDING_CENTAVOS)
           * ROUNDING_CENTAVOS;
}

int calculateFare(int distanceTenths, int discountPercent)
{
    int fare = BASE_FARE_CENTAVOS;
    int discountedFare;

    if (distanceTenths > BASE_DISTANCE_KM * 10) {
        fare += (distanceTenths - BASE_DISTANCE_KM * 10)
                * (PER_KM_CENTAVOS / 10);
    }
    discountedFare = fare * (100 - discountPercent) / 100;
    return roundFare(discountedFare);
}

void formatPesos(char text[], int size, int centavos)
{
    snprintf(text, size, "PHP %d.%02d", centavos / 100, centavos % 100);
}

void printDashes(int count)
{
    int i;
    for (i = 0; i < count; i++) {
        putchar('-');
    }
}

void printRule(void)
{
    putchar('+');
    printDashes(BOX_INNER);
    printf("+\n");
}

void printCentered(const char text[])
{
    int length = (int)strlen(text);
    int left = (BOX_INNER - length) / 2;
    int right = BOX_INNER - length - left;

    if (left < 0) {
        printf("| %s |\n", text);
    } else {
        printf("|%*s%s%*s|\n", left, "", text, right, "");
    }
}

void printLine(const char text[])
{
    printf("| %-49.49s |\n", text);
}

void printRow(const char label[], const char value[])
{
    printf("| %-14.14s : %-32.32s |\n", label, value);
}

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

void listRoutes(void)
{
    int i;

    printf("\nAVAILABLE ROUTES:\n");
    for (i = 0; i < ROUTE_COUNT; i++) {
        printf("%2d. %-29s | %s | %s\n", i + 1, ROUTES[i].name,
               ROUTES[i].category, ROUTES[i].direction);
    }
}

void listStops(const Route *route, int firstNumber, int lastNumber)
{
    int number;

    for (number = firstNumber; number <= lastNumber; number++) {
        const Stop *stop = &route->stops[number - 1];
        printf("%2d. %-43s %3d.%d km\n", number, stop->name,
               stop->kmTenths / 10, stop->kmTenths % 10);
    }
}

void showRoutes(void)
{
    int i;
    int s;

    for (i = 0; i < ROUTE_COUNT; i++) {
        printf("\n");
        printRule();
        printCentered(ROUTES[i].name);
        printLine(ROUTES[i].category);
        printLine(ROUTES[i].direction);
        printRule();

        for (s = 0; s < ROUTES[i].stopCount; s++) {
            const Stop *stop = &ROUTES[i].stops[s];
            char stopLine[96];

            snprintf(stopLine, sizeof(stopLine), "%2d. %-35.35s %3d.%d km",
                     s + 1, stop->name, stop->kmTenths / 10,
                     stop->kmTenths % 10);
            printLine(stopLine);
        }
        printRule();
    }
}

void showReceipt(const Route *route, int boardIndex, int dropIndex,
                 const Passenger *passenger)
{
    int distanceTenths = route->stops[dropIndex].kmTenths
                       - route->stops[boardIndex].kmTenths;
    int regularFare = calculateFare(distanceTenths, 0);
    int totalFare = calculateFare(distanceTenths, passenger->discountPercent);
    char text[48];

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

void showFareMatrix(void)
{
    int kilometer;
    char distanceText[16];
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
