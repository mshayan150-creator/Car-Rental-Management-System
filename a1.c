/*
 * Name: Muhammad Shayan
 * Student ID: [Redacted]
 * Date: October 2nd, 2026
 * Assignment: CIS*2520 F26 Assignment 1 - Rental Car Linked Lists
 *
 * a1.c: main() with the menu loop, the transaction handlers and the
 * input-checking helpers (these are only used by main()).
 */
#include "a1.h"
#include <ctype.h>

#define LINE_LEN 256
#define MIN_PLATE_LEN 2

/*
 * Read one line from stdin and strip surrounding whitespace.
 * Returns false at end of input (the buffer is then empty).
 */
static bool read_line(char *buf, int size)
{
    size_t len, start = 0;
    int ch;

    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return false;
    }
    len = strlen(buf);
    /* throw away the rest of an overlong line */
    if (len > 0 && buf[len - 1] != '\n' && !feof(stdin))
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
    while (len > 0 && isspace((unsigned char)buf[len - 1]))
        buf[--len] = '\0';
    while (buf[start] != '\0' && isspace((unsigned char)buf[start]))
        start++;
    if (start > 0)
        memmove(buf, buf + start, len - start + 1);
    return true;
}

/* True if s is non-empty and made only of digits. */
static bool all_digits(const char *s)
{
    if (*s == '\0')
        return false;
    for (; *s != '\0'; s++)
        if (!isdigit((unsigned char)*s))
            return false;
    return true;
}

/* Parse a non-negative integer that fits in an int. Returns true if valid. */
static bool parse_number(const char *s, int *out)
{
    long v = 0;

    if (!all_digits(s))
        return false;
    for (; *s != '\0'; s++) {
        v = v * 10 + (*s - '0');
        if (v > 2147483647L)         /* does not fit in an int */
            return false;
    }
    *out = (int)v;
    return true;
}

/* Check the plate (2-8 letters/digits) and convert it to upper case. */
static bool valid_plate(char *plate)
{
    size_t i, len = strlen(plate);

    if (len < MIN_PLATE_LEN || len > MAX_PLATE_LEN)
        return false;
    for (i = 0; i < len; i++)
        if (!isalnum((unsigned char)plate[i]))
            return false;
    for (i = 0; i < len; i++)
        plate[i] = (char)toupper((unsigned char)plate[i]);
    return true;
}

/*
 * Check that a date is written as six digits in yymmdd format.
 * The month must be between 01 and 12.
 * The day must be valid for the selected month.
 * February is allowed 29 days because the year may be a leap year.
 * The validated date is returned in *out.
 */
static bool valid_date(const char *s, int *out)
{
    int month, day, year;
    int days_in_month;

    if (strlen(s) != 6 || !all_digits(s))
        return false;

    year = (s[0] - '0') * 10 + (s[1] - '0');
    month = (s[2] - '0') * 10 + (s[3] - '0');
    day = (s[4] - '0') * 10 + (s[5] - '0');

    if (month < 1 || month > 12)
        return false;

    if (month == 2) {
        if (year % 4 == 0)
            days_in_month = 29;
        else
            days_in_month = 28;
    } else if (month == 4 || month == 6 || month == 9 || month == 11) {
        days_in_month = 30;
    } else {
        days_in_month = 31;
    }

    if (day < 1 || day > days_in_month)
        return false;

    return parse_number(s, out);
}

/* Return the car with this plate, or NULL (the list is not changed). */
static struct car * find_car(struct car *head, const char *plate)
{
    for (; head != NULL; head = head->next)
        if (strcmp(head->plate, plate) == 0)
            return head;
    return NULL;
}

/* Prompt for a plate number. */
static void ask_plate(char *plate)
{
    printf("Enter plate number (2-8 letters or digits): ");
    read_line(plate, LINE_LEN);
}

/* Prompt for a mileage. */
static void ask_mileage(char *mileage)
{
    printf("Enter mileage: ");
    read_line(mileage, LINE_LEN);
}

/* Check the plate format; print the error message if it is wrong. */
static bool check_plate(char *plate)
{
    if (!valid_plate(plate)) {
        printf("Invalid plate number: use 2 to 8 letters and digits only.\n");
        return false;
    }
    return true;
}

/* Transaction 1: add a new car to the available-for-rent list. */
static void add_new_car(struct car **available, struct car **rented,
                        struct car **repair)
{
    char plate[LINE_LEN], mileage_text[LINE_LEN];
    int mileage;

    ask_plate(plate);
    ask_mileage(mileage_text);       /* ask for everything before checking */
    if (!check_plate(plate))
        return;
    if (is_plate_in_list(*available, plate) || is_plate_in_list(*rented, plate)
        || is_plate_in_list(*repair, plate)) {
        printf("Error: plate %s is already in the system.\n", plate);
        return;
    }
    if (!parse_number(mileage_text, &mileage)) {
        printf("Invalid mileage: enter an integer of zero or larger.\n");
        return;
    }
    if (insert_to_list(available, plate, mileage, NO_RETURN_DATE) == NULL) {
        printf("Error: out of memory.\n");
        return;
    }
    sort_list(available, true, false);
    printf("Car %s (%d km) added to the available-for-rent list.\n",
           plate, mileage);
}

