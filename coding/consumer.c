#include "common.h"

#include <stdio.h>
#include <string.h>

static int consumerCount = 0;

int loadConsumers(Consumer records[], int capacity)
{
    FILE *file;
    int count = 0;

    if (records == NULL || capacity <= 0) {
        return 0;
    }
    file = fopen(CONSUMER_FILE, "rb");
    if (file == NULL) {
        consumerCount = 0;
        return 0;
    }
    while (count < capacity && fread(&records[count], sizeof records[count], 1, file) == 1) {
        ++count;
    }
    fclose(file);
    consumerCount = count;
    return count;
}

int getConsumerCount(void)
{
    return consumerCount;
}

int findConsumer(int id, Consumer *result)
{
    FILE *file = fopen(CONSUMER_FILE, "rb");
    Consumer current;

    if (file == NULL) {
        return 0;
    }
    while (fread(&current, sizeof current, 1, file) == 1) {
        if (current.id == id) {
            if (result != NULL) {
                *result = current;
            }
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0;
}

static void logConsumer(const Consumer *consumer)
{
    FILE *file = fopen(AUDIT_FILE, "a");
    if (file != NULL) {
        fprintf(file, "Consumer registered: id=%d, name=%s\n", consumer->id, consumer->name);
        fclose(file);
    }
}

void registerConsumer(void)
{
    Consumer records[MAX_CONSUMERS];
    Consumer consumer;
    int count = loadConsumers(records, MAX_CONSUMERS);
    int meterType;
    int i;
    static int nextConsumerId = 1001;

    if (count >= MAX_CONSUMERS) {
        puts("The consumer list is full. No new consumer was added.");
        return;
    }
    for (register int index = 0; index < count; ++index) {
        if (records[index].id >= nextConsumerId) {
            nextConsumerId = records[index].id + 1;
        }
    }

    memset(&consumer, 0, sizeof consumer);
    consumer.id = nextConsumerId++;
    if (!inputLine("Consumer name: ", consumer.name, sizeof consumer.name) || consumer.name[0] == '\0') {
        puts("Consumer name is required.");
        return;
    }
    if (!inputLine("Address: ", consumer.address, sizeof consumer.address)) {
        return;
    }
    if (!inputLine("Phone number: ", consumer.phone, sizeof consumer.phone)) {
        return;
    }
    puts("Meter type: 1. Digital  2. Conventional");
    meterType = inputInt("Select meter type: ", 1, 2);
    if (meterType < 1) {
        return;
    }
    consumer.meterType = (MeterType)meterType;
    if (!inputLine("Meter ID: ",
                   meterType == METER_DIGITAL ? consumer.meter.digitalMeterId : consumer.meter.conventionalMeterId,
                   sizeof consumer.meter.digitalMeterId)) {
        return;
    }

    {
        FILE *file = fopen(CONSUMER_FILE, "ab");
        if (file == NULL) {
            puts("Could not open the consumer data file.");
            return;
        }
        i = (int)fwrite(&consumer, sizeof consumer, 1, file);
        fclose(file);
    }
    if (i != 1) {
        puts("Could not save the consumer record.");
        return;
    }
    ++consumerCount;
    logConsumer(&consumer);
    printf("Consumer registered. Consumer ID: %d\n", consumer.id);
}

void listConsumers(void)
{
    Consumer records[MAX_CONSUMERS];
    int count = loadConsumers(records, MAX_CONSUMERS);

    if (count == 0) {
        puts("No consumers are registered yet.");
        return;
    }
    puts("\nID     Consumer name                   Meter type      Meter ID");
    puts("------ ------------------------------ --------------- ----------------------");
    for (register int index = 0; index < count; ++index) {
        const char *meterId = records[index].meterType == METER_DIGITAL
            ? records[index].meter.digitalMeterId
            : records[index].meter.conventionalMeterId;
        printf("%-6d %-30s %-15s %s\n", records[index].id, records[index].name,
               records[index].meterType == METER_DIGITAL ? "Digital" : "Conventional", meterId);
    }
}
