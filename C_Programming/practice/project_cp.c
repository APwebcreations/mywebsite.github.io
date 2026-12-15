/* Theatre Ticket Booking System */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MOVIES 4
#define SLOTS 3
#define TOTAL_SHOWS (MOVIES * SLOTS)
#define ROWS 6
#define COLS 8
#define CAPACITY (ROWS * COLS)
#define CATEGORIES 3
#define ROWS_PER_CAT (ROWS / CATEGORIES) /* 2 rows per category */
#define MAX_TICKETS 6
#define GROUP_MIN 4 /* discount from 4 tickets */
#define MAX_BOOKINGS 100
#define BOOKING_BASE 1000
#define EXIT_CHOICE 8

/* ---- Data kept in arrays ---- */
const char *movieNames[MOVIES] = {"Interstellar", "Inception", "Dangal", "RRR"};
const char *showTimes[MOVIES][SLOTS] = {
    {"10:00 AM", "02:00 PM", "07:00 PM"}, {"11:00 AM", "03:00 PM", "08:00 PM"}, {"09:30 AM", "01:30 PM", "06:30 PM"}, {"12:00 PM", "04:30 PM", "09:30 PM"}};
const char *categoryNames[CATEGORIES] = {"Silver", "Gold", "Premium"};
const int ticketRate[CATEGORIES] = {120, 200, 300};
const int groupDiscount[CATEGORIES] = {0, 5, 10}; /* percent */

/* ---- Prototypes ---- */
int readInt(const char *label, int lo, int hi);
int calcAmount(int category, int qty);
void displayShows(const int sold[], int n);
void bookTickets(int seats[][ROWS][COLS], int sold[], int revenue[],
                 int bk[][3], int (*priceFn)(int, int));
void cancelTickets(int seats[][ROWS][COLS], int sold[], int revenue[], int bk[][3]);
void highestOccupancy(const int sold[], int n);
int showRevenue(const int sold[], const int revenue[], int id);
void searchMovie(const char **names, const int sold[]);
void dailyReport(const int sold[], const int revenue[], int bk[][3]);
int main(void);

/* Reads a whole number in [lo, hi]; repeats until the input is valid. */
int readInt(const char *label, int lo, int hi)
{
    char line[32], *end; /* 'end' is passed as &end (char **) */
    long value;
    int ch;
    for (;;)
    {
        printf("%s [%d-%d]: ", label, lo, hi);
        fflush(stdout);
        if (fgets(line, sizeof line, stdin) == NULL)
        {
            printf("\nInput closed. Exiting.\n");
            exit(0);
        }
        if (strchr(line, '\n') == NULL) /* discard overlong input */
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }
        value = strtol(line, &end, 10);
        if (end != line)
        {
            while (*end == ' ' || *end == '\n')
                end++;
            if (*end == '\0' && value >= lo && value <= hi)
                return (int)value;
        }
        printf("  Invalid input! Enter a number from %d to %d.\n", lo, hi);
    }
}

/* Total price from seat category and ticket count (group discount if 4+). */
int calcAmount(int category, int qty)
{
    int total = qty * ticketRate[category];
    if (qty >= GROUP_MIN)
        total = total * (100 - groupDiscount[category]) / 100;
    return total;
}

/* Lists every show (movie, time) with its free seats. */
void displayShows(const int sold[], int n)
{
    int id;
    printf("\n%-5s %-14s %-9s %s\n", "Show", "Movie", "Time", "Free seats");
    for (id = 0; id < n; id++)
        printf("%-5d %-14s %-9s %2d%s\n", id + 1, movieNames[id / SLOTS],
               showTimes[id / SLOTS][id % SLOTS], CAPACITY - *(sold + id),
               (*(sold + id) == CAPACITY) ? "  HOUSEFULL" : "");
}

