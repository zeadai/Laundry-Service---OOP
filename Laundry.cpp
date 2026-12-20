#include "Laundry.h"
#include <iostream>

namespace project13 {


ClothingCount::ClothingCount() : value(1) {}
ClothingCount::ClothingCount(int v) : value(isValid(v) ? v : 1) {
    std::cout << "[+] ClothingCount " << value << "\n";
}
bool ClothingCount::isValid(int v) { return v >= 1 && v <= 10; }

bool ClothingCount::set(int v) {
    if (!isValid(v)) return false;
    value = v;
    return true;
}

int ClothingCount::get() const { return value; }
bool ClothingCount::operator==(const ClothingCount& other) const { return value == other.value; }


LaundryJob::LaundryJob()
    : id(0), customerLabel("Unknown"), itemCount(), accepted(false) {
    std::cout << "[+] LaundryJob " << id << "\n";
}

LaundryJob::LaundryJob(int id, const std::string& customerLabel, int items)
    : id(id > 0 ? id : 0),
      customerLabel(customerLabel.empty() ? "Unknown" : customerLabel),
      itemCount(items),
      accepted(false) {
    std::cout << "[+] LaundryJob " << this->id << "\n";
}

LaundryJob::~LaundryJob() { std::cout << "[-] LaundryJob " << id << "\n"; }

int LaundryJob::getId() const { return id; }
std::string LaundryJob::getCustomerLabel() const { return customerLabel; }
ClothingCount LaundryJob::getItemCount() const { return itemCount; }
bool LaundryJob::isAccepted() const { return accepted; }

void LaundryJob::setCustomerLabel(const std::string& customerLabel) {
    if (!customerLabel.empty()) this->customerLabel = customerLabel;
}

bool LaundryJob::setItemCount(int items) {
    if (accepted) return false;
    return itemCount.set(items);
}

bool LaundryJob::markAccepted() {
    if (accepted) return false;
    accepted = true;
    return true;
}

int LaundryJob::pricePerItem() const { return 0; }

int LaundryJob::price(bool rush) const {
    return itemCount.get() * pricePerItem() + (rush ? 1000 : 0);
}

void LaundryJob::printCommon() const {
    std::cout << "ID: " << id << " | Customer: " << customerLabel
              << " | " << itemCount
              << " | Accepted: " << (accepted ? "Yes" : "No");
}

void LaundryJob::show() const {
    printCommon();
    std::cout << "\n";
}


WashOnlyJob::WashOnlyJob(int id, const std::string& customerLabel, int items)
    : LaundryJob(id, customerLabel, items) {
    std::cout << "[+] WashOnlyJob " << getId() << "\n";
}
WashOnlyJob::~WashOnlyJob() { std::cout << "[-] WashOnlyJob " << getId() << "\n"; }
int WashOnlyJob::pricePerItem() const { return 500; }
void WashOnlyJob::show() const {
    printCommon();
    std::cout << " | Type: Wash only (500 IQD/item) | Price: " << price(false) << " IQD\n";
}

WashIronJob::WashIronJob(int id, const std::string& customerLabel, int items)
    : LaundryJob(id, customerLabel, items) {
    std::cout << "[+] WashIronJob " << getId() << "\n";
}
WashIronJob::~WashIronJob() { std::cout << "[-] WashIronJob " << getId() << "\n"; }
int WashIronJob::pricePerItem() const { return 1000; }
void WashIronJob::show() const {
    printCommon();
    std::cout << " | Type: Wash and iron (1000 IQD/item) | Price: " << price(false) << " IQD\n";
}


DailyCapacity::DailyCapacity(int capacity) : remaining(capacity > 0 ? capacity : 0) {
    std::cout << "[+] DailyCapacity\n";
}
DailyCapacity::~DailyCapacity() { std::cout << "[-] DailyCapacity\n"; }

bool DailyCapacity::consume(int items) {
    if (items <= 0 || items > remaining) return false;
    remaining -= items;
    return true;
}

int DailyCapacity::getRemaining() const { return remaining; }


Customer::Customer(int id, const std::string& name)
    : id(id > 0 ? id : 0), name(name.empty() ? "Unknown" : name) {
    std::cout << "[+] Customer " << this->name << "\n";
}
Customer::~Customer() { std::cout << "[-] Customer " << name << "\n"; }
int Customer::getId() const { return id; }
std::string Customer::getName() const { return name; }


int LaundryCounter::acceptedJobs = 0;

LaundryCounter::LaundryCounter(const Customer& customer, int dailyItems)
    : capacity(dailyItems), jobs(), count(0), customer(customer) {
    std::cout << "[+] LaundryCounter\n";
}
LaundryCounter::~LaundryCounter() { std::cout << "[-] LaundryCounter\n"; }

LaundryJob* LaundryCounter::find(int id) const {
    for (int i = 0; i < count; ++i)
        if (jobs[i]->getId() == id) return jobs[i];
    return nullptr;
}

bool LaundryCounter::addJob(LaundryJob& job) {
    if (count >= MAX_JOBS || job.getId() <= 0 || find(job.getId()) != nullptr)
        return false;
    jobs[count++] = &job;
    return true;
}

bool LaundryCounter::accept(int id) { return accept(id, false); }

bool LaundryCounter::accept(int id, bool rush) {
    LaundryJob* job = find(id);
    if (job == nullptr) {
        std::cout << "Rejected: job not found\n";
        return false;
    }
    std::cout << "Full price: " << job->price(rush) << " IQD\n";
    if (job->isAccepted()) {
        std::cout << "Rejected: job already accepted\n";
        return false;
    }
    if (!capacity.consume(job->getItemCount().get())) {
        std::cout << "Rejected: not enough daily capacity\n";
        return false;
    }
    job->markAccepted();
    ++acceptedJobs;
    std::cout << "Job " << id << " accepted for " << customer.getName() << "\n";
    return true;
}

void LaundryCounter::showJobs() const {
    std::cout << "Customer: " << customer.getName() << " (ID " << customer.getId() << ")\n";
    for (int i = 0; i < count; ++i) jobs[i]->show();
}

void LaundryCounter::showTotals() const {
    std::cout << "Remaining capacity: " << capacity.getRemaining()
              << " | acceptedJobs: " << acceptedJobs << "\n";
}

int LaundryCounter::getRemaining() const { return capacity.getRemaining(); }
int LaundryCounter::getAcceptedJobs() { return acceptedJobs; }

void report(const LaundryJob& job) { job.show(); }

}
