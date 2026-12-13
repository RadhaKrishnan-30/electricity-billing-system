# Electricity Bill System — Algorithm and Flowchart

## Algorithm

1. Start the program and load the existing consumer count from `consumers.dat`.
2. Display the main menu and read the user's choice.
3. Register a consumer, list consumers, record a meter reading, calculate and save a bill, or display a monthly report based on the choice.
4. For a reading, find the consumer, use the previous saved meter value, calculate units as current reading minus previous reading, and save the reading.
5. For a bill, find the saved reading, calculate progressive tariff slab charges, fixed charge and tax, then save and display the bill.
6. In a monthly report, list saved bills and flag bills above the high-consumption threshold.
7. Return to the menu until the user selects Exit.
8. Close the program.

## Flowchart

```mermaid
flowchart TD
    A([Start]) --> B[Load consumer records]
    B --> C[Display menu]
    C --> D{Choose option}
    D -->|Register| E[Enter consumer and meter details]
    E --> F[Save consumer record]
    D -->|List| G[Read and display consumers]
    D -->|Record reading| H[Find consumer and previous reading]
    H --> I[Calculate units and save reading]
    D -->|Generate bill| J[Find reading for billing month]
    J --> K[Apply tariff slabs, fixed charge and tax]
    K --> L[Save and display bill]
    D -->|Monthly report| M[List bills and high-consumption users]
    F --> C
    G --> C
    I --> C
    L --> C
    M --> C
    D -->|Exit| N([End])
```