/* Books tickets. Price is calculated through the function pointer priceFn. */
void bookTickets(int seats[][ROWS][COLS], int sold[], int revenue[],
                 int bk[][3], int (*priceFn)(int, int))
{
    static int lastId = BOOKING_BASE; /* static: booking count survives calls */
    int show, cat, qty, amount, id, r, c, i, got = 0, avail = 0, pos[MAX_TICKETS];
    int (*layout)[COLS]; /* pointer to an array of COLS ints */
    int *seat, *soldNow, *revNow;

    displayShows(sold, TOTAL_SHOWS);
    show = readInt("Enter show number", 1, TOTAL_SHOWS) - 1;
    if (*(sold + show) == CAPACITY)
    {
        printf("  Sorry, this show is housefull!\n");
        return;
    }
    if (lastId >= BOOKING_BASE + MAX_BOOKINGS)
    {
        printf("  Daily booking limit reached.\n");
        return;
    }

    layout = seats[show];
    printf("\n                      [ SCREEN ]\n           ");
    for (c = 1; c <= COLS; c++)
        printf(" %d  ", c);
    printf("\n");
    for (r = 0; r < ROWS; r++)
    {
        printf(" %c %-8s", 'A' + r, categoryNames[r / ROWS_PER_CAT]);
        for (c = 0; c < COLS; c++)
            printf("[%c] ", *(*(layout + r) + c) ? 'X' : ' ');
        printf("\n");
    }
    printf("  [ ] free   [X] booked\n  Rates:");
    for (i = 0; i < CATEGORIES; i++)
        printf("  %s Rs.%d", categoryNames[i], ticketRate[i]);
    printf("  (Gold 5%%, Premium 10%% off for %d+ tickets)\n", GROUP_MIN);

    cat = readInt("Seat category (1=Silver 2=Gold 3=Premium)", 1, CATEGORIES) - 1;
    for (r = cat * ROWS_PER_CAT; r < (cat + 1) * ROWS_PER_CAT; r++)
        for (c = 0; c < COLS; c++)
            if (*(*(layout + r) + c) == 0)
                avail++;
    if (avail == 0)
    {
        printf("  No %s seats left in this show.\n", categoryNames[cat]);
        return;
    }

    qty = readInt("Number of tickets", 1, MAX_TICKETS);
    if (qty > avail)
    {
        printf("  Only %d %s seat(s) left - cannot book %d.\n", avail, categoryNames[cat], qty);
        return;
    }
    amount = priceFn(cat, qty);
    printf("  %d x %s = Rs. %d\n", qty, categoryNames[cat], amount);
    if (readInt("Confirm booking (1=Yes, 0=No)", 0, 1) == 0)
    {
        printf("  Booking discarded.\n");
        return;
    }

    id = ++lastId;
    for (r = cat * ROWS_PER_CAT; r < (cat + 1) * ROWS_PER_CAT; r++)
    {
        seat = *(layout + r); /* pointer to this row */
        for (c = 0; c < COLS && got < qty; c++)
            if (*(seat + c) == 0)
            {
                *(seat + c) = id;
                pos[got++] = r * COLS + c;
            }
    }
    soldNow = sold + show; /* modify originals via pointers */
    revNow = revenue + show;
    *soldNow += qty;
    *revNow += amount;
    bk[id - BOOKING_BASE][0] = show;
    bk[id - BOOKING_BASE][1] = qty;
    bk[id - BOOKING_BASE][2] = amount;

    printf("\n  ***** BOOKING CONFIRMED - ID %d *****\n  %s | %s | Seats:", id,
           movieNames[show / SLOTS], showTimes[show / SLOTS][show % SLOTS]);
    for (i = 0; i < qty; i++)
        printf(" %c%d", 'A' + pos[i] / COLS, pos[i] % COLS + 1);
    printf("\n  Amount paid: Rs. %d\n", amount);
}

/* Cancels a booking by ID, frees its seats and refunds the amount. */
void cancelTickets(int seats[][ROWS][COLS], int sold[], int revenue[], int bk[][3])
{
    int id, k, show, r, c, freed = 0, *cell;
    id = readInt("Enter booking ID to cancel", BOOKING_BASE + 1, BOOKING_BASE + MAX_BOOKINGS);
    k = id - BOOKING_BASE;
    if (bk[k][1] == 0)
    {
        printf("  No active booking with ID %d (unknown or already cancelled).\n", id);
        return;
    }
    show = bk[k][0];
    for (r = 0; r < ROWS; r++)
        for (c = 0; c < COLS; c++)
        {
            cell = &seats[show][r][c];
            if (*cell == id)
            {
                *cell = 0;
                freed++;
            }
        }
    *(sold + show) -= freed;
    *(revenue + show) -= bk[k][2];
    printf("  Booking %d cancelled: %d seat(s) released, refund Rs. %d.\n", id, freed, bk[k][2]);
    bk[k][1] = 0; /* mark as cancelled */
}

/* Prints the show(s) with the most tickets sold. */
void highestOccupancy(const int sold[], int n)
{
    int id, max = 0;
    for (id = 0; id < n; id++)
        if (*(sold + id) > max)
            max = *(sold + id);
    if (max == 0)
    {
        printf("  No tickets have been booked yet.\n");
        return;
    }
    printf("\n  Highest occupancy:\n");
    for (id = 0; id < n; id++)
        if (*(sold + id) == max)
            printf("  Show %d: %s at %s - %d/%d seats (%.1f%%)\n", id + 1,
                   movieNames[id / SLOTS], showTimes[id / SLOTS][id % SLOTS],
                   max, CAPACITY, 100.0 * max / CAPACITY);
}

/* RECURSIVE: prints one show's revenue, then returns the running total. */
int showRevenue(const int sold[], const int revenue[], int id)
{
    if (id == TOTAL_SHOWS)
        return 0; /* base case */
    printf("%-5d %-14s %-9s %-8d %d\n", id + 1, movieNames[id / SLOTS],
           showTimes[id / SLOTS][id % SLOTS], sold[id], revenue[id]);
    return revenue[id] + showRevenue(sold, revenue, id + 1);
}

