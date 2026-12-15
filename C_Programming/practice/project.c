/*
 * THEATRE MANAGEMENT SYSTEM
 * -------------------------------------------------------------
 * A menu-driven console program that manages a small theatre:
 *   - 4 movies, each with 3 show slots  -> 12 shows in total
 *   - Each show has a 6 x 8 seat grid (48 seats) split into
 *     3 categories: Silver, Gold, Premium (2 rows each)
 *   - Users can view shows, view seats, book, cancel, search,
 *     check occupancy/revenue and print a daily report.
 *
 * Concepts demonstrated: arrays, pointers, pointer-to-array,
 * function pointers, recursion, static variables, macros,
 * string handling and safe input validation.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ---------------- Configuration constants ---------------- */
#define MOVIES 4                         /* number of movies */
#define SLOTS 3                          /* show timings per movie */
#define TOTAL_SHOWS (MOVIES * SLOTS)     /* 12 shows overall */
#define ROWS 6                           /* seat rows per hall */
#define COLS 8                           /* seats per row */
#define CATEGORIES 3                     /* Silver, Gold, Premium */
#define ROWS_PER_CAT (ROWS / CATEGORIES) /* 2 rows per category */
#define CAPACITY (ROWS * COLS)           /* 48 seats per show */
#define MAX_TICKETS 6                    /* max tickets in one booking */
#define GROUP_MIN 4                      /* group discount starts at 4 tickets */
#define MAX_BOOKINGS 100                 /* max bookings per day */
#define BOOKING_BASE 1000                /* booking IDs start from 1001 */
#define EXIT_CHOICE 9                    /* menu option that quits */

/* Show IDs run 0..11. Show id / 3 gives the movie index and
 * id % 3 gives the slot index. These macros hide that arithmetic. */
#define MOVIE_OF(id) movieNames[(id) / SLOTS]
#define TIME_OF(id) showTimes[(id) / SLOTS][(id) % SLOTS]

/* ---------------- Function prototypes ---------------- */
/* Input helpers */
int readLine(char *buf, int size);
int readInt(const char *label, int lo, int hi);
int containsIgnoreCase(const char *text, const char *key);
/* Pricing */
int silverPrice(int n);
int goldPrice(int n);
int premiumPrice(int n);
void printPriceRow(const char *name, int (*calc)(int));
void printPriceList(void);
/* Booking bookkeeping */
int nextBookingId(void);
void updateTotals(int *sold, int *money, int dTickets, int dAmount);
/* Seat/array utilities (several are recursive) */
int freeInRow(const int *row, int col);
int freeInCategory(int layout[][COLS], int cat);
int maxIndex(const int arr[], int n);
int sumArray(const int arr[], int n);
int allocateSeats(int layout[][COLS], int cat, int qty, int id, int pos[]);
int releaseSeats(int layout[][COLS], int id);
void displaySeats(int layout[][COLS]);
int searchMovie(const char **names, int n, const char *key, const char **match);
int chooseShow(void);
/* Menu actions */
void printMenu(void);
void listShows(void);
void viewSeats(void);
void bookTickets(void);
void cancelTickets(void);
void highestOccupancy(void);
void showRevenue(void);
void searchAndShow(void);
void dailyReport(void);

/* ---------------- Global data ---------------- */
/* Movie names; index = movie number */
const char *movieNames[MOVIES] = {"Interstellar", "Inception", "Dangal", "RRR"};

/* showTimes[movie][slot] -> time string for that movie's slot */
const char *showTimes[MOVIES][SLOTS] = {
    {"10:00 AM", "02:00 PM", "07:00 PM"}, {"11:00 AM", "03:00 PM", "08:00 PM"}, {"09:30 AM", "01:30 PM", "06:30 PM"}, {"12:00 PM", "04:30 PM", "09:30 PM"}};

const char *categoryNames[CATEGORIES] = {"Silver", "Gold", "Premium"};

/* Array of function pointers: priceFn[cat](qty) calls the right
 * pricing function for the chosen category without if/switch. */
