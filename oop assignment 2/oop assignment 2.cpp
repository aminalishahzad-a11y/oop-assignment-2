#include <iostream>
#include <cstring>
using namespace std;

class Employee {
private:
    char* name;
    int id;
    float salary;
    static int count;
    static const string company;

public:
    // Constructor with initializer list
    Employee(const char* n, int i, float s) : id(i), salary(s) {
        name = new char[strlen(n) + 1];
        strcpy_s(name, strlen(n) + 1, n);
        count++;
    }

    // Deep Copy Constructor
    Employee(const Employee& e) {
        name = new char[strlen(e.name) + 1];
        strcpy_s(name, strlen(e.name) + 1, e.name);
        id = e.id;
        salary = e.salary;
        count++;
    }

    // Const function to display data
    void display() const {
        cout << "Company: " << company << endl;
        cout << "Name: " << name << endl;
        cout << "ID: " << id << endl;
        cout << "Salary: $" << salary << endl;
        cout << "------------------------" << endl;
    }

    // Static function
    static void showCount() {
        cout << "Total Employees: " << count << endl;
    }

    // Using this pointer
    void updateSalary(float salary) {
        this->salary = salary;
    }

    // Return object from function
    Employee returnObject() {
        Employee temp(*this);
        return temp;
    }

    // Destructor
    ~Employee() {
        delete[] name;
        count--;
    }
};

// Initialize static members
int Employee::count = 0;
const string Employee::company = "TechSolutions";

// Function with object as parameter
void showEmployee(Employee e) {
    cout << "Function with object parameter:" << endl;
    e.display();
}

int main() {
    cout << "=== TechSolutions Employee Management ===" << endl;

    // 1. Normal object
    Employee e1("Ali Ahmed", 101, 50000);
    cout << "Employee 1:" << endl;
    e1.display();

    // 2. Dynamic object with pointer
    Employee* e2 = new Employee("Amin Ali", 102, 60000);
    cout << "Employee 2 (Dynamic):" << endl;
    e2->display();

    // 3. Pass object to function
    showEmployee(e1);

    // 4. Return object from function
    Employee e3 = e1.returnObject();
    cout << "Employee 3 (Returned from function):" << endl;
    e3.display();

    // 5. Demonstrate Deep Copy vs Shallow Copy
    cout << "=== DEEP COPY DEMONSTRATION ===" << endl;

    // Original object
    Employee original("Zain", 103, 70000);
    cout << "Original Employee:" << endl;
    original.display();

    // Create deep copy
    Employee deepCopy = original;
    cout << "Deep Copy (Before modification):" << endl;
    deepCopy.display();

    // Modify original
    original.updateSalary(90000);
    cout << "After modifying original salary to $90000:" << endl;

    cout << "Original (Changed):" << endl;
    original.display();

    cout << "Deep Copy (Stays same  proves deep copy):" << endl;
    deepCopy.display();

    // 6. Show total employees
    cout << "Employee Count:" << endl;
    Employee::showCount();

    // Clean dynamic object
    delete e2;

    cout << "=== Program End ===" << endl;
    return 0;
}