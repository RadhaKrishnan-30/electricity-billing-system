#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>

#define MAX_CONSUMERS 500
#define MAX_READINGS 5000
#define MAX_BILLS 5000
#define CONSUMER_FILE "consumers.dat"
#define READING_FILE "readings.dat"
#define BILL_FILE "bills.dat"
#define AUDIT_FILE "audit.log"

typedef enum {
    METER_DIGITAL = 1,
    METER_CONVENTIONAL = 2
} MeterType;

typedef union {
    char digitalMeterId[24];
    char conventionalMeterId[24];
} MeterIdentifier;

typedef struct {
    int id;
    char name[64];
    char address[96];
    char phone[20];
    MeterType meterType;
    MeterIdentifier meter;
} Consumer;

typedef struct {
    int consumerId;
    int month;
    int year;
    double previousReading;
    double currentReading;
    double units;
} MeterReading;

typedef struct {
    int consumerId;
    int month;
    int year;
    double units;
    double energyCharge;
    double fixedCharge;
    double tax;
    double total;
    int highConsumption;
} ElectricityBill;

/* Shared tariff settings are defined once in billing.c and used across modules. */
extern double g_rateFirst100;
extern double g_rateNext200;
extern double g_rateNext200To500;
extern double g_rateAbove500;
extern double g_fixedCharge;
extern double g_taxRate;
extern double g_highConsumptionThreshold;

int inputLine(const char *prompt, char *buffer, size_t size);
int inputInt(const char *prompt, int minimum, int maximum);
double inputDouble(const char *prompt, double minimum, double maximum);

void registerConsumer(void);
void listConsumers(void);
int findConsumer(int id, Consumer *result);
int loadConsumers(Consumer records[], int capacity);
int getConsumerCount(void);

void recordMonthlyReading(void);
double calculateUnits(const MeterReading *reading);
int loadReadings(MeterReading records[], int capacity);

void generateBill(void);
int calculateBill(const MeterReading *reading, ElectricityBill *bill);
void generateReport(void);

#endif