int (*priceFn[CATEGORIES])(int) = {silverPrice, goldPrice, premiumPrice};

/* seats[show][row][col]: 0 = free, otherwise holds the booking ID
 * that occupies the seat (so a booking can be found and cancelled). */
int seats[TOTAL_SHOWS][ROWS][COLS];

/* Booking records, indexed by (bookingId - BOOKING_BASE).
 * Index 0 is unused so IDs 1001..1100 map to 1..100. */
int bkShow[MAX_BOOKINGS + 1];   /* which show was booked */
int bkQty[MAX_BOOKINGS + 1];    /* tickets in booking (0 = cancelled/unused) */
int bkAmount[MAX_BOOKINGS + 1]; /* amount paid */

/* Per-show running totals; 'static' limits them to this file. */
static int ticketsSold[TOTAL_SHOWS];
static int revenue[TOTAL_SHOWS];

/* ================= INPUT HELPERS ================= */

/* Reads one line safely into buf (max size-1 chars).
 * Returns 1 on success, 0 if input has ended (EOF).
 * Extra characters beyond the buffer are discarded so they
 * don't leak into the next read. */
int readLine(char *buf, int size)
{
    int ch;
    if (fgets(buf, size, stdin) == NULL)
        return 0;
    /* No newline found => line was longer than buffer; flush the rest */
    if (strchr(buf, '\n') == NULL)
    {
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }
    }
    buf[strcspn(buf, "\n")] = '\0'; /* strip the trailing newline */
    return 1;
}

/* Keeps asking until the user enters an integer within [lo, hi].
 * Uses strtol (instead of scanf) so letters or junk like "5abc"
 * are detected and rejected. Exits cleanly if input is closed. */
int readInt(const char *label, int lo, int hi)
{
    char line[32], *end;
    long value;
    for (;;)
    {
        printf("%s [%d-%d]: ", label, lo, hi);
        fflush(stdout);
        if (!readLine(line, sizeof line))
        {
            printf("\nInput closed. Exiting.\n");
            exit(0);
        }
        value = strtol(line, &end, 10); /* 'end' points past the parsed digits */
        if (end != line)
        { /* at least one digit was read */
            while (*end == ' ')
                end++; /* allow trailing spaces */
            if (*end == '\0' && value >= lo && value <= hi)
                return (int)value;
        }
        printf("  Invalid input! Please enter a number from %d to %d.\n", lo, hi);
    }
}

/* Case-insensitive substring check: returns 1 if 'key' occurs
 * anywhere inside 'text'. (Like strstr, but ignores case.) */
int containsIgnoreCase(const char *text, const char *key)
{
    size_t i, n = strlen(key);
    for (; *text != '\0'; text++)
    { /* try every starting position */
        i = 0;
        /* count how many characters match from this position */
        while (i < n && text[i] != '\0' && tolower((unsigned char)text[i]) == tolower((unsigned char)key[i]))
            i++;
        if (i == n)
            return 1; /* whole key matched */
    }
    return 0;
}

/* ================= PRICING ================= */

/* Silver: flat Rs. 120 per ticket, no discount */
int silverPrice(int n) { return n * 120; }
/* Gold: Rs. 200 each; 5% off when buying GROUP_MIN or more
 * (integer math: x * 95 / 100 = 95% of x) */
int goldPrice(int n) { return (n >= GROUP_MIN) ? n * 200 * 95 / 100 : n * 200; }
/* Premium: Rs. 300 each; 10% off for GROUP_MIN or more */
int premiumPrice(int n) { return (n >= GROUP_MIN) ? n * 300 * 90 / 100 : n * 300; }

/* Prints one row of the price table by calling the supplied
 * pricing function (passed as a function pointer) for 1..6 tickets. */
void printPriceRow(const char *name, int (*calc)(int))
{
    int n;
    printf("  %-8s", name);
    for (n = 1; n <= MAX_TICKETS; n++)
        printf("%7d", calc(n));
    printf("\n");
}

