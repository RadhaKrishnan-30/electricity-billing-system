# Electricity Bill System

A menu-driven C mini project for registering consumers, recording meter readings, calculating slab-based bills, and reporting high consumption. The code is organized into four C source files and one shared header.

**GitHub repository:** [RadhaKrishnan-30/electricity-billing-system](https://github.com/RadhaKrishnan-30/electricity-billing-system)

## Features

- Register and list consumers with digital or conventional meter IDs.
- Save consumer, meter-reading, and bill records between program runs.
- Calculate monthly units from current and previous meter readings.
- Apply progressive tariff slabs, a fixed charge, and a sample tax rate.
- Print a bill and flag usage above 500 kWh.
- Create a monthly report with total billed and the number of high-consumption consumers.
- Append a human-readable activity log.

The tariff values in this academic demonstration are sample values, not a statement of any utility's current rates. All monetary amounts use rupees for the example.

## Build and run

From this folder, compile all four C source modules together:

```sh
gcc -std=c11 -Wall -Wextra -pedantic main.c consumer.c reading.c billing.c -o electricity_bill_system
```

On Windows, run `electricity_bill_system.exe`; on Linux or macOS, run `./electricity_bill_system`. In Dev-C++, add `main.c`, `consumer.c`, `reading.c`, and `billing.c` to the project, and keep `common.h` in the same folder. Keep the program's working directory at this project folder so it can find its data files.

## Menu

1. Register consumer
2. List consumers
3. Record monthly meter reading
4. Generate electricity bill
5. Monthly billing and high-consumption report
0. Exit

To create a bill, register a consumer, record the meter reading for a month, then choose Generate electricity bill for the same consumer and month. The first reading asks for the initial previous meter value; later readings use the latest saved current value.

## Sample tariff used by the program

| Monthly units | Rate per unit |
| --- | ---: |
| First 100 kWh | Rs. 1.50 |
| Next 200 kWh | Rs. 2.50 |
| Next 200 kWh (up to 500) | Rs. 4.00 |
| Above 500 kWh | Rs. 6.00 |

The bill adds a Rs. 50 fixed charge and 5% tax on the energy charge. Consumption above 500 kWh is flagged.

## Four source modules

| Source file | Responsibility | Suggested contributor |
| --- | --- | --- |
| `main.c` | Main menu and validated keyboard input | Shangib |
| `consumer.c` | Consumer registration, lookup, listing, and consumer file | Radha krishnan |
| `reading.c` | Monthly meter readings and unit calculation | Mithun ashwin |
| `billing.c` | Tariff calculations, bill file, and monthly reports | Rithish|

The four source modules divide the work into menu/input, consumer records, meter readings, and billing/reporting.

## C concepts demonstrated

- **Arrays:** The program loads consumer, reading, and bill records into bounded arrays.
- **Functions:** Includes `registerConsumer()`, `calculateUnits()`, `calculateBill()`, and `generateReport()`, along with input, lookup, and persistence functions.
- **Pointers:** Functions receive record pointers and update bill or consumer data through them.
- **Structures:** `Consumer`, `MeterReading`, and `ElectricityBill` represent related records.
- **Union:** `MeterIdentifier` stores either a digital or conventional meter ID; `meterType` indicates the active member.
- **File pointers:** `FILE *` with `fopen`, `fread`, `fwrite`, `fprintf`, and `fclose` stores records and a readable activity log.
- **Storage classes:** `static` retains the consumer count and next ID; `register` is used for record iteration; `auto` is used for local bill calculations; `extern` shares tariff settings across source files.

## Data files

The application creates `consumers.dat`, `readings.dat`, and `bills.dat` in the current working directory. These are binary files containing C records and are excluded from Git by `.gitignore`. `audit.log` is a readable activity log. Remove the data files when you want to start a fresh demonstration.

## Project documents

- [Project report (PDF)](docs/Project13_Report_Final.pdf)
- [Editable report (DOCX)](docs/Project13_Report (1).docx)
- [Project presentation](docs/Electricity_Bill_System_Presentation.pptx)
- [Flowchart image](docs/flowchart.png) and [flowchart source](docs/flowchart.md)

`sample_output.txt` is an illustrative transcript, not a captured program run.

## GitHub Pages

The `docs/index.html` file contains the project overview for GitHub Pages. To publish it, open **Settings → Pages**, choose **Deploy from a branch**, select `main` and `/docs`, then save.
