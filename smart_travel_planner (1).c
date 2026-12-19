/*
 * SMART TRAVEL PLANNER
 * C Programming Mini Project (C99)
 * Features: structures, union, pointers, dynamic memory, file handling,
 * strings, recursion, arrays, loops, switch-case and user-defined functions.
 *
 * Compile: gcc -std=c99 -Wall -Wextra -pedantic smart_travel_planner.c -o smart_travel_planner
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_DESTINATIONS 10
#define MAX_STR 80
#define MAX_DESC 200
#define DATA_FILE "travel_plans.dat"
#define META_FILE "trip_meta.dat"
#define SCREEN_WIDTH 60

typedef union {
    int rupees;
    float amount;
} CostDetail;

typedef struct {
    char name[MAX_STR];
    char state[MAX_STR];
    char attractions[MAX_DESC];
    char description[MAX_DESC];
    int budget_per_day;
    int recommended_days;
} Destination;

typedef struct {
    int trip_id;
    char traveller_name[MAX_STR];
    char start_location[MAX_STR];
    char destination[MAX_STR];
    char travel_date[MAX_STR];
    int num_travellers;
    int num_days;
    char travel_mode[MAX_STR];
    char accommodation[MAX_STR];
    float transport_cost;
    float accommodation_cost;
    float food_cost;
    float sightseeing_cost;
    float total_cost;
} TravelPlan;

/* File-scope static variable: retains its value between function calls. */
static int next_trip_id = 1001;

static Destination destinations[MAX_DESTINATIONS] = {
    {"Ooty", "Tamil Nadu",
     "Ooty Lake, Botanical Garden, Doddabetta Peak, Rose Garden, Nilgiri Mountain Railway",
     "Known as the Queen of Hill Stations, Ooty offers tea gardens and pleasant weather.",
     1200, 3},
    {"Kodaikanal", "Tamil Nadu",
     "Kodaikanal Lake, Coaker's Walk, Pillar Rocks, Silver Cascade Falls",
     "A hill station known for its misty valleys, star-shaped lake and cool climate.",
     1100, 3},
    {"Coorg", "Karnataka",
     "Abbey Falls, Raja's Seat, Namdroling Monastery, Dubare Elephant Camp",
     "Coorg is famous for coffee plantations, misty hills and rich culture.",
     1500, 3},
    {"Munnar", "Kerala",
     "Eravikulam National Park, Tea Museum, Mattupetty Dam, Echo Point",
     "Munnar is known for tea gardens, misty mountains and wildlife.",
     1400, 3},
    {"Chennai", "Tamil Nadu",
     "Marina Beach, Kapaleeshwarar Temple, Fort St. George, Birla Planetarium",
     "Chennai blends heritage, culture and coastal attractions.",
     1800, 2},
    {"Mysore", "Karnataka",
     "Mysore Palace, Chamundi Hills, Brindavan Gardens, Mysore Zoo",
     "Mysore is famous for its royal heritage and Dasara festival.",
     1000, 2},
    {"Goa", "Goa",
     "Calangute Beach, Dudhsagar Falls, Basilica of Bom Jesus, Aguada Fort",
     "Goa offers beaches, Portuguese architecture and water activities.",
     2000, 4},
    {"Jaipur", "Rajasthan",
     "Hawa Mahal, Amber Fort, City Palace, Jantar Mantar, Jal Mahal",
     "The Pink City is known for forts, colourful markets and Rajput culture.",
     1600, 3},
    {"Manali", "Himachal Pradesh",
     "Solang Valley, Hadimba Temple, Kullu Valley, Beas River",
     "Manali is known for Himalayan scenery and adventure activities.",
     1800, 4},
    {"Pondicherry", "Puducherry",
     "Promenade Beach, Auroville, French Quarter, Paradise Beach",
     "Pondicherry is known for French colonial architecture and beaches.",
     900, 2}
};