/* Prints the full price table: one row for each category */
void printPriceList(void)
{
    int n, c;
    printf("\n  Price list in Rs. (Gold 5%% and Premium 10%% off for %d+ tickets)\n  %-8s", GROUP_MIN, "Tickets");
    for (n = 1; n <= MAX_TICKETS; n++)
        printf("%7d", n);
    printf("\n");
    for (c = 0; c < CATEGORIES; c++)
        printPriceRow(categoryNames[c], priceFn[c]);
}

/* ================= BOOKING BOOKKEEPING ================= */

/* Returns the next unique booking ID (1001, 1002, ...).
 * 'static' keeps lastId alive between calls.
 * Returns -1 once the daily limit of bookings is reached. */
int nextBookingId(void)
{
    static int lastId = BOOKING_BASE;
    return (lastId < BOOKING_BASE + MAX_BOOKINGS) ? ++lastId : -1;
}

/* Adds (or subtracts, if negative) tickets and money to a show's
 * totals via pointers. Used for both booking and cancellation. */
void updateTotals(int *sold, int *money, int dTickets, int dAmount)
{
    *sold += dTickets;
    *money += dAmount;
}

/* ================= SEAT / ARRAY UTILITIES ================= */

/* RECURSIVE: counts free (0) seats in one row from column 'col'
 * onward. Base case: past the last column -> 0.
 * (*(row + col) is pointer notation for row[col].) */
int freeInRow(const int *row, int col)
{
    if (col == COLS)
        return 0;
    return (*(row + col) == 0) + freeInRow(row, col + 1);
}

/* Counts free seats in one category (a block of ROWS_PER_CAT rows).
 * cat 0 = rows 0-1, cat 1 = rows 2-3, cat 2 = rows 4-5. */
int freeInCategory(int layout[][COLS], int cat)
{
    int r, total = 0;
    for (r = cat * ROWS_PER_CAT; r < (cat + 1) * ROWS_PER_CAT; r++)
        total += freeInRow(layout[r], 0);
    return total;
}

/* RECURSIVE: returns the index of the largest element among the
 * first n elements. Finds the best of the first n-1, then compares
 * it with the last one. On ties the earlier index wins. */
int maxIndex(const int arr[], int n)
{
    int best;
    if (n == 1)
        return 0; /* base case: single element */
    best = maxIndex(arr, n - 1);
    return (arr[n - 1] > arr[best]) ? n - 1 : best;
}

/* RECURSIVE: sum of the first n elements of arr */
int sumArray(const int arr[], int n)
{
    return (n == 0) ? 0 : arr[n - 1] + sumArray(arr, n - 1);
}

/* Books 'qty' free seats of category 'cat' by writing the booking
 * ID into the seat grid (first free seats, row by row).
 * pos[] receives each seat as row*COLS + col so the caller can
 * print labels like "A3". Returns how many seats were assigned.
 * Uses pointer arithmetic: *(layout + r) is the row r. */
int allocateSeats(int layout[][COLS], int cat, int qty, int id, int pos[])
{
    int r, c, got = 0, *seat;
    for (r = cat * ROWS_PER_CAT; r < (cat + 1) * ROWS_PER_CAT; r++)
    {
        seat = *(layout + r); /* pointer to start of row r */
        for (c = 0; c < COLS && got < qty; c++)
            if (*(seat + c) == 0)
            {                                  /* free seat found */
                *(seat + c) = id;              /* mark as taken by this booking */
                *(pos + got++) = r * COLS + c; /* remember its position */
            }
    }
    return got;
}

/* Frees every seat that holds booking 'id' (used on cancellation).
 * Returns the number of seats released. */
int releaseSeats(int layout[][COLS], int id)
{
    int r, c, freed = 0;
    for (r = 0; r < ROWS; r++)
        for (c = 0; c < COLS; c++)
            if (*(*(layout + r) + c) == id)
            {
                *(*(layout + r) + c) = 0;
                freed++;
            }
    return freed;
}

