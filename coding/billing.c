#include "common.h"

#include <stdio.h>

double g_rateFirst100 = 1.50;
double g_rateNext200 = 2.50;
double g_rateNext200To500 = 4.00;
double g_rateAbove500 = 6.00;
double g_fixedCharge = 50.00;
double g_taxRate = 0.05;
double g_highConsumptionThreshold = 500.00;

static int loadBills(ElectricityBill records[], int capacity)
{
    FILE *file;
    int count = 0;

    if (records == NULL || capacity <= 0) {
        return 0;
    }
    file = fopen(BILL_FILE, "rb");
    if (file == NULL) {
        return 0;
    }
    while (count < capacity && fread(&records[count], sizeof records[count], 1, file) == 1) {
        ++count;
    }
    fclose(file);
    return count;
}

static int findReadingForPeriod(int consumerId, int month, int year, MeterReading *result)
{
    MeterReading records[MAX_READINGS];
    int count = loadReadings(records, MAX_READINGS);

    for (register int index = 0; index < count; ++index) {
        if (records[index].consumerId == consumerId && records[index].month == month &&
            records[index].year == year) {
            *result = records[index];
            return 1;
        }
    }
    return 0;
}

static int billAlreadyExists(int consumerId, int month, int year)
{
    ElectricityBill records[MAX_BILLS];
    int count = loadBills(records, MAX_BILLS);

    for (register int index = 0; index < count; ++index) {
        if (records[index].consumerId == consumerId && records[index].month == month &&
            records[index].year == year) {
            return 1;
        }
    }
    return 0;
}

int calculateBill(const MeterReading *reading, ElectricityBill *bill)
{
    auto double energyCharge = 0.0;
    auto double remainingUnits;
    auto double slabUnits;

    if (reading == NULL || bill == NULL || reading->units < 0.0) {
        return 0;
    }
    remainingUnits = reading->units;
    slabUnits = remainingUnits < 100.0 ? remainingUnits : 100.0;
    energyCharge += slabUnits * g_rateFirst100;
    remainingUnits -= slabUnits;

    slabUnits = remainingUnits < 200.0 ? remainingUnits : 200.0;
    energyCharge += slabUnits * g_rateNext200;
    remainingUnits -= slabUnits;

    slabUnits = remainingUnits < 200.0 ? remainingUnits : 200.0;
    energyCharge += slabUnits * g_rateNext200To500;
    remainingUnits -= slabUnits;

    if (remainingUnits > 0.0) {
        energyCharge += remainingUnits * g_rateAbove500;
    }

    bill->consumerId = reading->consumerId;
    bill->month = reading->month;
    bill->year = reading->year;
    bill->units = reading->units;
    bill->energyCharge = energyCharge;
    bill->fixedCharge = g_fixedCharge;
    bill->tax = energyCharge * g_taxRate;
    bill->total = bill->energyCharge + bill->fixedCharge + bill->tax;
    bill->highConsumption = reading->units > g_highConsumptionThreshold;
    return 1;
}

static void printBill(const Consumer *consumer, const ElectricityBill *bill)
{
    puts("\n-------------- ELECTRICITY BILL --------------");
    printf("Consumer       : %s (ID %d)\n", consumer->name, consumer->id);
    printf("Billing period : %02d/%d\n", bill->month, bill->year);
    printf("Units used     : %.2f kWh\n", bill->units);
    printf("Energy charge  : Rs. %.2f\n", bill->energyCharge);
    printf("Fixed charge   : Rs. %.2f\n", bill->fixedCharge);
    printf("Tax (%.0f%%)      : Rs. %.2f\n", g_taxRate * 100.0, bill->tax);
    printf("Total payable  : Rs. %.2f\n", bill->total);
    if (bill->highConsumption) {
        printf("Notice         : High consumption (over %.0f kWh)\n", g_highConsumptionThreshold);
    }
    puts("------------------------------------------------");
}

void generateBill(void)
{
    Consumer consumer;
    MeterReading reading;
    ElectricityBill bill;
    int id = inputInt("Consumer ID: ", 1, 99999999);
    int month;
    int year;

    if (id < 1) {
        return;
    }
    month = inputInt("Billing month (1-12): ", 1, 12);
    year = inputInt("Billing year: ", 2000, 2100);
    if (year < 2000) {
        return;
    }
    if (!findConsumer(id, &consumer)) {
        puts("Consumer ID was not found.");
        return;
    }
    if (!findReadingForPeriod(id, month, year, &reading)) {
        puts("No meter reading is saved for that consumer and month.");
        return;
    }
    if (billAlreadyExists(id, month, year)) {
        puts("A bill already exists for this consumer and billing period.");
        return;
    }
    if (!calculateBill(&reading, &bill)) {
        puts("The saved meter reading could not be billed.");
        return;
    }
    {
        FILE *file = fopen(BILL_FILE, "ab");
        int saved;
        if (file == NULL) {
            puts("Could not open the billing data file.");
            return;
        }
        saved = (int)fwrite(&bill, sizeof bill, 1, file);
        fclose(file);
        if (saved != 1) {
            puts("Could not save the bill.");
            return;
        }
    }
    {
        FILE *file = fopen(AUDIT_FILE, "a");
        if (file != NULL) {
            fprintf(file, "Bill saved: consumer=%d, period=%04d-%02d, total=%.2f\n",
                    bill.consumerId, bill.year, bill.month, bill.total);
            fclose(file);
        }
    }
    printBill(&consumer, &bill);
}

void generateReport(void)
{
    ElectricityBill records[MAX_BILLS];
    int month = inputInt("Report month (1-12): ", 1, 12);
    int year = inputInt("Report year: ", 2000, 2100);
    int count;
    int shown = 0;
    int highCount = 0;
    double totalBilled = 0.0;

    if (year < 2000) {
        return;
    }
    count = loadBills(records, MAX_BILLS);
    printf("\nMONTHLY BILLING REPORT - %02d/%d\n", month, year);
    puts("ID     Consumer name                   Units      Amount       Flag");
    puts("------ ------------------------------ ---------- ------------ ----------------");
    for (register int index = 0; index < count; ++index) {
        if (records[index].month == month && records[index].year == year) {
            Consumer consumer;
            const char *name = "(record unavailable)";
            if (findConsumer(records[index].consumerId, &consumer)) {
                name = consumer.name;
            }
            printf("%-6d %-30s %-10.2f Rs. %-8.2f %s\n",
                   records[index].consumerId, name, records[index].units,
                   records[index].total,
                   records[index].highConsumption ? "HIGH CONSUMPTION" : "Normal");
            totalBilled += records[index].total;
            highCount += records[index].highConsumption;
            ++shown;
        }
    }
    if (shown == 0) {
        puts("No bills are saved for this month.");
        return;
    }
    printf("\nBills listed: %d    Total billed: Rs. %.2f\n", shown, totalBilled);
    printf("High-consumption consumers (over %.0f kWh): %d\n",
           g_highConsumptionThreshold, highCount);
}
