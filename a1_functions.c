/*
 * Name: Muhammad Shayan
 * Student ID: [Redacted]
 * Date: October 2nd, 2026
 * Assignment: CIS*2520 F26 Assignment 1 - Rental Car Linked Lists
 *
 * a1_functions.c: the linked list functions used by main() in a1.c.
 * Do NOT change the names, parameters or return types of the functions below.
 * You may add helper functions. A helper called by any function in this file
 * must be defined (and declared, if needed) in this file, not in a1.c or a1.h.
 * Note: strcasecmp() is not part of C99. To compare plates without regard to
 * case, compare them character by character with toupper() (from ctype.h).
 */

#include "a1.h"
#include <ctype.h>

/*
 * Helper: compares two plates ignoring case, character by character.
 * Returns true if they are the same plate, false otherwise.
 */
static bool same_plate(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (toupper((unsigned char)*a) != toupper((unsigned char)*b))
            return false;
        a++;
        b++;
    }
    return *a == *b;
}

/* Displays the primary user interface. This is already done for you. */
void prompt(void) {

  printf("1. Add a new car to the available-for-rent list,\n");
  printf("2. Add a returned car to the available-for-rent list,\n");
  printf("3. Add a returned car to the repair list,\n");
  printf("4. Transfer a car from the repair list to the available-for-rent list,\n");
  printf("5. Rent the first available car,\n");
  printf("6. Print all the lists,\n");
  printf("7. Quit.\n");
  printf("Enter your choice: ");
}

/**
 * Adds a new car at the END of the list. It does not sort the list and does
 * not check for duplicate plates (the caller does that).
 * @param head Pointer to the head of the list (*head is NULL for an empty list).
 * @param plate Character array containing the car's plate number (copied into the new node).
 * @param mileage Integer representing the car's mileage.
 * @param return_date Integer in yymmdd format, or NO_RETURN_DATE (-1) if the car has none.
 * @return Pointer to the newly added car, or NULL if memory could not be allocated.
 */

/*
 * I create a new car node dynamically so that the linked list can grow.
 * If memory allocation fails, there is no node to add to the list.
 * The new node stores the plate, mileage, and return date provided.
 * I initialize its next pointer to NULL because it will become the last node.
 * I then walk through the list and connect the new node at the end.
 */
struct car * insert_to_list(struct car ** head, char plate[], int mileage, int return_date) {
    struct car *new_car = malloc(sizeof(struct car));
    struct car **pp = head;
    int i;

    if (new_car == NULL)
        return NULL;

    /* copy the plate as given (main() already made it upper case) */
    for (i = 0; i < MAX_PLATE_LEN && plate[i] != '\0'; i++)
        new_car->plate[i] = plate[i];
    new_car->plate[i] = '\0';
    new_car->mileage = mileage;
    new_car->return_date = return_date;
    new_car->next = NULL;

    while (*pp != NULL)
        pp = &(*pp)->next;
    *pp = new_car;
    return new_car;
}

/**
 * Prints all the cars in the list, one car per line, in this format:
 *     Plate: ABC123, Mileage: 10000
 *     Plate: JKL890, Mileage: 98000, Return date: 26/10/05
 * The return date (printed with date()) is shown only if the car has one.
 * An empty list prints the single line:  (empty)
 * @param head Pointer to the head of the list.
 */

/*
 * I first check whether the list is empty so that the required empty
 * message can be printed instead of printing nothing at all.
 * For a non-empty list, I visit each car one at a time using its next pointer.
 * Every car displays its plate and current mileage in the required format.
 * A return date is printed only when the car actually has one stored.
 * The loop continues until the final node has been reached.
 */
void print_list(struct car *head) {
    if (head == NULL)
        printf("(empty)\n");

    for (; head != NULL; head = head->next) {
        printf("Plate: %s, Mileage: %d", head->plate, head->mileage);
        if (head->return_date != NO_RETURN_DATE) {
            printf(", Return date: ");
            date(head->return_date);
        }
        printf("\n");
    }
}

/**
 * Checks if a plate is already in the list. The comparison ignores case:
 * "abc123" and "ABC123" are the same plate.
 * @param head Pointer to the head of the list.
 * @param plate Character array containing the plate number to look for.
 * @return true if the plate is found, false otherwise (including an empty list).
 */

/*
 * I start at the head of the list and examine every car in order.
 * Each stored plate is compared with the requested plate without case
 * sensitivity so that upper and lower case letters are treated equally.
 * If a matching plate is found, the function immediately returns true.
 * If the end of the list is reached without a match, the plate is not present.
 */
