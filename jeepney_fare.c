

#include <stdio.h>
#include <stdlib.h>     /* exit, atoi */
#include <string.h>     /* strlen, strcmp */
#include <ctype.h>      /* isdigit, isspace */


#define BASE_FARE_CENTAVOS      1400   /* PHP 14.00 covers the first 4 km   */
#define BASE_DISTANCE_KM        4      /* kilometers covered by base fare   */
#define PER_KM_CENTAVOS         200    /* PHP 2.00 per succeeding kilometer */
#define DISCOUNT_PERCENT        20     /* student / senior / PWD discount   */


#define ROUNDING_STEP_CENTAVOS  100    /* fares rounded to nearest PHP 1.00 */


#define POLICY_ROUND_UP         1      /* 7.1 km is charged as 8 km   */
#define POLICY_ROUND_NEAREST    2      /* 7.4 km is charged as 7 km   */
#define DEFAULT_PARTIAL_KM_POLICY  POLICY_ROUND_UP


#define INPUT_SIZE       64     /* longest line we store from the keyboard */
#define BOX_TEXT_WIDTH   52     /* characters of text inside each box line */
#define MAX_NAME_LENGTH  40     /* longest stop / route name               */
#define MAX_ROUTE_STOPS  12     /* most stops one route direction can hold */



enum PassengerType {
    PASSENGER_REGULAR,
    PASSENGER_STUDENT,
    PASSENGER_SENIOR,
    PASSENGER_PWD
};

static const char passengerNames[4][20] = {
    "Regular",
    "Student",
    "Senior citizen",
    "PWD"
};


enum StopType {
    STOP_TERMINAL,
    STOP_LANDMARK,
    STOP_ROAD
};


struct Stop {
    char name[MAX_NAME_LENGTH];
    enum StopType type;
};


struct RouteStop {
    int stopIndex;      /* position of the stop in the stops[] array */
    int meters;         /* distance from the start of this route     */
};

struct Route {
    char routeName[MAX_NAME_LENGTH];     /* example: Toril-Roxas        */
    char direction[MAX_NAME_LENGTH];     /* example: Toril to Roxas...  */
    int stopCount;                       /* how many stops are filled in */
    struct RouteStop stops[MAX_ROUTE_STOPS];
};

struct FareResult {
    int routeIndex;             /* which route in routes[]                 */
    int originPos;              /* boarding position inside that route    */
    int destinationPos;         /* destination position inside that route */
    enum PassengerType passenger;
    int distanceMeters;
    int billedKm;
    int regularFare;            /* centavos */
    int finalFare;              /* centavos */
};

enum TripCheck {
    TRIP_OK,
    TRIP_SAME_STOP,
    TRIP_WRONG_DIRECTION
};

#define STOP_COUNT   41
#define ROUTE_COUNT  8


