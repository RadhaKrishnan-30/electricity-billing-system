#include "common.h"

#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int inputLine(const char *prompt, char *buffer, size_t size)
{
    size_t length;
    int ch;

    if (size == 0) {
        return 0;
    }
    fputs(prompt, stdout);
    fflush(stdout);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return 0;
    }
    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Discard input beyond the buffer so the next prompt starts cleanly. */
        }
    }
    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\r') {
        buffer[length - 1] = '\0';
    }
    return 1;
}

int inputInt(const char *prompt, int minimum, int maximum)
{
    char line[128];
    char *end;
    long value;

    for (;;) {
        if (!inputLine(prompt, line, sizeof line)) {
            return -1;
        }
        errno = 0;
        value = strtol(line, &end, 10);
        while (isspace((unsigned char)*end)) {
            ++end;
        }
        if (end != line && *end == '\0' && errno == 0 &&
            value >= minimum && value <= maximum) {
            return (int)value;
        }
        printf("Enter a whole number from %d to %d.\n", minimum, maximum);
    }
}

double inputDouble(const char *prompt, double minimum, double maximum)
{
    char line[128];
    char *end;
    double value;

    for (;;) {
        if (!inputLine(prompt, line, sizeof line)) {
            return -1.0;
        }
        errno = 0;
        value = strtod(line, &end);
        while (isspace((unsigned char)*end)) {
            ++end;
        }
        if (end != line && *end == '\0' && errno == 0 && isfinite(value) &&
            value >= minimum && value <= maximum) {
            return value;
        }
        printf("Enter a value from %.2f to %.2f.\n", minimum, maximum);
    }
}

static void showMenu(void)
{
    puts("\n============================================");
    puts(" ELECTRICITY BILL SYSTEM");
    puts("============================================");
    puts("1. Register consumer");
    puts("2. List consumers");
    puts("3. Record monthly meter reading");
    puts("4. Generate electricity bill");
    puts("5. Monthly billing and high-consumption report");
    puts("0. Exit");
}

int main(void)
{
    Consumer initialRecords[MAX_CONSUMERS];
    int choice;

    (void)loadConsumers(initialRecords, MAX_CONSUMERS);
    printf("Loaded %d consumer record(s).\n", getConsumerCount());

    do {
        showMenu();
        choice = inputInt("Select an option: ", 0, 5);
        switch (choice) {
        case 1:
            registerConsumer();
            break;
        case 2:
            listConsumers();
            break;
        case 3:
            recordMonthlyReading();
            break;
        case 4:
            generateBill();
            break;
        case 5:
            generateReport();
            break;
        case 0:
        default:
            puts("Program closed.");
            break;
        }
    } while (choice > 0);

    return 0;
}