bool is_plate_in_list(struct car *head, char plate[]) {
    for (; head != NULL; head = head->next)
        if (same_plate(head->plate, plate))
            return true;
    return false;
}

/**
 * Swaps the data of two cars in the list.
 * @param a Pointer to the first car.
 * @param b Pointer to the second car.
 * Swaps the plate, mileage and return date of the two cars. The next
 * pointers are not changed.
 */

/*
 * I use a temporary plate array so that the two plate strings can be exchanged.
 * The mileage values are then swapped using a temporary integer variable.
 * The return dates are also exchanged using the same temporary variable.
 * Only the data stored inside each node is changed during this operation.
 * The next pointers are deliberately left unchanged so the list links remain intact.
 */
void swap(struct car *a, struct car *b) {
    char tmp_plate[MAX_PLATE_LEN + 1];
    int tmp;

    strcpy(tmp_plate, a->plate);
    strcpy(a->plate, b->plate);
    strcpy(b->plate, tmp_plate);

    tmp = a->mileage;
    a->mileage = b->mileage;
    b->mileage = tmp;

    tmp = a->return_date;
    a->return_date = b->return_date;
    b->return_date = tmp;
}

/**
 * Sorts the list in ascending order.
 * @param head Pointer to the head of the list.
 * @param sort_by_mileage If true, sort by mileage (least miles first).
 * @param sort_by_return_date If true (and sort_by_mileage is false), sort by
 *        return date (earliest first).
 * If both are false the list is not changed. Cars with an equal key keep
 * their current order. An empty list or a list with one car is fine.
 * (Bubble sort: neighbours are swapped only when strictly out of order, so
 * the sort is stable.)
 */

/*
 * I use bubble sort because the list is linked and neighbouring nodes can be
 * compared without needing to move the actual node pointers around.
 * Each pass compares neighbouring cars using either mileage or return date.
 * A swap only happens when the first value is strictly greater than the second.
 * This keeps cars with equal sorting values in their original relative order.
 * The passes continue until a complete pass makes no swaps.
 */
void sort_list(struct car **head, bool sort_by_mileage, bool sort_by_return_date) {
    struct car *p;
    bool swapped, out_of_order;

    if (*head == NULL || (!sort_by_mileage && !sort_by_return_date))
        return;

    do {
        swapped = false;
        for (p = *head; p->next != NULL; p = p->next) {
            if (sort_by_mileage)
                out_of_order = p->mileage > p->next->mileage;
            else
                out_of_order = p->return_date > p->next->return_date;

            if (out_of_order) {
                swap(p, p->next);
                swapped = true;
            }
        }
    } while (swapped);
}

/**
 * Removes a car from the list by its plate number (case is ignored).
 * The car is unlinked from the list but NOT freed: the caller becomes the
 * owner of the returned node and must free it when done.
 * @param head Pointer to the head of the list.
 * @param plate Character array containing the plate number.
 * @return Pointer to the removed car, or NULL if the plate is not in the list.
 */

/*
 * I use a pointer-to-pointer so that removing the first node is handled
 * in the same way as removing a node somewhere in the middle of the list.
 * I search through the list using the case-insensitive plate comparison.
 * Once the matching node is found, its previous link is changed to skip it.
 * The removed node is disconnected by setting its next pointer to NULL.
 * The node is returned without being freed so the caller can manage it.
 */
struct car * remove_car_from_list(struct car **head, char plate[]) {
    struct car **pp = head;
    struct car *found;

    while (*pp != NULL && !same_plate((*pp)->plate, plate))
        pp = &(*pp)->next;

    found = *pp;
    if (found != NULL) {
        *pp = found->next;
        found->next = NULL;
    }

    return found;
}

/**
 * Removes the first car from the list. The car is unlinked but NOT freed:
 * the caller must free it.
 * @param head Pointer to the head of the list.
 * @return Pointer to the removed car, or NULL if the list is empty.
 */

/*
 * I save the current head pointer before changing the list.
 * If the list is empty, the saved pointer is NULL and nothing is changed.
 * Otherwise, the second node becomes the new head of the list.
 * I disconnect the removed node by setting its next pointer to NULL.
 * The removed node is returned so the caller can either reuse or free it.
 */
struct car * remove_first_from_list(struct car **head) {
    struct car *first = *head;

    if (first != NULL) {
        *head = first->next;
        first->next = NULL;
    }

    return first;
}

