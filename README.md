# Laundry Service Counter 


## Problem
A laundry shop receives jobs (wash only, or wash and iron) and has a daily limit on the number of items. Each job is either accepted as a whole or rejected as a whole.

## Rules
- Each job holds 1 to 10 items. An invalid count at creation is replaced by 1; an invalid update is refused.
- The item count of an accepted job cannot be changed.
- The counter holds up to 5 jobs, each with a unique positive ID.
- The daily capacity in this program is 5 items.

## Prices
| Service | Price per item |
|---|---|
| Wash only | 500 IQD |
| Wash and iron | 1000 IQD |

A rush job adds a flat 1000 IQD to the total.

## Classes
| Class | Role |
|---|---|
| ClothingCount | Value class that validates the number of items |
| LaundryJob | Base class for a job |
| WashOnlyJob, WashIronJob | Derived classes with their own price and display |
| DailyCapacity | Tracks the remaining items for the day |
| Customer | The customer served by the counter |
| LaundryCounter | Manages the jobs: add, accept, show |

## Design (see UML.png)
- **Inheritance:** WashOnlyJob and WashIronJob derive from LaundryJob.
- **Polymorphism:** show() and pricePerItem() are virtual and overridden.
- **Composition:** LaundryCounter owns DailyCapacity; LaundryJob owns ClothingCount.
- **Aggregation:** LaundryCounter keeps pointers to jobs it does not own.
- **Association:** LaundryCounter refers to a Customer.
- **Overloading:** accept(id) and accept(id, rush).
- **Static member:** acceptedJobs counts all accepted jobs.

## Files
- main.cpp: tests and interactive menu
- Laundry.h: class declarations
- Laundry.cpp: class implementations
- UML.png: class diagram

## Build and Run
    g++ -std=c++11 -Wall -Wextra main.cpp Laundry.cpp -o laundry
    ./laundry        (on Windows: laundry.exe)

Option 1 runs the tests, and option 2 opens the menu. In Code::Blocks or Visual Studio, add all .h and .cpp files to the same project.

## Menu (Option 2)
The menu starts with three sample jobs.

1. Show jobs
2. Accept a job (enter the job ID, then 1 for rush or 0 for normal)
3. Show remaining capacity and accepted jobs
0. Exit

## Test Table (Option 1)
| # | Input | Expected | Actual | Result |
|---|---|---|---|---|
| T1 | Duplicate ID = 1 | Rejected | Rejected | Pass |
| T2 | accept(1, true), capacity 5 | Price 4000, remaining 2, counter 1 | 4000, 2, 1 | Pass |
| T3 | accept(2), 4 items | Rejected, remaining 2 | Rejected, 2 | Pass |
| T4 | Wash only, 3 items | 1500 | 1500 | Pass |
| T5 | setItemCount(11) | Rejected, stays 4 | Rejected, 4 | Pass |
| T6 | Change the copy to 9 | Original stays 4 | 4 | Pass |
| T7 | Change the label of job 2 | Job 3 unchanged | Unchanged | Pass |
