#ifndef PROJECT13_LAUNDRY_H
#define PROJECT13_LAUNDRY_H
#include <ostream>
#include <string>

namespace project13 {


// صنف القيمة: عدد قطع الملابس من 1 إلى 10
class ClothingCount {
private:
    int value;
public:
    ClothingCount();
    explicit ClothingCount(int v);
    static bool isValid(int v);
    bool set(int v);              // يرفض القيمة الخاطئة ويبقي السابقة
    int get() const;
    bool operator==(const ClothingCount& other) const;
};

inline std::ostream& operator<<(std::ostream& out, const ClothingCount& c) {
    out << c.get() << " item(s)";
    return out;
}


// الصنف الأساسي
class LaundryJob {
private:
    int id;
    std::string customerLabel;
    ClothingCount itemCount;
    bool accepted;
protected:
    void printCommon() const;     // دالة مساعدة للمشتقات
public:
    LaundryJob();
    LaundryJob(int id, const std::string& customerLabel, int items);
    virtual ~LaundryJob();

    int getId() const;
    std::string getCustomerLabel() const;
    ClothingCount getItemCount() const;   // ترجع نسخة
    bool isAccepted() const;

    void setCustomerLabel(const std::string& customerLabel);
    bool setItemCount(int items);
    bool markAccepted();

    virtual int pricePerItem() const;
    int price(bool rush) const;
    virtual void show() const;
};


class WashOnlyJob : public LaundryJob {
public:
    WashOnlyJob(int id, const std::string& customerLabel, int items);
    ~WashOnlyJob();
    int pricePerItem() const override;
    void show() const override;
};

class WashIronJob : public LaundryJob {
public:
    WashIronJob(int id, const std::string& customerLabel, int items);
    ~WashIronJob();
    int pricePerItem() const override;
    void show() const override;
};


// الجزء الداخلي المملوك للمدير
class DailyCapacity {
private:
    int remaining;
public:
    explicit DailyCapacity(int capacity);
    ~DailyCapacity();
    bool consume(int items);
    int getRemaining() const;
};


// الطرف الخارجي
class Customer {
private:
    int id;
    std::string name;
public:
    Customer(int id, const std::string& name);
    ~Customer();
    int getId() const;
    std::string getName() const;
};


// الصنف المدير
class LaundryCounter {
private:
    static const int MAX_JOBS = 5;
    DailyCapacity capacity;        // Composition
    LaundryJob* jobs[MAX_JOBS];    // Aggregation (لا يملكها)
    int count;
    const Customer& customer;      // Association
    static int acceptedJobs;

    LaundryJob* find(int id) const;
public:
    LaundryCounter(const Customer& customer, int dailyItems);
    ~LaundryCounter();
    bool addJob(LaundryJob& job);
    bool accept(int id);
    bool accept(int id, bool rush);
    void showJobs() const;
    void showTotals() const;
    int getRemaining() const;
    static int getAcceptedJobs();
};

void report(const LaundryJob& job);   // مرجع ثابت للأساسي

}
#endif