static const struct Stop stops[STOP_COUNT] = {
    /*  0 */ {"Toril", STOP_TERMINAL},
    /*  1 */ {"Mintal", STOP_TERMINAL},
    /*  2 */ {"Roxas Avenue", STOP_TERMINAL},
    /*  3 */ {"Claveria", STOP_TERMINAL},
    /*  4 */ {"Sasa", STOP_TERMINAL},
    /*  5 */ {"Bankerohan", STOP_TERMINAL},
    /*  6 */ {"Agdao Public Market", STOP_TERMINAL},
    /*  7 */ {"Ulas", STOP_LANDMARK},
    /*  8 */ {"Bangkal", STOP_LANDMARK},
    /*  9 */ {"Matina Crossing", STOP_LANDMARK},
    /* 10 */ {"SM City Davao (Ecoland)", STOP_LANDMARK},
    /* 11 */ {"Bolton Bridge", STOP_LANDMARK},
    /* 12 */ {"Felcris Centrale", STOP_LANDMARK},
    /* 13 */ {"Generoso Bridge", STOP_LANDMARK},
    /* 14 */ {"Catalunan Pequeno", STOP_LANDMARK},
    /* 15 */ {"Bajada", STOP_LANDMARK},
    /* 16 */ {"Gaisano Mall of Davao (Bajada)", STOP_LANDMARK},
    /* 17 */ {"Abreeza Mall", STOP_LANDMARK},
    /* 18 */ {"SSS Bajada", STOP_LANDMARK},
    /* 19 */ {"Robinsons Cybergate (DCWD area)", STOP_LANDMARK},
    /* 20 */ {"SM Lanang", STOP_LANDMARK},
    /* 21 */ {"Damosa (Lanang)", STOP_LANDMARK},
    /* 22 */ {"Crossing Airport", STOP_LANDMARK},
    /* 23 */ {"Azuela Cove area", STOP_LANDMARK},
    /* 24 */ {"Agdao Flyover", STOP_LANDMARK},
    /* 25 */ {"Magsaysay Park", STOP_LANDMARK},
    /* 26 */ {"Ponciano Street (C. Bangoy)", STOP_ROAD},
    /* 27 */ {"Quirino Avenue", STOP_ROAD},
    /* 28 */ {"Quezon Boulevard", STOP_ROAD},
    /* 29 */ {"J.P. Laurel Avenue", STOP_ROAD},
    /* 30 */ {"R. Castillo Street", STOP_ROAD},
    /* 31 */ {"Leon Garcia Street", STOP_ROAD},
    /* 32 */ {"Rizal Street", STOP_ROAD},
    /* 33 */ {"Magallanes Street (Pichon)", STOP_ROAD},
    /* 34 */ {"Ramon Magsaysay Avenue", STOP_ROAD},
    /* 35 */ {"Guzman Street", STOP_ROAD},
    /* 36 */ {"Sobrecary Street", STOP_ROAD},
    /* 37 */ {"Monteverde Street", STOP_ROAD},
    /* 38 */ {"F. Bangoy Street", STOP_ROAD},
    /* 39 */ {"Aurora Quezon Street", STOP_ROAD},
    /* 40 */ {"San Pedro Street", STOP_ROAD},
};