/* Function prototypes */
void printLine(char ch, int width);
void printHeader(const char *title);
void clearInputBuffer(void);
void pressEnterToContinue(void);
void readLine(const char *prompt, char *buffer, size_t size);
int readInt(const char *prompt, int min, int max);
float readFloat(const char *prompt, float min);
void showWelcomeScreen(void);
void showMainMenu(void);
void exploreDestinations(void);
void searchDestination(void);
void planNewTrip(void);
void viewTravelPlans(void);
void updateTravelPlan(void);
void deleteTravelPlan(void);
void budgetCalculator(void);
void generateItinerary(void);
void showTravelTips(void);
void showAbout(void);
void showExitScreen(void);
void displayDestination(const Destination *d);
void displayPlan(const TravelPlan *p);
void displayPlanViaPointer(const TravelPlan *p);
int findDestinationIndex(const char *name);
void strToLower(char *str);
int validateDate(const char *date);
int isLeapYear(int year);
float calculateTotal(float t, float a, float f, float s);
int sumDigitsRecursive(int n);
int generateTripId(void);
void loadNextTripId(void);
void saveNextTripId(void);
int countPlans(void);
int readAllPlans(TravelPlan **plans);
int writeAllPlans(const TravelPlan *plans, int count);

/* ------------------------------ main ------------------------------ */
int main(void)
{
    int choice;

    loadNextTripId();
    showWelcomeScreen();

    for (;;) {
        showMainMenu();
        choice = readInt("Enter your choice (1-11): ", 1, 11);

        switch (choice) {
            case 1: exploreDestinations(); break;
            case 2: searchDestination(); break;
            case 3: planNewTrip(); break;
            case 4: viewTravelPlans(); break;
            case 5: updateTravelPlan(); break;
            case 6: deleteTravelPlan(); break;
            case 7: budgetCalculator(); break;
            case 8: generateItinerary(); break;
            case 9: showTravelTips(); break;
            case 10: showAbout(); break;
            case 11: showExitScreen(); return 0;
        }
    }
}

/* --------------------------- input helpers ------------------------ */
void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard remaining input */
    }
}

void readLine(const char *prompt, char *buffer, size_t size)
{
    size_t len;

    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        clearInputBuffer();
    }
}

int readInt(const char *prompt, int min, int max)
{
    char line[100];
    char extra;
    int value;

    for (;;) {
        readLine(prompt, line, sizeof(line));
        if (sscanf(line, "%d %c", &value, &extra) == 1 &&
            value >= min && value <= max) {
            return value;
        }
        printf("[!] Enter a valid number from %d to %d.\n", min, max);
    }
}

float readFloat(const char *prompt, float min)
{
    char line[100];
    char extra;
    float value;

    for (;;) {
        readLine(prompt, line, sizeof(line));
        if (sscanf(line, "%f %c", &value, &extra) == 1 &&
            value >= min) {
            return value;
        }
        printf("[!] Enter a valid amount (minimum %.2f).\n", min);
    }
}

void pressEnterToContinue(void)
{
    char line[8];
    readLine("\nPress ENTER to continue...", line, sizeof(line));
}

/* ------------------------------ UI -------------------------------- */
void printLine(char ch, int width)
{
    int i;
    for (i = 0; i < width; i++) putchar(ch);
    putchar('\n');
}

void printHeader(const char *title)
{
    putchar('\n');
    printLine('=', SCREEN_WIDTH);
    printf("%s\n", title);
    printLine('=', SCREEN_WIDTH);
}

void showWelcomeScreen(void)
{
    printHeader("             SMART TRAVEL PLANNER");
    puts("       Plan Smart. Travel Better.");
    puts("Welcome to your personal trip planning companion.");
    puts("Version 1.0 | C Programming | C99");
    pressEnterToContinue();
}

void showMainMenu(void)
{
    printHeader("             SMART TRAVEL PLANNER - MAIN MENU");
    puts("  [1] Explore Destinations");
    puts("  [2] Search Destination");
    puts("  [3] Plan a New Trip");
    puts("  [4] View My Travel Plans");
    puts("  [5] Update Travel Plan");
    puts("  [6] Delete Travel Plan");
    puts("  [7] Travel Budget Calculator");
    puts("  [8] Generate Day-Wise Itinerary");
    puts("  [9] Travel Tips");
    puts(" [10] About the Project");
    puts(" [11] Exit");
    printLine('-', SCREEN_WIDTH);
}

