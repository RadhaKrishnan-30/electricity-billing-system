#include "common.h"

#include <stdio.h>

int loadReadings(MeterReading records[], int capacity)
{
    FILE *file;
    int count = 0;

    if (records == NULL || capacity <= 0) {
        return 0;
    }
    file = fopen(READING_FILE, "rb");
    if (file == NULL) {
        return 0;
    }
    while (count < capacity && fread(&records[count], sizeof records[count], 1, file) == 1) {
        ++count;
    }
    fclose(file);
    return count;
}

double calculateUnits(const MeterReading *reading)
{
    if (reading == NULL || reading->currentReading < reading->previousReading) {
        return -1.0;
    }
    return reading->currentReading - reading->previousReading;
}

static int isLaterPeriod(const MeterReading *left, const MeterReading *right)
{
    return left->year > right->year || (left->year == right->year && left->month > right->month);
}

static void logReading(const MeterReading *reading)
{
    FILE *file = fopen(AUDIT_FILE, "a");
    if (file != NULL) {
        fprintf(file, "Reading saved: consumer=%d, period=%04d-%02d, units=%.2f\n",
                reading->consumerId, reading->year, reading->month, reading->units);
        fclose(file);
    }
}

void recordMonthlyReading(void)
{
    Consumer consumer;
    MeterReading records[MAX_READINGS];
    MeterReading reading;
    int id = inputInt("Consumer ID: ", 1, 99999999);
    int count;
    int latest = -1;

    if (id < 1) {
        return;
    }
    if (!findConsumer(id, &consumer)) {
        puts("Consumer ID was not found. Register the consumer first.");
        return;
    }
    count = loadReadings(records, MAX_READINGS);
    reading.consumerId = id;
    reading.month = inputInt("Billing month (1-12): ", 1, 12);
    reading.year = inputInt("Billing year: ", 2000, 2100);
    if (reading.year < 2000) {
        return;
    }

    for (register int index = 0; index < count; ++index) {
        if (records[index].consumerId == id &&
            (latest < 0 || isLaterPeriod(&records[index], &records[latest]))) {
            latest = index;
        }
    }
    if (latest >= 0 && !isLaterPeriod(&reading, &records[latest])) {
        puts("A reading already exists for this or a later month. Enter the next billing period.");
        return;
    }

    if (latest >= 0) {
        reading.previousReading = records[latest].currentReading;
        printf("Previous meter reading: %.2f (from the latest saved month)\n", reading.previousReading);
    } else {
        reading.previousReading = inputDouble("Initial previous meter reading: ", 0.0, 1000000000.0);
        if (reading.previousReading < 0.0) {
            return;
        }
    }
    reading.currentReading = inputDouble("Current meter reading: ", reading.previousReading, 1000000000.0);
    if (reading.currentReading < reading.previousReading) {
        return;
    }
    reading.units = calculateUnits(&reading);
    if (reading.units < 0.0) {
        puts("Current meter reading cannot be lower than the previous reading.");
        return;
    }

    {
        FILE *file = fopen(READING_FILE, "ab");
        int saved;
        if (file == NULL) {
            puts("Could not open the meter reading file.");
            return;
        }
        saved = (int)fwrite(&reading, sizeof reading, 1, file);
        fclose(file);
        if (saved != 1) {
            puts("Could not save the meter reading.");
            return;
        }
    }
    logReading(&reading);
    printf("Reading saved: %.2f units for consumer %d, %02d/%d.\n",
           reading.units, reading.consumerId, reading.month, reading.year);
}