static const struct Route routes[ROUTE_COUNT] = {
    {   /* route 1 */
        "Toril-Roxas", "Toril to Roxas Avenue", 10,
        {
            { 0,      0},   /* Toril */
            { 7,   7400},   /* Ulas */
            { 8,   9000},   /* Bangkal */
            { 9,  10900},   /* Matina Crossing */
            {10,  13900},   /* SM City Davao (Ecoland) */
            {11,  14700},   /* Bolton Bridge */
            {12,  15600},   /* Felcris Centrale */
            {28,  17000},   /* Quezon Boulevard */
            { 3,  20300},   /* Claveria */
            { 2,  20600},   /* Roxas Avenue */
        }
    },
    {   /* route 2 */
        "Toril-Roxas", "Roxas Avenue to Toril", 9,
        {
            { 2,      0},   /* Roxas Avenue */
            {26,   1000},   /* Ponciano Street (C. Bangoy) */
            {27,   2300},   /* Quirino Avenue */
            { 5,   3800},   /* Bankerohan */
            {13,   4200},   /* Generoso Bridge */
            { 9,   6300},   /* Matina Crossing */
            { 8,   8200},   /* Bangkal */
            { 7,   9800},   /* Ulas */
            { 0,  17300},   /* Toril */
        }
    },
    {   /* route 3 */
        "Mintal-Roxas", "Mintal to Roxas Avenue", 10,
        {
            { 1,      0},   /* Mintal */
            {14,   4800},   /* Catalunan Pequeno */
            { 7,   7400},   /* Ulas */
            { 8,   9000},   /* Bangkal */
            { 9,  10900},   /* Matina Crossing */
            {10,  13900},   /* SM City Davao (Ecoland) */
            {11,  14700},   /* Bolton Bridge */
            {12,  15600},   /* Felcris Centrale */
            {28,  17000},   /* Quezon Boulevard */
            { 2,  18800},   /* Roxas Avenue */
        }
    },
    {   /* route 4 */
        "Mintal-Roxas", "Roxas Avenue to Mintal", 10,
        {
            { 2,      0},   /* Roxas Avenue */
            {26,   1000},   /* Ponciano Street (C. Bangoy) */
            {27,   2300},   /* Quirino Avenue */
            { 5,   3800},   /* Bankerohan */
            {13,   4200},   /* Generoso Bridge */
            { 9,   6300},   /* Matina Crossing */
            { 8,   8200},   /* Bangkal */
            { 7,   9800},   /* Ulas */
            {14,  12400},   /* Catalunan Pequeno */
            { 1,  17200},   /* Mintal */
        }
    },
    {   /* route 5 */
        "Sasa via J.P. Laurel", "Claveria to Sasa", 11,
        {
            { 3,      0},   /* Claveria */
            {29,   1200},   /* J.P. Laurel Avenue */
            {15,   2100},   /* Bajada */
            {16,   2600},   /* Gaisano Mall of Davao (Bajada) */
            {17,   3900},   /* Abreeza Mall */
            {18,   4500},   /* SSS Bajada */
            {19,   5100},   /* Robinsons Cybergate (DCWD area) */
            {20,   6800},   /* SM Lanang */
            {21,   7600},   /* Damosa (Lanang) */
            {22,   9800},   /* Crossing Airport */
            { 4,  15300},   /* Sasa */
        }
    },
    {   /* route 6 */
        "Sasa via R. Castillo", "Sasa to Claveria", 9,
        {
            { 4,      0},   /* Sasa */
            {23,   4200},   /* Azuela Cove area */
            {30,   5800},   /* R. Castillo Street */
            {24,   7400},   /* Agdao Flyover */
            {31,   8100},   /* Leon Garcia Street */
            {25,   8500},   /* Magsaysay Park */
            {28,  10500},   /* Quezon Boulevard */
            {32,  12800},   /* Rizal Street */
            { 3,  13500},   /* Claveria */
        }
    },
    {   /* route 7 */
        "Route 5", "Bankerohan to Agdao Public Market", 10,
        {
            { 5,      0},   /* Bankerohan */
            {33,    800},   /* Magallanes Street (Pichon) */
            {29,   2200},   /* J.P. Laurel Avenue */
            {34,   3100},   /* Ramon Magsaysay Avenue */
            {35,   4000},   /* Guzman Street */
            {36,   4600},   /* Sobrecary Street */
            {37,   5300},   /* Monteverde Street */
            {38,   5900},   /* F. Bangoy Street */
            {31,   6400},   /* Leon Garcia Street */
            { 6,   7100},   /* Agdao Public Market */
        }
    },
    {   /* route 8 */
        "Route 5", "Agdao Public Market to Bankerohan", 6,
        {
            { 6,      0},   /* Agdao Public Market */
            {31,    800},   /* Leon Garcia Street */
            {28,   2500},   /* Quezon Boulevard */
            {39,   3400},   /* Aurora Quezon Street */
            {40,   4100},   /* San Pedro Street */
            { 5,   5200},   /* Bankerohan */
        }
    },
};

int billableKm(int distanceMeters, int policy)
{
    if (distanceMeters <= 0) {
        return 0;
    }
    if (policy == POLICY_ROUND_NEAREST) {
        return (distanceMeters + 500) / 1000;   /* .5 km and above goes up */
    }
    return (distanceMeters + 999) / 1000;       /* any fraction goes up    */
}

int roundToStep(int centavos)
{
    return (centavos + ROUNDING_STEP_CENTAVOS / 2)
           / ROUNDING_STEP_CENTAVOS * ROUNDING_STEP_CENTAVOS;
}

int calculateRegularFare(int distanceMeters, int policy)
{
    int km = billableKm(distanceMeters, policy);
    int fare = BASE_FARE_CENTAVOS;

    if (km > BASE_DISTANCE_KM) {                 /* only charge extra km */
        fare += (km - BASE_DISTANCE_KM) * PER_KM_CENTAVOS;
    }
    return roundToStep(fare);
}


int applyDiscount(int regularFare, enum PassengerType type)
{
    if (type == PASSENGER_REGULAR) {
        return regularFare;
    }
    return roundToStep(regularFare * (100 - DISCOUNT_PERCENT) / 100);
}