/* Case-insensitive partial search; lists every matching movie's shows. */
void searchMovie(const char **names, const int sold[])
{
    char key[40], lowKey[40], lowName[40], *k;
    const char **p; /* pointer to a movie-name pointer */
    int i, s, id, m, hits = 0, ch;
    size_t len;

    printf("Enter movie name (or part of it): ");
    fflush(stdout);
    if (fgets(key, sizeof key, stdin) == NULL)
        key[0] = '\0';
    else if (strchr(key, '\n') == NULL)
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }
    key[strcspn(key, "\n")] = '\0';
    k = key + strspn(key, " ");
    len = strlen(k);
    while (len > 0 && k[len - 1] == ' ')
        k[--len] = '\0';
    if (len == 0)
    {
        printf("  Search text cannot be empty.\n");
        return;
    }
    for (i = 0; k[i] != '\0'; i++)
        lowKey[i] = (char)tolower((unsigned char)k[i]);
    lowKey[i] = '\0';

    for (p = names; p < names + MOVIES; p++)
    { /* pointer arithmetic */
        for (i = 0; (*p)[i] != '\0' && i < 39; i++)
            lowName[i] = (char)tolower((unsigned char)(*p)[i]);
        lowName[i] = '\0';
        if (strstr(lowName, lowKey) != NULL)
        {
            hits++;
            m = (int)(p - names);
            printf("\n  %s - available shows:\n", *p);
            for (s = 0; s < SLOTS; s++)
            {
                id = m * SLOTS + s;
                printf("    Show %-2d  %-9s  free seats: %d\n", id + 1,
                       showTimes[m][s], CAPACITY - sold[id]);
            }
        }
    }
    if (hits == 0)
        printf("  No movie found matching \"%s\".\n", k);
}

/* Daily report: per-movie totals, booking counts, occupancy, top show. */
void dailyReport(const int sold[], const int revenue[], int bk[][3])
{
    static int reportNo = 0; /* static: numbers each report */
    int m, s, k, id, tickets = 0, money = 0, mt, mr, issued = 0, active = 0;

    printf("\n=========== DAILY BOOKING REPORT #%d ===========\n", ++reportNo);
    printf("%-14s %8s %15s\n", "Movie", "Tickets", "Revenue (Rs.)");
    for (m = 0; m < MOVIES; m++)
    {
        mt = mr = 0;
        for (s = 0; s < SLOTS; s++)
        {
            id = m * SLOTS + s;
            mt += sold[id];
            mr += revenue[id];
        }
        printf("%-14s %8d %15d\n", movieNames[m], mt, mr);
        tickets += mt;
        money += mr;
    }
    for (k = 1; k <= MAX_BOOKINGS; k++)
    {
        if (bk[k][2] > 0)
            issued++;
        if (bk[k][1] > 0)
            active++;
    }
    printf("Bookings made: %d  (active %d, cancelled %d)\n", issued, active, issued - active);
    printf("Tickets sold : %d  (overall occupancy %.1f%%)\n", tickets,
           100.0 * tickets / (TOTAL_SHOWS * CAPACITY));
    printf("Total revenue: Rs. %d\n", money);
    highestOccupancy(sold, TOTAL_SHOWS);
}

int main(void)
{
    int seats[TOTAL_SHOWS][ROWS][COLS] = {{{0}}}; /* 0 = free, else booking ID */
    int sold[TOTAL_SHOWS] = {0};
    int revenue[TOTAL_SHOWS] = {0};
    int bk[MAX_BOOKINGS + 1][3] = {{0}};   /* show, qty, amount */
    int (*priceFn)(int, int) = calcAmount; /* function pointer */
    int choice;

    do
    {
        printf("\n========== THEATRE BOOKING SYSTEM ==========\n"
               " 1. Show list and available seats\n"
               " 2. Book tickets\n"
               " 3. Cancel a booking\n"
               " 4. Show with highest occupancy\n"
               " 5. Revenue of each show\n"
               " 6. Search a movie\n"
               " 7. Daily booking report\n"
               " 8. Exit\n");
        choice = readInt("Enter your choice", 1, EXIT_CHOICE);
        switch (choice)
        {
        case 1:
            displayShows(sold, TOTAL_SHOWS);
            break;
        case 2:
            bookTickets(seats, sold, revenue, bk, priceFn);
            break;
        case 3:
            cancelTickets(seats, sold, revenue, bk);
            break;
        case 4:
            highestOccupancy(sold, TOTAL_SHOWS);
            break;
        case 5:
            printf("\n%-5s %-14s %-9s %-8s %s\n", "Show", "Movie", "Time", "Tickets", "Revenue (Rs.)");
            printf("Total revenue of all shows: Rs. %d\n", showRevenue(sold, revenue, 0));
            break;
        case 6:
            searchMovie(movieNames, sold);
            break;
        case 7:
            dailyReport(sold, revenue, bk);
            break;
        default:
            break;
        }
    } while (choice != EXIT_CHOICE);
    printf("\nThank you for using the Theatre Booking System. Goodbye!\n");
    return 0;
}
