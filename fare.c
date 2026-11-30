/*
 * Davao City Jeepney Fare Calculator
 */

#include <stdio.h>


#define BASE_FARE_CENTAVOS      1400   /* PHP 14.00 covers the first 4 km   */
#define BASE_DISTANCE_KM        4      /* kilometers covered by base fare   */
#define PER_KM_CENTAVOS         200    /* PHP 2.00 per succeeding kilometer */
#define DISCOUNT_PERCENT        20     /* student / senior / PWD discount   */


#define POLICY_ROUND_UP         1      /* 7.1 km is charged as 8 km   */
#define POLICY_ROUND_NEAREST    2      /* 7.4 km is charged as 7 km   */
#define DEFAULT_PARTIAL_KM_POLICY  POLICY_ROUND_UP
#define ROUNDING_STEP_CENTAVOS 100    /* round to nearest whole peso */
enum PassengerType {
    PASSENGER_REGULAR,
    PASSENGER_STUDENT,
    PASSENGER_SENIOR,
    PASSENGER_PWD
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

/* Regular (undiscounted) fare for a trip. */
int calculateRegularFare(int distanceMeters, int policy)
{
    int km = billableKm(distanceMeters, policy);
    int fare = BASE_FARE_CENTAVOS;

    if (km > BASE_DISTANCE_KM) {                 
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

void printPesos(int centavos)
{
    printf("PHP %d.%02d", centavos / 100, centavos % 100);
}

int checkEqual(const char label[], int actual, int expected)
{
    if (actual == expected) {
        return 1;
    }
    printf("  FAIL: %s -> got %d, expected %d\n", label, actual, expected);
    return 0;
}


int main(void)
{
    int passed = 0;     /* how many checks matched */
    int total  = 0;     /* how many checks ran     */
    int i;

    int expectedRegular[10] = {1400, 1400, 1400, 1400, 1600,
                               1800, 2000, 2200, 2400, 2600};
    int expectedStudent[10] = {1100, 1100, 1100, 1100, 1300,
                               1400, 1600, 1800, 1900, 2100};

    for (i = 0; i < 10; i++) {
        int meters = (i + 1) * 1000;
        int regular = calculateRegularFare(meters, POLICY_ROUND_UP);

        total++;
        passed += checkEqual("regular fare", regular, expectedRegular[i]);
        total++;
        passed += checkEqual("student fare",
                             applyDiscount(regular, PASSENGER_STUDENT),
                             expectedStudent[i]);
    }

    int tripMeters[6]   = {7400, 7100, 5200, 15300, 17300, 20600};
    int expectedUp[6]   = {2200, 2200, 1800,  3800,  4200,  4800};
    int expectedNear[6] = {2000, 2000, 1600,  3600,  4000,  4800};

    for (i = 0; i < 6; i++) {
        total++;
        passed += checkEqual("round-up fare",
                    calculateRegularFare(tripMeters[i], POLICY_ROUND_UP),
                    expectedUp[i]);
        total++;
        passed += checkEqual("round-nearest fare",
                    calculateRegularFare(tripMeters[i], POLICY_ROUND_NEAREST),
                    expectedNear[i]);
    }

    total++; passed += checkEqual("0 m",    calculateRegularFare(0,    POLICY_ROUND_UP), 1400);
    total++; passed += checkEqual("3999 m", calculateRegularFare(3999, POLICY_ROUND_UP), 1400);
    total++; passed += checkEqual("4000 m", calculateRegularFare(4000, POLICY_ROUND_UP), 1400);
    total++; passed += checkEqual("4001 m up",   calculateRegularFare(4001, POLICY_ROUND_UP),      1600);
    total++; passed += checkEqual("4001 m near", calculateRegularFare(4001, POLICY_ROUND_NEAREST), 1400);
    total++; passed += checkEqual("4499 m near", calculateRegularFare(4499, POLICY_ROUND_NEAREST), 1400);
    total++; passed += checkEqual("4500 m near", calculateRegularFare(4500, POLICY_ROUND_NEAREST), 1600);
    total++; passed += checkEqual("-50 m (invalid)", calculateRegularFare(-50, POLICY_ROUND_UP), 1400);

    total++; passed += checkEqual("senior = student",
                applyDiscount(2200, PASSENGER_SENIOR), applyDiscount(2200, PASSENGER_STUDENT));
    total++; passed += checkEqual("PWD = student",
                applyDiscount(2200, PASSENGER_PWD), applyDiscount(2200, PASSENGER_STUDENT));
    total++; passed += checkEqual("regular pays full",
                applyDiscount(2200, PASSENGER_REGULAR), 2200);

    printf("=== Fare engine tests: %d of %d passed ===\n\n", passed, total);

    printf(" Distance | Regular fare | Discounted (20%%)\n");
    printf("----------+--------------+------------------\n");
    for (i = 1; i <= 10; i++) {
        int regular = calculateRegularFare(i * 1000, DEFAULT_PARTIAL_KM_POLICY);

        printf(" %5d km | ", i);
        printPesos(regular);
        printf("    | ");
        printPesos(applyDiscount(regular, PASSENGER_STUDENT));
        printf("\n");
    }

    return 0;
}