/* ----------------------- destination functions ------------------- */
void displayDestination(const Destination *d)
{
    printLine('-', SCREEN_WIDTH);
    printf("Destination : %s\n", d->name);
    printf("State       : %s\n", d->state);
    printf("Budget/day  : INR %d per person\n", d->budget_per_day);
    printf("Recommended : %d days\n", d->recommended_days);
    printf("About       : %s\n", d->description);
    printf("Attractions : %s\n", d->attractions);
    printLine('-', SCREEN_WIDTH);
}

void exploreDestinations(void)
{
    int i, choice;
    Destination *ptr = destinations;

    printHeader("EXPLORE DESTINATIONS");
    for (i = 0; i < MAX_DESTINATIONS; i++) {
        printf("%2d. %-15s | %s\n", i + 1, (ptr + i)->name,
               (ptr + i)->state);
    }

    choice = readInt("Select a destination (0 to go back): ", 0,
                     MAX_DESTINATIONS);
    if (choice != 0) displayDestination(ptr + choice - 1);
    pressEnterToContinue();
}

void strToLower(char *str)
{
    char *p = str;
    while (*p != '\0') {
        *p = (char)tolower((unsigned char)*p);
        p++;
    }
}

int findDestinationIndex(const char *name)
{
    int i;
    char query[MAX_STR];
    char storedName[MAX_STR];

    if (name == NULL || name[0] == '\0') return -1;

    snprintf(query, sizeof(query), "%s", name);
    strToLower(query);

    for (i = 0; i < MAX_DESTINATIONS; i++) {
        snprintf(storedName, sizeof(storedName), "%s", destinations[i].name);
        strToLower(storedName);
        if (strstr(storedName, query) != NULL) return i;
    }
    return -1;
}

void searchDestination(void)
{
    char query[MAX_STR];
    int index;

    printHeader("SEARCH DESTINATION");
    readLine("Enter destination name: ", query, sizeof(query));

    if (query[0] == '\0') {
        puts("[!] Destination name cannot be empty.");
    } else {
        index = findDestinationIndex(query);
        if (index == -1) {
            puts("[!] Destination not found.");
        } else {
            displayDestination(&destinations[index]);
        }
    }
    pressEnterToContinue();
}

/* ------------------------- date validation ------------------------ */
int isLeapYear(int year)
{
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

int validateDate(const char *date)
{
    int day, month, year, i;
    int daysInMonth[] = {31, 28, 31, 30, 31, 30,
                         31, 31, 30, 31, 30, 31};

    if (date == NULL || strlen(date) != 10 ||
        date[2] != '/' || date[5] != '/') return 0;

    for (i = 0; i < 10; i++) {
        if (i != 2 && i != 5 && !isdigit((unsigned char)date[i])) return 0;
    }

    day = (date[0] - '0') * 10 + date[1] - '0';
    month = (date[3] - '0') * 10 + date[4] - '0';
    year = (date[6] - '0') * 1000 + (date[7] - '0') * 100 +
           (date[8] - '0') * 10 + date[9] - '0';

    if (year < 2024 || month < 1 || month > 12) return 0;
    if (isLeapYear(year)) daysInMonth[1] = 29;
    return day >= 1 && day <= daysInMonth[month - 1];
}

/* -------------------------- cost / ID ------------------------------ */
float calculateTotal(float t, float a, float f, float s)
{
    return t + a + f + s;
}

int sumDigitsRecursive(int n)
{
    if (n < 0) n = -n;
    if (n < 10) return n;
    return (n % 10) + sumDigitsRecursive(n / 10);
}

int generateTripId(void)
{
    return next_trip_id;
}

/* -------------------------- file handling ------------------------- */
int countPlans(void)
{
    FILE *fp = fopen(DATA_FILE, "rb");
    long size;

    if (fp == NULL) return 0;
    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return 0;
    }
    size = ftell(fp);
    fclose(fp);

    if (size < 0) return 0;
    return (int)(size / (long)sizeof(TravelPlan));
}