void formatPesos(char out[], int size, int centavos)
{
    snprintf(out, (size_t)size, "PHP %d.%02d", centavos / 100, centavos % 100);
}

void formatKm(char out[], int size, int meters)
{
    snprintf(out, (size_t)size, "%d.%d km", meters / 1000, (meters % 1000) / 100);
}

int routeLengthMeters(const struct Route *route)
{
    return route->stops[route->stopCount - 1].meters;
}


void stopLabel(char out[], int size, int stopIndex)
{
    if (stops[stopIndex].type == STOP_ROAD) {
        snprintf(out, (size_t)size, "%s *", stops[stopIndex].name);
    } else {
        snprintf(out, (size_t)size, "%s", stops[stopIndex].name);
    }
}


enum TripCheck validateTrip(const struct Route *route, int originPos, int destinationPos)
{
    if (originPos == destinationPos) {
        return TRIP_SAME_STOP;
    }
    if (route->stops[destinationPos].meters < route->stops[originPos].meters) {
        return TRIP_WRONG_DIRECTION;
    }
    return TRIP_OK;
}

void calculateTripFare(const struct Route *route, int routeIndex,
                       int originPos, int destinationPos,
                       enum PassengerType type, struct FareResult *result)
{
    result->routeIndex = routeIndex;
    result->originPos = originPos;
    result->destinationPos = destinationPos;
    result->passenger = type;
    result->distanceMeters = route->stops[destinationPos].meters
                             - route->stops[originPos].meters;
    result->billedKm = billableKm(result->distanceMeters, DEFAULT_PARTIAL_KM_POLICY);
    result->regularFare = calculateRegularFare(result->distanceMeters,
                                               DEFAULT_PARTIAL_KM_POLICY);
    result->finalFare = applyDiscount(result->regularFare, type);
}

void readLine(char buffer[], int size)
{
    size_t length;
    int extra;

    if (fgets(buffer, size, stdin) == NULL) {
        printf("\nInput closed. Exiting program.\n");
        exit(0);
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';              /* remove Enter */
    } else {
        /* The line was longer than the buffer: discard the leftovers. */
        while ((extra = getchar()) != '\n' && extra != EOF) {
            /* do nothing, just skip the character */
        }
    }
}

void trimSpaces(char text[])
{
    int start = 0;
    int i = 0;
    int end;

    while (text[start] != '\0' && isspace((unsigned char)text[start])) {
        start++;                                /* skip leading spaces */
    }
    while (text[start] != '\0') {               /* shift text to the left */
        text[i] = text[start];
        i++;
        start++;
    }
    text[i] = '\0';

    end = i - 1;
    while (end >= 0 && isspace((unsigned char)text[end])) {
        text[end] = '\0';                       /* cut trailing spaces */
        end--;
    }
}

