# Project 13: Electricity Consumption and Billing System

A menu-driven C application for registering electricity consumers, recording monthly meter readings, calculating slab-based bills, and listing consumers whose usage is above the high-consumption threshold.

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

From this folder, compile all four source modules together:

```sh
gcc -std=c11 -Wall -Wextra -pedantic main.c consumer.c reading.c billing.c -o electricity_billing
```

On Windows, run `electricity_billing.exe`; on Linux or macOS, run `./electricity_billing`. In Dev-C++, create a C project and add all four `.c` files. Keep the program's working directory at this project folder so it can find its data files.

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

## Four team modules

| Source file | Module responsibility | Suggested presenter |
| --- | --- | --- |
| `main.c` | Main menu and validated keyboard input | Team member 1 |
| `consumer.c` | Consumer registration, lookup, listing, and consumer file | Team member 2 |
| `reading.c` | Monthly meter readings and unit calculation | Team member 3 |
| `billing.c` | Tariff calculations, bill file, and monthly reports | Team member 4 |

Each teammate should commit their assigned module from their own GitHub account as required by the assignment. Add actual names and GitHub usernames in the report before submission.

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

- `Project13_Report.pdf` and `Project13_Report.docx` contain the report in the supplied sample format.
- `Project13_Presentation.pptx` contains the 10-slide project presentation.
- `flowchart.png` and `flowchart.md` provide the system flowchart.
- `sample_output.txt` is an illustrative transcript. Capture verified output after running the program before submission.

## GitHub Pages

The `docs/index.html` file is a simple project overview for a Pages site. After the team uploads the files, open **Settings → Pages**, choose **Deploy from a branch**, select `main` and `/docs`, then save.

## Submission items to fill in

- GitHub Pages URL after the team publishes `docs/index.html`
- Names and GitHub usernames of all four members
- Each member's own module commit and presentation contribution
- A screenshot captured from the team's final live demo
- The final presentation file