/* Draws the seat map of one show: [ ] = free, [X] = booked.
 * 'row' is a pointer to an array of COLS ints, so it walks the
 * grid one whole row at a time. */
void displaySeats(int layout[][COLS])
{
    int (*row)[COLS];
    int r, c;
    printf("\n                      [ SCREEN ]\n           ");
    for (c = 1; c <= COLS; c++)
        printf(" %d  ", c); /* column numbers */
    printf("\n");
    for (row = layout; row < layout + ROWS; row++)
    {
        r = (int)(row - layout); /* current row index */
        /* row letter (A..F) and its category name */
        printf(" %c %-8s", 'A' + r, categoryNames[r / ROWS_PER_CAT]);
        for (c = 0; c < COLS; c++)
            printf("[%c] ", (*row)[c] ? 'X' : ' ');
        printf("\n");
    }
    printf("  [ ] free   [X] booked\n");
}

/* Searches names[0..n-1] for the first movie containing 'key'.
 * Returns its index (relative to 'names') and stores the matching
 * name in *match; returns -1 if nothing matches. */
int searchMovie(const char **names, int n, const char *key, const char **match)
{
    int i;
    for (i = 0; i < n; i++)
        if (containsIgnoreCase(*(names + i), key))
        {
            *match = *(names + i);
            return i;
        }
    return -1;
}

/* ================= MENU ACTIONS ================= */

/* Menu 1: lists all 12 shows with free seats (total and per
 * category) and marks sold-out shows as HOUSEFULL. */
void listShows(void)
{
    int id, c;
    printf("\n%-5s %-14s %-9s %s\n", "Show", "Movie", "Time", "Free seats (Silver/Gold/Premium)");
    for (id = 0; id < TOTAL_SHOWS; id++)
    {
        printf("%-5d %-14s %-9s %2d (", id + 1, MOVIE_OF(id), TIME_OF(id), CAPACITY - ticketsSold[id]);
        for (c = 0; c < CATEGORIES; c++)
            printf("%d%s", freeInCategory(seats[id], c), (c < CATEGORIES - 1) ? "/" : ")");
        printf("%s\n", (ticketsSold[id] == CAPACITY) ? "  HOUSEFULL" : "");
    }
}

/* Shows the list and asks the user to pick a show.
 * Returns a 0-based show index (user types 1-12). */
int chooseShow(void)
{
    listShows();
    return readInt("Enter show number", 1, TOTAL_SHOWS) - 1;
}

/* Menu 2: displays the seat layout of the chosen show */
void viewSeats(void)
{
    int show = chooseShow();
    printf("\n%s - %s", MOVIE_OF(show), TIME_OF(show));
    displaySeats(seats[show]);
    printf("  Free seats: %d of %d\n", CAPACITY - ticketsSold[show], CAPACITY);
}

/* Menu 3: full booking flow -
 * choose show -> choose category -> choose quantity -> confirm ->
 * assign seats -> save booking record -> print ticket details. */
void bookTickets(void)
{
    int show, cat, avail, qty, amount, id, k, i, pos[MAX_TICKETS];
    show = chooseShow();
    if (ticketsSold[show] == CAPACITY)
    {
        printf("  Sorry, this show is housefull!\n");
        return;
    }
    displaySeats(seats[show]);
    printPriceList();
    cat = readInt("Seat category (1=Silver 2=Gold 3=Premium)", 1, CATEGORIES) - 1;
    avail = freeInCategory(seats[show], cat);
    if (avail == 0)
    {
        printf("  No %s seats are left in this show.\n", categoryNames[cat]);
        return;
    }
    qty = readInt("Number of tickets", 1, MAX_TICKETS);
    if (qty > avail)
    { /* not enough seats left in that category */
        printf("  Only %d %s seat(s) left - cannot book %d tickets.\n", avail, categoryNames[cat], qty);
        return;
    }
    amount = priceFn[cat](qty); /* call correct pricing function via pointer */
    printf("  %d x %s ticket(s) = Rs. %d\n", qty, categoryNames[cat], amount);
    if (readInt("Confirm booking (1=Yes, 0=No)", 0, 1) == 0)
    {
        printf("  Booking discarded.\n");
        return;
    }
    if ((id = nextBookingId()) < 0)
    {
        printf("  Daily booking limit reached.\n");
        return;
    }
    allocateSeats(seats[show], cat, qty, id, pos);                 /* mark seats */
    updateTotals(&ticketsSold[show], &revenue[show], qty, amount); /* update stats */
    k = id - BOOKING_BASE;                                         /* record index */
    bkShow[k] = show;
    bkQty[k] = qty;
    bkAmount[k] = amount;
    printf("\n  ***** BOOKING CONFIRMED - ID %d *****\n  %s | %s | Seats:", id, MOVIE_OF(show), TIME_OF(show));
    /* convert stored position back to a label, e.g. 8 -> row B, seat 1 */
    for (i = 0; i < qty; i++)
        printf(" %c%d", 'A' + pos[i] / COLS, pos[i] % COLS + 1);
    printf("\n  Amount paid: Rs. %d\n", amount);
}