int isDigitsOnly(const char text[])
{
    int i = 0;

    if (text[0] == '\0') {
        return 0;
    }
    while (text[i] != '\0') {
        if (!isdigit((unsigned char)text[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

int readIntInRange(const char prompt[], int min, int max)
{
    char line[INPUT_SIZE];

    while (1) {
        printf("%s", prompt);
        readLine(line, INPUT_SIZE);
        trimSpaces(line);

        /* at most 9 digits, so the number always fits in an int */
        if (isDigitsOnly(line) && strlen(line) <= 9) {
            int value = atoi(line);
            if (value >= min && value <= max) {
                return value;
            }
        }
        printf("  Invalid input. Please enter a whole number from %d to %d.\n\n",
               min, max);
    }
}

void waitForEnter(void)
{
    char line[INPUT_SIZE];

    printf("\nPress Enter to return to the main menu...");
    readLine(line, INPUT_SIZE);
}

enum PassengerType selectPassengerType(void)
{
    int choice;

    printf("\nPassenger type:\n");
    printf("  1. Regular\n");
    printf("  2. Student\n");
    printf("  3. Senior citizen\n");
    printf("  4. Person with disability (PWD)\n");
    choice = readIntInRange("Enter passenger type (1-4): ", 1, 4);

    switch (choice) {                           /* turn the number into the enum */
        case 2:  return PASSENGER_STUDENT;
        case 3:  return PASSENGER_SENIOR;
        case 4:  return PASSENGER_PWD;
        default: return PASSENGER_REGULAR;
    }
}

void printBorder(char fillChar)
{
    int i;

    printf("+");
    for (i = 0; i < BOX_TEXT_WIDTH + 2; i++) {
        printf("%c", fillChar);
    }
    printf("+\n");
}


void printBoxLine(const char text[])
{
    printf("| %-*.*s |\n", BOX_TEXT_WIDTH, BOX_TEXT_WIDTH, text);
}


void printBoxCentered(const char text[])
{
    int length = (int)strlen(text);
    int left;

    if (length > BOX_TEXT_WIDTH) {
        length = BOX_TEXT_WIDTH;
    }
    left = (BOX_TEXT_WIDTH - length) / 2;
    printf("| %*s%-*.*s |\n", left, "",
           BOX_TEXT_WIDTH - left, BOX_TEXT_WIDTH - left, text);
}




void displayMenu(void)
{
    printf("\n");
    printBorder('=');
    printBoxCentered("DAVAO CITY JEEPNEY FARE CALCULATOR");
    printBorder('=');
    printBoxLine("  1. Calculate jeepney fare");
    printBoxLine("  2. View available routes");
    printBoxLine("  3. View fare matrix");
    printBoxLine("  4. View passenger discount information");
    printBoxLine("  5. Exit");
    printBorder('=');
}


void displayRouteList(void)
{
    char text[96];
    char km[16];
    int i;

    printBorder('=');
    printBoxCentered("AVAILABLE JEEPNEY ROUTES");
    printBorder('=');
    for (i = 0; i < ROUTE_COUNT; i++) {
        if (i == 0 || strcmp(routes[i].routeName, routes[i - 1].routeName) != 0) {
            if (i > 0) {
                printBoxLine("");
            }
            printBoxLine(routes[i].routeName);
        }
        formatKm(km, (int)sizeof km, routeLengthMeters(&routes[i]));
        snprintf(text, sizeof text, "  %d. %-33s %8s", i + 1, routes[i].direction, km);
        printBoxLine(text);
    }
    printBorder('-');
    printBoxLine("Routes collected by our group. Distances are");
    printBoxLine("map estimates, not official LTFRB data.");
    printBorder('=');
}


void displayRouteStops(const struct Route *route)
{
    char text[96];
    char label[48];
    char km[16];
    int hasRoadStop = 0;
    int i;

    printBorder('=');
    printBoxCentered(route->routeName);
    printBoxCentered(route->direction);
    printBorder('-');
    for (i = 0; i < route->stopCount; i++) {
        int stopIndex = route->stops[i].stopIndex;

        stopLabel(label, (int)sizeof label, stopIndex);
        formatKm(km, (int)sizeof km, route->stops[i].meters);
        snprintf(text, sizeof text, "%2d. %-34s %8s", i + 1, label, km);
        printBoxLine(text);
        if (stops[stopIndex].type == STOP_ROAD) {
            hasRoadStop = 1;
        }
    }
    printBorder('-');
    printBoxLine("Distance is measured from the first stop.");
    if (hasRoadStop) {
        printBoxLine("* = road reference (approximate point)");
    }
    printBorder('=');
}


int selectRoute(void)
{
    int choice;

    displayRouteList();
    choice = readIntInRange("Enter route number (0 = back to menu): ", 0, ROUTE_COUNT);
    return choice - 1;                          /* 0 becomes -1 = cancel */
}


void displayFareReceipt(const struct FareResult *result)
{
    const struct Route *route = &routes[result->routeIndex];
    int originStop = route->stops[result->originPos].stopIndex;
    int destinationStop = route->stops[result->destinationPos].stopIndex;
    char money[24];
    char km[16];
    char label[48];
    char text[96];
    char discountLabel[32];

    printBorder('=');
    printBoxCentered("JEEPNEY FARE RECEIPT");
    printBorder('=');

    snprintf(text, sizeof text, "%-16s: %s", "Route", route->routeName);
    printBoxLine(text);
    snprintf(text, sizeof text, "%-16s: %s", "Direction", route->direction);
    printBoxLine(text);

    stopLabel(label, (int)sizeof label, originStop);
    snprintf(text, sizeof text, "%-16s: %s", "Boarding stop", label);
    printBoxLine(text);
    stopLabel(label, (int)sizeof label, destinationStop);
    snprintf(text, sizeof text, "%-16s: %s", "Destination", label);
    printBoxLine(text);

    snprintf(text, sizeof text, "%-16s: %s", "Passenger type",
             passengerNames[result->passenger]);
    printBoxLine(text);

    formatKm(km, (int)sizeof km, result->distanceMeters);
    snprintf(text, sizeof text, "%-16s: %s (billed %d km)", "Distance",
             km, result->billedKm);
    printBoxLine(text);

    formatPesos(money, (int)sizeof money, result->regularFare);
    snprintf(text, sizeof text, "%-16s: %s", "Regular fare", money);
    printBoxLine(text);

    snprintf(discountLabel, sizeof discountLabel, "Discount (%d%%)", DISCOUNT_PERCENT);
    if (result->passenger == PASSENGER_REGULAR) {
        snprintf(text, sizeof text, "%-16s: none", discountLabel);
    } else {
        formatPesos(money, (int)sizeof money, result->regularFare - result->finalFare);
        snprintf(text, sizeof text, "%-16s: - %s", discountLabel, money);
    }
    printBoxLine(text);

    printBorder('-');
    formatPesos(money, (int)sizeof money, result->finalFare);
    snprintf(text, sizeof text, "%-16s: %s", "AMOUNT PAYABLE", money);
    printBoxLine(text);
    printBorder('-');
    printBoxLine("Distance is estimated from the route data.");
    if (stops[originStop].type == STOP_ROAD || stops[destinationStop].type == STOP_ROAD) {
        printBoxLine("* = road reference (approximate point)");
    }
    printBorder('=');
}

void calculateFareScreen(void)
{
    int again;

    do {
        int routeIndex;
        const struct Route *route;
        int originPos;
        int destinationPos;
        struct FareResult result;

        printf("\n");
        routeIndex = selectRoute();
        if (routeIndex < 0) {
            return;                             /* user chose 0: back to menu */
        }
        route = &routes[routeIndex];

        printf("\n");
        displayRouteStops(route);
        originPos = readIntInRange("Enter your BOARDING stop number: ",
                                   1, route->stopCount) - 1;
        destinationPos = readIntInRange("Enter your DESTINATION stop number: ",
                                        1, route->stopCount) - 1;

        switch (validateTrip(route, originPos, destinationPos)) {
            case TRIP_SAME_STOP:
                printf("\n  Your boarding stop and destination are the same stop.\n");
                printf("  Please choose two different stops.\n");
                break;
            case TRIP_WRONG_DIRECTION:
                printf("\n  This jeepney travels from %s toward %s.\n",
                       stops[route->stops[0].stopIndex].name,
                       stops[route->stops[route->stopCount - 1].stopIndex].name);
                printf("  Your destination comes BEFORE your boarding stop.\n");
                printf("  Choose the opposite direction from the route list.\n");
                break;
            default: {                          /* TRIP_OK */
                enum PassengerType type = selectPassengerType();

                calculateTripFare(route, routeIndex, originPos, destinationPos,
                                  type, &result);
                printf("\n");
                displayFareReceipt(&result);
                break;
            }
        }

        printf("\n  1. Calculate another fare\n");
        printf("  2. Return to main menu\n");
        again = readIntInRange("Enter your choice (1-2): ", 1, 2);
    } while (again == 1);
}


void displayRoutesScreen(void)
{
    int choice;

    printf("\n");
    displayRouteList();
    do {
        choice = readIntInRange("Enter route number to see its stops (0 = back): ",
                                0, ROUTE_COUNT);
        if (choice > 0) {
            printf("\n");
            displayRouteStops(&routes[choice - 1]);
        }
    } while (choice != 0);
}

void displayFareMatrixScreen(void)
{
    char money1[24];
    char money2[24];
    char text[96];
    int km;

    printf("\n");
    printBorder('=');
    printBoxCentered("FARE MATRIX - TRADITIONAL JEEPNEY");
    printBorder('=');

    formatPesos(money1, (int)sizeof money1, BASE_FARE_CENTAVOS);
    snprintf(text, sizeof text, "Base fare     : %s (first %d km)", money1, BASE_DISTANCE_KM);
    printBoxLine(text);

    formatPesos(money1, (int)sizeof money1, PER_KM_CENTAVOS);
    snprintf(text, sizeof text, "Each extra km : %s", money1);
    printBoxLine(text);

    snprintf(text, sizeof text, "Discount      : %d%% (student, senior, PWD)", DISCOUNT_PERCENT);
    printBoxLine(text);

    formatPesos(money1, (int)sizeof money1, ROUNDING_STEP_CENTAVOS);
    snprintf(text, sizeof text, "Rounding      : nearest %s", money1);
    printBoxLine(text);

    if (DEFAULT_PARTIAL_KM_POLICY == POLICY_ROUND_UP) {
        printBoxLine("Partial km    : any fraction counts as 1 km");
    } else {
        printBoxLine("Partial km    : rounded to the nearest km");
    }

    printBorder('-');
    printBoxLine("Distance     Regular       Discounted");
    printBorder('-');
    for (km = 1; km <= 10; km++) {              /* one table row per km */
        int regular = calculateRegularFare(km * 1000, DEFAULT_PARTIAL_KM_POLICY);
        int discounted = applyDiscount(regular, PASSENGER_STUDENT);

        formatPesos(money1, (int)sizeof money1, regular);
        formatPesos(money2, (int)sizeof money2, discounted);
        snprintf(text, sizeof text, "%2d km        %-13s %s", km, money1, money2);
        printBoxLine(text);
    }

    printBorder('-');
    printBoxLine("Rates follow LTFRB/DOTr (Sept 28, 2026).");
    printBoxLine("Rounding and partial km: group decision.");
    printBorder('=');
    waitForEnter();
}


void displayDiscountInfoScreen(void)
{
    char text[96];

    printf("\n");
    printBorder('=');
    printBoxCentered("PASSENGER DISCOUNT INFORMATION");
    printBorder('=');

    snprintf(text, sizeof text, "%d%% off the regular fare for:", DISCOUNT_PERCENT);
    printBoxLine(text);
    printBoxLine("");
    printBoxLine("STUDENTS (RA 11314)");
    printBoxLine("  School ID, or validated enrollment form");
    printBoxLine("  plus a government ID. Does not cover");
    printBoxLine("  postgraduate or short informal courses.");
    printBoxLine("");
    printBoxLine("SENIOR CITIZENS (RA 9994)");
    printBoxLine("  Show a valid senior citizen ID.");
    printBoxLine("");
    printBoxLine("PERSONS WITH DISABILITY (RA 10754)");
    printBoxLine("  Mayor/barangay-issued PWD ID, passport,");
    printBoxLine("  or transport discount fare ID.");
    printBorder('-');
    printBoxLine("Only ONE discount applies per trip.");
    printBoxLine("Discounts cannot be combined.");
    printBoxLine("This program does not check IDs.");
    printBorder('=');
    waitForEnter();
}

int main(void)
{
    int choice;

    do {
        displayMenu();
        choice = readIntInRange("Enter your choice (1-5): ", 1, 5);

        switch (choice) {
            case 1:
                calculateFareScreen();
                break;
            case 2:
                displayRoutesScreen();
                break;
            case 3:
                displayFareMatrixScreen();
                break;
            case 4:
                displayDiscountInfoScreen();
                break;
            case 5:
                printf("\nThank you for using the Davao City Jeepney Fare Calculator!\n");
                break;
            default:
                break;      /* cannot happen: readIntInRange only allows 1-5 */
        }
    } while (choice != 5);

    return 0;
}