/**
 * Calculates the rental charge for a returned car.
 * The distance driven is final_mileage - initial_mileage (in km).
 * The charge is $80.00 for up to 200 km, plus $0.15 for each km beyond 200.
 * (The function name says "profit"; it returns the charge for the customer.)
 * @param initial_mileage Integer representing the car's mileage before the rental.
 * @param final_mileage Integer representing the car's mileage when it is returned.
 * @return Double value representing the charge in dollars.
 */

/*
 * I first calculate the number of kilometres driven during the rental.
 * A distance of 200 km or less uses the fixed $80.00 rental charge.
 * When the distance is greater than 200 km, only the extra kilometres
 * are charged at fifteen cents each on top of the base charge.
 * The function returns the resulting value as a double for the dollar amount.
 * The mileage values are supplied by the caller after validating the input.
 */
double profit_calculator(int initial_mileage, int final_mileage) {
    int distance = final_mileage - initial_mileage;

    if (distance <= 200)
        return 80.00;

    return 80.00 + 0.15 * (distance - 200);
}

/**
 * Writes the list of cars to a text file, one car per line, in the format:
 *     plate,mileage,return_date
 * The return date is written as six digits (e.g. 050101) or as -1 if the car
 * has none. An existing file is overwritten. An empty list gives an empty file.
 * @param filename Character array with the file name.
 * @param head Pointer to the head of the list.
 */

/*
 * I open the requested file in write mode, which replaces its previous contents.
 * If the file cannot be opened, I print an error and leave the list unchanged.
 * Each car is then written as one line containing its plate, mileage and date.
 * Dates use six digits so that leading zeroes are preserved in the file.
 * Cars without a return date use the required NO_RETURN_DATE value of -1.
 */
void write_list_to_file(char *filename, struct car *head) {
    FILE *fp = fopen(filename, "w");

    if (fp == NULL) {
        printf("Error: could not write to %s.\n", filename);
        return;
    }

    for (; head != NULL; head = head->next) {
        if (head->return_date == NO_RETURN_DATE)
            fprintf(fp, "%s,%d,-1\n", head->plate, head->mileage);
        else
            fprintf(fp, "%s,%d,%06d\n", head->plate, head->mileage,
                    head->return_date);
    }

    fclose(fp);
}

/**
 * Reads cars from a text file (format: plate,mileage,return_date) and adds
 * each one at the END of the list, in the order they appear in the file (no
 * sorting). If the file cannot be opened the list is left unchanged.
 * @param filename Character array with the file name.
 * @param head Pointer to the head of the list.
 */

/*
 * I open the file for reading and process it one line at a time.
 * Each valid line is separated into a plate, mileage, and return date.
 * The plate is converted to uppercase before being stored in the list.
 * I use insert_to_list so each car is appended in the same order as the file.
 * Invalid or unparseable lines are skipped, and the file is closed afterward.
 */
void read_file_into_list(char *filename, struct car **head) {
    FILE *fp = fopen(filename, "r");
    char line[128], plate[MAX_PLATE_LEN + 1];
    int mileage, return_date, i;

    if (fp == NULL)
        return;

    while (fgets(line, sizeof(line), fp) != NULL)
        if (sscanf(line, "%8[^,],%d,%d", plate, &mileage, &return_date) == 3) {
            for (i = 0; plate[i] != '\0'; i++)
                plate[i] = (char)toupper((unsigned char)plate[i]);
            insert_to_list(head, plate, mileage, return_date);
        }

    fclose(fp);
}

/**
 * Prints a date in the format yy/mm/dd, without a newline. For example,
 * 261005 prints 26/10/05 and 050101 prints 05/01/01.
 * @param yymmdd Integer representing the date in yymmdd format.
 */

/*
 * I extract the year by dividing the complete date by 10000.
 * The month is obtained by dividing by 100 and then keeping two digits.
 * The day is obtained from the final two digits of the integer.
 * Each part uses a width of two digits so leading zeroes are displayed.
 * The function does not print a newline because the caller controls formatting.
 */
void date(int yymmdd) {
    printf("%02d/%02d/%02d",
           yymmdd / 10000,
           yymmdd / 100 % 100,
           yymmdd % 100);
}

/**
 * Frees all the memory allocated for the cars in the list and sets *head
 * to NULL.
 * @param head Pointer to the head of the list.
 */

/*
 * I save the next node before freeing the current node so the list can
 * continue to be traversed safely after each free operation.
 * The head pointer is advanced to the saved next node after each deletion.
 * This continues until every dynamically allocated car has been released.
 * At the end, the original head pointer has been updated to NULL.
 * This allows the caller to safely treat the list as empty afterward.
 */
void free_list(struct car **head) {
    struct car *next;

    while (*head != NULL) {
        next = (*head)->next;
        free(*head);
        *head = next;
    }
}
