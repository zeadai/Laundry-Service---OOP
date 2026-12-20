#include <iostream>
#include <limits>
#include "Laundry.h"
using namespace project13;
using std::cout;
using std::cin;

static void check(const char* name, bool passed) {
    cout << (passed ? "PASS: " : "FAIL: ") << name << "\n";
}

static void runTests() {
    {   // نطاق داخلي لإظهار البناء والهدم
        Customer customer(1, "Ali");
        WashIronJob j1(1, "Ali", 3);
        WashOnlyJob j2(2, "Ali", 4);
        WashOnlyJob j3(3, "Ali", 3);
        WashOnlyJob duplicate(1, "Sara", 2);
        LaundryCounter counter(customer, 5);
        counter.addJob(j1);
        counter.addJob(j2);

        check("T1 duplicate ID rejected", !counter.addJob(duplicate));
        counter.showJobs();   // show() عبر مؤشرات الأساسي
        report(j1);
        report(j2);

        bool ok = counter.accept(1, true);
        check("T2 price 4000, capacity 2, acceptedJobs 1",
              ok && j1.price(true) == 4000 && counter.getRemaining() == 2
              && LaundryCounter::getAcceptedJobs() == 1);
        check("T3 4 items with capacity 2 rejected",
              !counter.accept(2) && counter.getRemaining() == 2);
        check("T4 normal wash-only 3 items costs 1500", j3.price(false) == 1500);
        check("T5 item count 11 rejected", !j2.setItemCount(11) && j2.getItemCount() == ClothingCount(4));

        ClothingCount copy = j2.getItemCount();
        copy.set(9);
        std::cout << "Original: " << j2.getItemCount() << " | Copy: " << copy << "\n";
        check("T6 changing the copy keeps the original", j2.getItemCount() == ClothingCount(4));

        j2.setCustomerLabel("Zaid");
        check("T7 records are independent",
              j2.getCustomerLabel() == "Zaid" && j3.getCustomerLabel() == "Ali");
    }
}

// قراءة رقم صحيح مع رفض الإدخال غير الرقمي
static bool readInt(const char* prompt, int& value) {
    while (true) {
        cout << prompt;
        if (cin >> value) return true;
        if (cin.eof()) return false;
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "Please enter a number\n";
    }
}

static void runMenu() {
    Customer customer(1, "Ali");
    WashIronJob j1(1, "Ali", 3);
    WashOnlyJob j2(2, "Ali", 4);
    WashOnlyJob j3(3, "Ali", 3);
    LaundryCounter counter(customer, 5);
    counter.addJob(j1);
    counter.addJob(j2);
    counter.addJob(j3);

    int choice = 0;
    while (true) {
        cout << "\n1) Show jobs  2) Accept job  3) Show totals  0) Exit\n";
        if (!readInt("Choice: ", choice) || choice == 0) break;
        if (choice == 1) {
            counter.showJobs();
        } else if (choice == 2) {
            int id = 0, rush = 0;
            if (!readInt("Job ID: ", id) || !readInt("Rush? (1=yes, 0=no): ", rush)) break;
            if (rush != 0 && rush != 1) cout << "Rejected: rush must be 0 or 1\n";
            else counter.accept(id, rush == 1);
        } else if (choice == 3) {
            counter.showTotals();
        } else {
            cout << "Invalid choice\n";
        }
    }
}

int main() {
    int mode = 0;
    cout << "1) Run tests  2) Interactive menu\n";
    if (!readInt("Mode: ", mode)) return 0;
    if (mode == 1) runTests();
    else if (mode == 2) runMenu();
    else cout << "Invalid mode\n";
    return 0;
}