/*
 * Transactions 2 and 3: move a returned car from the rented list to the
 * available list (to_repair is false) or to the repair list (to_repair true).
 */
static void return_car(struct car **available, struct car **rented,
                       struct car **repair, bool to_repair)
{
    char plate[LINE_LEN], mileage_text[LINE_LEN];
    int mileage, old_mileage;
    struct car *car, *moved;

    ask_plate(plate);
    ask_mileage(mileage_text);
    if (!check_plate(plate))
        return;
    car = find_car(*rented, plate);
    if (car == NULL) {
        printf("Error: plate %s is not in the rented list.\n", plate);
        return;
    }
    old_mileage = car->mileage;
    if (!parse_number(mileage_text, &mileage) || mileage <= old_mileage) {
        printf("Invalid mileage: must be an integer larger than the "
               "previous mileage (%d).\n", old_mileage);
        return;
    }
    car = remove_car_from_list(rented, plate);
    if (to_repair) {
        moved = insert_to_list(repair, plate, mileage, NO_RETURN_DATE);
    } else {
        moved = insert_to_list(available, plate, mileage, NO_RETURN_DATE);
        sort_list(available, true, false);
    }
    free(car);                       /* the old node is no longer needed */
    if (moved == NULL) {
        printf("Error: out of memory.\n");
        return;
    }
    if (to_repair)
        printf("Car %s moved from the rented list to the repair list.\n",
               plate);
    else
        printf("Car %s moved from the rented list to the "
               "available-for-rent list.\n", plate);
    printf("Charge: $%.2f\n", profit_calculator(old_mileage, mileage));
}

/* Transaction 4: move a car from the repair list to the available list. */
static void repaired_car(struct car **available, struct car **repair)
{
    char plate[LINE_LEN];
    struct car *car;

    ask_plate(plate);
    if (!check_plate(plate))
        return;
    if (!is_plate_in_list(*repair, plate)) {
        printf("Error: plate %s is not in the repair list.\n", plate);
        return;
    }
    car = remove_car_from_list(repair, plate);
    if (insert_to_list(available, car->plate, car->mileage,
                       NO_RETURN_DATE) == NULL)
        printf("Error: out of memory.\n");
    else {
        sort_list(available, true, false);
        printf("Car %s moved from the repair list to the "
               "available-for-rent list.\n", plate);
    }
    free(car);
}

/* Transaction 5: rent the first available car. */
static void rent_car(struct car **available, struct car **rented)
{
    char date_text[LINE_LEN];
    int return_date;
    struct car *car;

    if (*available == NULL) {
        printf("No car is available for rent.\n");
        return;
    }
    printf("Enter expected return date (yymmdd): ");
    read_line(date_text, LINE_LEN);
    if (!valid_date(date_text, &return_date)) {
        printf("Invalid date: enter six digits yymmdd (month 01-12, "
               "day 01-31).\n");
        return;
    }
    car = remove_first_from_list(available);
    if (insert_to_list(rented, car->plate, car->mileage, return_date) == NULL)
        printf("Error: out of memory.\n");
    else {
        sort_list(rented, false, true);
        printf("Car %s moved from the available-for-rent list to the "
               "rented list. Expected return date: ", car->plate);
        date(return_date);
        printf("\n");
    }
    free(car);
}

int main(void)
{
    struct car *available = NULL, *rented = NULL, *repair = NULL;
    char line[LINE_LEN];
    int choice;
    bool running = true;

    /* restore the lists from the files (kept in file order, no sorting) */
    read_file_into_list(AVAILABLE_FILE, &available);
    read_file_into_list(RENTED_FILE, &rented);
    read_file_into_list(REPAIR_FILE, &repair);

    while (running) {
        prompt();
        if (!read_line(line, LINE_LEN))
            choice = 7;                  /* end of input: behave like quit */
        else if (!parse_number(line, &choice))
            choice = 0;                  /* letters, signs, empty line... */

        switch (choice) {
        case 1: add_new_car(&available, &rented, &repair); break;
        case 2: return_car(&available, &rented, &repair, false); break;
        case 3: return_car(&available, &rented, &repair, true); break;
        case 4: repaired_car(&available, &repair); break;
        case 5: rent_car(&available, &rented); break;
        case 6:
            printf("\nAvailable-for-rent list:\n");
            print_list(available);
            printf("\nRented list:\n");
            print_list(rented);
            printf("\nIn-repair list:\n");
            print_list(repair);
            printf("\n");
            break;
        case 7:
            write_list_to_file(AVAILABLE_FILE, available);
            write_list_to_file(RENTED_FILE, rented);
            write_list_to_file(REPAIR_FILE, repair);
            printf("Lists saved to available.txt, rented.txt and "
                   "repair.txt. Goodbye!\n");
            running = false;
            break;
        default:
            printf("Invalid choice: enter a number from 1 to 7.\n");
        }
    }
    free_list(&available);
    free_list(&rented);
    free_list(&repair);
    return 0;
}