void loadNextTripId(void)
{
    FILE *fp;
    int savedId;
    int maxId = 1000;
    TravelPlan plan;

    fp = fopen(META_FILE, "rb");
    if (fp != NULL) {
        if (fread(&savedId, sizeof(savedId), 1, fp) == 1 &&
            savedId > next_trip_id) {
            next_trip_id = savedId;
        }
        fclose(fp);
    }

    /* Recover safely if the meta-file is missing or out of date. */
    fp = fopen(DATA_FILE, "rb");
    if (fp != NULL) {
        while (fread(&plan, sizeof(plan), 1, fp) == 1) {
            if (plan.trip_id > maxId) maxId = plan.trip_id;
        }
        fclose(fp);
    }
    if (next_trip_id <= maxId) next_trip_id = maxId + 1;
}

void saveNextTripId(void)
{
    FILE *fp = fopen(META_FILE, "wb");
    if (fp == NULL) {
        puts("[!] Warning: Could not save the trip ID counter.");
        return;
    }
    if (fwrite(&next_trip_id, sizeof(next_trip_id), 1, fp) != 1) {
        puts("[!] Warning: Could not write the trip ID counter.");
    }
    fclose(fp);
}

int readAllPlans(TravelPlan **plans)
{
    FILE *fp;
    long size;
    int count, readCount;

    *plans = NULL;
    fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) return 0;

    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return 0;
    }
    size = ftell(fp);
    if (size <= 0) {
        fclose(fp);
        return 0;
    }
    rewind(fp);

    count = (int)(size / (long)sizeof(TravelPlan));
    if (count <= 0) {
        fclose(fp);
        return 0;
    }

    *plans = (TravelPlan *)malloc((size_t)count * sizeof(TravelPlan));
    if (*plans == NULL) {
        fclose(fp);
        puts("[!] Memory allocation failed.");
        return 0;
    }

    readCount = (int)fread(*plans, sizeof(TravelPlan), (size_t)count, fp);
    fclose(fp);

    if (readCount != count) {
        free(*plans);
        *plans = NULL;
        puts("[!] Could not read all saved travel plans.");
        return 0;
    }
    return count;
}

int writeAllPlans(const TravelPlan *plans, int count)
{
    FILE *fp = fopen(DATA_FILE, "wb");
    int result = 1;

    if (fp == NULL) {
        puts("[!] Could not open the data file for writing.");
        return 0;
    }
    if (count > 0 &&
        fwrite(plans, sizeof(TravelPlan), (size_t)count, fp) != (size_t)count) {
        result = 0;
    }
    if (fclose(fp) != 0) result = 0;
    return result;
}

/* ------------------------- display plan --------------------------- */
void displayPlanViaPointer(const TravelPlan *p)
{
    printf("Trip ID          : %d\n", p->trip_id);
    printf("Traveller        : %s\n", p->traveller_name);
    printf("Starting place   : %s\n", p->start_location);
    printf("Destination      : %s\n", p->destination);
    printf("Travel date      : %s\n", p->travel_date);
    printf("Travellers       : %d\n", p->num_travellers);
    printf("Days             : %d\n", p->num_days);
    printf("Travel mode      : %s\n", p->travel_mode);
    printf("Accommodation    : %s\n", p->accommodation);
    printf("Transport cost   : INR %.2f\n", p->transport_cost);
    printf("Accommodation cost: INR %.2f\n", p->accommodation_cost);
    printf("Food cost        : INR %.2f\n", p->food_cost);
    printf("Sightseeing cost : INR %.2f\n", p->sightseeing_cost);
    printf("TOTAL COST       : INR %.2f\n", p->total_cost);
}

void displayPlan(const TravelPlan *p)
{
    displayPlanViaPointer(p);
}