/* Menu 4: cancels a booking by ID - frees its seats, reverses
 * the ticket count and revenue, and marks the record inactive. */
void cancelTickets(void)
{
    int id, k, show, freed;
    id = readInt("Enter booking ID to cancel", BOOKING_BASE + 1, BOOKING_BASE + MAX_BOOKINGS);
    k = id - BOOKING_BASE;
    /* bkQty == 0 means the ID was never used or is already cancelled */
    if (bkQty[k] == 0)
    {
        printf("  No active booking with ID %d (unknown or already cancelled).\n", id);
        return;
    }
    show = bkShow[k];
    freed = releaseSeats(seats[show], id);
    updateTotals(&ticketsSold[show], &revenue[show], -freed, -bkAmount[k]); /* subtract */
    bkQty[k] = 0;                                                           /* mark as cancelled (bkAmount is kept for the report) */
    printf("  Booking %d cancelled: %d seat(s) released, refund Rs. %d.\n", id, freed, bkAmount[k]);
}

/* Menu 5: finds the show(s) with the most tickets sold.
 * Prints every show that ties for the maximum. */
void highestOccupancy(void)
{
    int id, best = maxIndex(ticketsSold, TOTAL_SHOWS);
    if (ticketsSold[best] == 0)
    {
        printf("  No tickets have been booked yet.\n");
        return;
    }
    printf("\n  Highest occupancy:\n");
    for (id = 0; id < TOTAL_SHOWS; id++)
        if (ticketsSold[id] == ticketsSold[best])
            printf("  Show %d: %s at %s - %d/%d seats (%.1f%%)\n", id + 1, MOVIE_OF(id), TIME_OF(id),
                   ticketsSold[id], CAPACITY, 100.0 * ticketsSold[id] / CAPACITY);
}

/* Menu 6: table of tickets sold and revenue for every show,
 * followed by the grand total. */
void showRevenue(void)
{
    int id;
    printf("\n%-5s %-14s %-9s %-8s %s\n", "Show", "Movie", "Time", "Tickets", "Revenue (Rs.)");
    for (id = 0; id < TOTAL_SHOWS; id++)
        printf("%-5d %-14s %-9s %-8d %d\n", id + 1, MOVIE_OF(id), TIME_OF(id), ticketsSold[id], revenue[id]);
    printf("Total revenue of all shows: Rs. %d\n", sumArray(revenue, TOTAL_SHOWS));
}

/* Menu 7: searches movies by full or partial name (case-insensitive)
 * and lists the shows with free seats for every match. */