/* --------------------------- plan a trip -------------------------- */
void planNewTrip(void)
{
    TravelPlan *plan;
    int mode, accommodation;
    CostDetail cost;

    printHeader("PLAN A NEW TRIP");

    plan = (TravelPlan *)malloc(sizeof(TravelPlan));
    if (plan == NULL) {
        puts("[!] Memory allocation failed.");
        pressEnterToContinue();
        return;
    }

    plan->trip_id = generateTripId();
    printf("Your Trip ID is: %d\n", plan->trip_id);

    do {
        readLine("Traveller name: ", plan->traveller_name,
                 sizeof(plan->traveller_name));
        if (plan->traveller_name[0] == '\0') puts("[!] Name cannot be empty.");
    } while (plan->traveller_name[0] == '\0');

    do {
        readLine("Starting location: ", plan->start_location,
                 sizeof(plan->start_location));
        if (plan->start_location[0] == '\0') puts("[!] Location cannot be empty.");
    } while (plan->start_location[0] == '\0');

    do {
        readLine("Destination: ", plan->destination, sizeof(plan->destination));
        if (plan->destination[0] == '\0') puts("[!] Destination cannot be empty.");
    } while (plan->destination[0] == '\0');

    do {
        readLine("Travel date (DD/MM/YYYY): ", plan->travel_date,
                 sizeof(plan->travel_date));
        if (!validateDate(plan->travel_date))
            puts("[!] Enter a real date in DD/MM/YYYY format.");
    } while (!validateDate(plan->travel_date));

    plan->num_travellers = readInt("Number of travellers: ", 1, 1000);
    plan->num_days = readInt("Number of days: ", 1, 365);

    puts("\nTravel mode: 1.Bus  2.Train  3.Car  4.Flight");
    mode = readInt("Select travel mode: ", 1, 4);
    {
        const char *modes[] = {"Bus", "Train", "Car", "Flight"};
        snprintf(plan->travel_mode, sizeof(plan->travel_mode), "%s", modes[mode - 1]);
    }

    puts("\nAccommodation: 1.Budget Hotel  2.Mid-Range Hotel");
    puts("               3.Luxury Hotel  4.Hostel/Dormitory");
    accommodation = readInt("Select accommodation: ", 1, 4);
    {
        const char *types[] = {"Budget Hotel", "Mid-Range Hotel",
                               "Luxury Hotel", "Hostel/Dormitory"};
        snprintf(plan->accommodation, sizeof(plan->accommodation), "%s",
                 types[accommodation - 1]);
    }

    puts("\nEnter expenses in INR:");
    plan->transport_cost = readFloat("Transportation: ", 0.0f);
    plan->accommodation_cost = readFloat("Accommodation: ", 0.0f);
    plan->food_cost = readFloat("Food: ", 0.0f);
    plan->sightseeing_cost = readFloat("Sightseeing: ", 0.0f);

    plan->total_cost = calculateTotal(plan->transport_cost,
                                      plan->accommodation_cost,
                                      plan->food_cost,
                                      plan->sightseeing_cost);

    printHeader("TRIP SUMMARY");
    displayPlanViaPointer(plan);

    /* Store the same cost through the integer member of the union. */
    cost.rupees = (int)(plan->total_cost + 0.5f);
    printf("Rounded total using union: INR %d\n", cost.rupees);

    {
        FILE *fp = fopen(DATA_FILE, "ab");
        if (fp == NULL) {
            puts("[!] Could not open the travel data file. Trip was not saved.");
        } else {
            if (fwrite(plan, sizeof(*plan), 1, fp) == 1) {
                fclose(fp);
                next_trip_id++;
                saveNextTripId();
                puts("[+] Trip plan saved successfully.");
            } else {
                fclose(fp);
                puts("[!] Failed to save the trip plan.");
            }
        }
    }

    free(plan);
    pressEnterToContinue();
}

/* -------------------------- view plans ---------------------------- */
void viewTravelPlans(void)
{
    TravelPlan *plans = NULL;
    int count, i;

    printHeader("MY TRAVEL PLANS");
    count = readAllPlans(&plans);
    if (count == 0) {
        puts("No travel plans saved yet.");
    } else {
        printf("Total saved plans: %d\n\n", count);
        for (i = 0; i < count; i++) {
            printLine('-', SCREEN_WIDTH);
            displayPlan(&plans[i]);
        }
    }
    free(plans);
    pressEnterToContinue();
}

/* ------------------------- update a plan -------------------------- */
void updateTravelPlan(void)
{
    TravelPlan *plans = NULL;
    TravelPlan *p;
    int count, id, index = -1, i, choice;

    printHeader("UPDATE TRAVEL PLAN");
    count = readAllPlans(&plans);
    if (count == 0) {
        puts("No saved plans are available.");
        pressEnterToContinue();
        return;
    }

    id = readInt("Enter Trip ID: ", 1, 2147483647);
    for (i = 0; i < count; i++) {
        if (plans[i].trip_id == id) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        puts("[!] Trip ID not found.");
        free(plans);
        pressEnterToContinue();
        return;
    }

    p = &plans[index];
    puts("\nCurrent plan:");
    displayPlan(p);

    puts("\n1. Travel date");
    puts("2. Number of days");
    puts("3. Transport cost");
    puts("4. Accommodation cost");
    puts("5. Food cost");
    puts("6. Sightseeing cost");
    puts("0. Cancel");
    choice = readInt("Choose a field to update: ", 0, 6);

    switch (choice) {
        case 1:
            do {
                readLine("New date (DD/MM/YYYY): ", p->travel_date,
                         sizeof(p->travel_date));
                if (!validateDate(p->travel_date)) puts("[!] Invalid date.");
            } while (!validateDate(p->travel_date));
            break;
        case 2: p->num_days = readInt("New number of days: ", 1, 365); break;
        case 3: p->transport_cost = readFloat("New transport cost: ", 0.0f); break;
        case 4: p->accommodation_cost = readFloat("New accommodation cost: ", 0.0f); break;
        case 5: p->food_cost = readFloat("New food cost: ", 0.0f); break;
        case 6: p->sightseeing_cost = readFloat("New sightseeing cost: ", 0.0f); break;
        case 0:
            puts("Update cancelled.");
            free(plans);
            pressEnterToContinue();
            return;
    }

    p->total_cost = calculateTotal(p->transport_cost, p->accommodation_cost,
                                   p->food_cost, p->sightseeing_cost);
    if (writeAllPlans(plans, count)) puts("[+] Travel plan updated.");
    else puts("[!] Update could not be saved.");

    free(plans);
    pressEnterToContinue();
}

/* ------------------------- delete a plan -------------------------- */
void deleteTravelPlan(void)
{
    TravelPlan *plans = NULL;
    int count, id, index = -1, i;
    char answer[10];

    printHeader("DELETE TRAVEL PLAN");
    count = readAllPlans(&plans);
    if (count == 0) {
        puts("No saved plans are available.");
        pressEnterToContinue();
        return;
    }

    id = readInt("Enter Trip ID to delete: ", 1, 2147483647);
    for (i = 0; i < count; i++) {
        if (plans[i].trip_id == id) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        puts("[!] Trip ID not found.");
        free(plans);
        pressEnterToContinue();
        return;
    }

    puts("\nPlan selected:");
    displayPlan(&plans[index]);
    readLine("Delete this plan? (Y/N): ", answer, sizeof(answer));

    if (toupper((unsigned char)answer[0]) != 'Y') {
        puts("Deletion cancelled.");
    } else {
        for (i = index; i < count - 1; i++) plans[i] = plans[i + 1];
        if (writeAllPlans(plans, count - 1)) puts("[+] Travel plan deleted.");
        else puts("[!] Deletion could not be saved.");
    }

    free(plans);
    pressEnterToContinue();
}

/* ----------------------- budget calculator ------------------------ */
void budgetCalculator(void)
{
    int travellers, days;
    float transport, accommodation, food, sightseeing, total;

    printHeader("TRAVEL BUDGET CALCULATOR");
    travellers = readInt("Number of travellers: ", 1, 1000);
    days = readInt("Number of days: ", 1, 365);

    transport = readFloat("Transportation expense (INR): ", 0.0f);
    accommodation = readFloat("Accommodation expense (INR): ", 0.0f);
    food = readFloat("Food expense (INR): ", 0.0f);
    sightseeing = readFloat("Sightseeing expense (INR): ", 0.0f);

    total = calculateTotal(transport, accommodation, food, sightseeing);
    printLine('=', SCREEN_WIDTH);
    printf("Total expense       : INR %.2f\n", total);
    printf("Per traveller       : INR %.2f\n", total / travellers);
    printf("Per day             : INR %.2f\n", total / days);
    printf("Digit sum (recursive): %d\n", sumDigitsRecursive((int)total));
    printLine('=', SCREEN_WIDTH);
    pressEnterToContinue();
}