void searchAndShow(void)
{
    char key[40], *k;
    const char *found;
    int from = 0, idx, hits = 0, s, id;
    size_t len;
    printf("Enter movie name (or part of it): ");
    fflush(stdout);
    if (!readLine(key, sizeof key))
        key[0] = '\0';
    k = key + strspn(key, " "); /* skip leading spaces */
    len = strlen(k);
    while (len > 0 && k[len - 1] == ' ')
        k[--len] = '\0'; /* trim trailing spaces */
    if (len == 0)
    {
        printf("  Search text cannot be empty.\n");
        return;
    }
    /* Keep searching the remaining movies after each hit, so a key
     * matching several movies (e.g. "in") reports all of them.
     * searchMovie returns an index relative to movieNames + from,
     * so 'from' is added back to get the real movie index. */
    while (from < MOVIES && (idx = searchMovie(movieNames + from, MOVIES - from, k, &found)) >= 0)
    {
        idx += from;
        hits++;
        printf("\n  %s - available shows:\n", found);
        for (s = 0; s < SLOTS; s++)
        {
            id = idx * SLOTS + s; /* show id for this slot */
            printf("    Show %-2d  %-9s  free seats: %d\n", id + 1, TIME_OF(id), CAPACITY - ticketsSold[id]);
        }
        from = idx + 1; /* continue after this match */
    }
    if (hits == 0)
        printf("  No movie found matching \"%s\".\n", k);
}

/* Menu 8: end-of-day summary - per-movie tickets/revenue, number
 * of bookings (active vs cancelled), overall occupancy, total
 * revenue and the busiest show(s). */
void dailyReport(void)
{
    static int reportNo = 0; /* counts how many reports were printed */
    int m, s, k, tickets, money, issued = 0, active = 0;
    printf("\n=========== DAILY BOOKING REPORT #%d ===========\n", ++reportNo);
    printf("%-14s %8s %15s\n", "Movie", "Tickets", "Revenue (Rs.)");
    for (m = 0; m < MOVIES; m++)
    {
        tickets = money = 0;
        /* add up the 3 slots of this movie */
        for (s = 0; s < SLOTS; s++)
        {
            tickets += ticketsSold[m * SLOTS + s];
            money += revenue[m * SLOTS + s];
        }
        printf("%-14s %8d %15d\n", movieNames[m], tickets, money);
    }
    /* A booking was "issued" if it ever had an amount; it is "active"
     * if it still has tickets (cancelled ones have qty reset to 0). */
    for (k = 1; k <= MAX_BOOKINGS; k++)
    {
        if (bkAmount[k] > 0)
            issued++;
        if (bkQty[k] > 0)
            active++;
    }
    tickets = sumArray(ticketsSold, TOTAL_SHOWS);
    printf("Bookings made: %d  (active %d, cancelled %d)\n", issued, active, issued - active);
    printf("Tickets sold : %d  (overall occupancy %.1f%%)\n", tickets, 100.0 * tickets / (TOTAL_SHOWS * CAPACITY));
    printf("Total revenue: Rs. %d\n", sumArray(revenue, TOTAL_SHOWS));
    highestOccupancy();
}

/* Prints the main menu (one printf; adjacent string literals
 * are joined by the compiler) */
void printMenu(void)
{
    printf("\n========== THEATRE MANAGEMENT SYSTEM ==========\n"
           " 1. Show list and available seats\n"
           " 2. Display seat layout of a show\n"
           " 3. Book tickets\n"
           " 4. Cancel a booking\n"
           " 5. Show with highest occupancy\n"
           " 6. Revenue of each show\n"
           " 7. Search a movie\n"
           " 8. Daily booking report\n"
           " 9. Exit\n");
}

/* ================= MAIN ================= */
int main(void)
{
    /* Table of function pointers: menu option N runs menuAction[N-1].
     * This replaces a long switch statement. */
    void (*menuAction[])(void) = {listShows, viewSeats, bookTickets, cancelTickets,
                                  highestOccupancy, showRevenue, searchAndShow, dailyReport};
    int choice;
    do
    {
        printMenu();
        choice = readInt("Enter your choice", 1, EXIT_CHOICE);
        if (choice != EXIT_CHOICE)
            menuAction[choice - 1](); /* call chosen function */
    } while (choice != EXIT_CHOICE); /* repeat until user picks Exit */
    printf("\nThank you for using the Theatre Management System. Goodbye!\n");
    return 0;
}