/* ----------------------- itinerary generator ---------------------- */
void generateItinerary(void)
{
    char destination[MAX_STR];
    int days, index, d;
    const char *morning[] = {
        "Arrive, check in and explore the nearby area.",
        "Visit the main attractions.",
        "Explore nearby natural sites or parks.",
        "Enjoy a morning walk or guided local tour.",
        "Visit local markets and cultural places.",
        "Explore less-visited attractions.",
        "Pack, shop for souvenirs and prepare to leave."
    };
    const char *afternoon[] = {
        "Enjoy local food and explore the area.",
        "Visit museums or historical monuments.",
        "Enjoy a suitable local activity.",
        "Relax at a scenic viewpoint.",
        "Take a guided heritage tour.",
        "Visit a garden or nature centre.",
        "Have lunch and prepare for departure."
    };
    const char *evening[] = {
        "Have dinner and rest.",
        "Experience local culture.",
        "Enjoy the sunset at a viewpoint.",
        "Visit local shops.",
        "Relax and review the day's activities.",
        "Enjoy a peaceful evening.",
        "Return home safely."
    };

    printHeader("DAY-WISE ITINERARY GENERATOR");
    readLine("Enter destination: ", destination, sizeof(destination));
    if (destination[0] == '\0') {
        puts("[!] Destination cannot be empty.");
        pressEnterToContinue();
        return;
    }

    index = findDestinationIndex(destination);
    days = readInt("Number of days (1-7): ", 1, 7);

    printf("\nITINERARY FOR %s - %d DAY(S)\n", destination, days);
    for (d = 0; d < days; d++) {
        printf("\nDAY %d\n", d + 1);
        if (d == 0 && index >= 0) {
            printf("Morning   : Arrive in %s and explore: %s\n",
                   destinations[index].name, destinations[index].attractions);
        } else {
            printf("Morning   : %s\n", morning[d]);
        }
        printf("Afternoon : %s\n", afternoon[d]);
        printf("Evening   : %s\n", evening[d]);
    }
    puts("\nTip: Carry water, essential documents and a basic first-aid kit.");
    pressEnterToContinue();
}

/* ----------------------------- tips ------------------------------- */
void showTravelTips(void)
{
    static const char *tips[] = {
        "Carry a valid government identity document.",
        "Check weather forecasts before travelling.",
        "Save local emergency contact numbers.",
        "Plan your budget and keep emergency funds.",
        "Keep digital and physical copies of important documents.",
        "Check bus, train or flight schedules in advance.",
        "Carry a basic first-aid kit and required medicines.",
        "Respect local customs and rules.",
        "Stay hydrated and choose hygienic food.",
        "Share your itinerary with a trusted person.",
        "Charge your devices before departure.",
        "Use licensed taxis or verified cab services.",
        "Keep valuables secure in crowded places."
    };
    int i;
    printHeader("ESSENTIAL TRAVEL TIPS");
    for (i = 0; i < (int)(sizeof(tips) / sizeof(tips[0])); i++) {
        printf("%2d. %s\n", i + 1, tips[i]);
    }
    pressEnterToContinue();
}

/* ------------------------------ about ----------------------------- */
void showAbout(void)
{
    printHeader("ABOUT THE PROJECT");
    puts("Project       : Smart Travel Planner");
    puts("Purpose       : Explore destinations, plan trips,");
    puts("                manage budgets and create itineraries.");
    puts("Language      : C (C99)");
    puts("Concepts used : Structures, unions, pointers, dynamic memory,");
    puts("                binary file handling, strings, recursion,");
    puts("                arrays, loops, switch-case and functions.");
    puts("Files created : travel_plans.dat and trip_meta.dat");
    puts("Destinations  : 10");
    pressEnterToContinue();
}

void showExitScreen(void)
{
    printHeader("THANK YOU FOR USING SMART TRAVEL PLANNER!");
    puts("Plan smart, travel better. Happy travelling!");
    puts("Stay safe!");
}
