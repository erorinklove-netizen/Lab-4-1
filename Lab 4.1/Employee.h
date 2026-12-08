#pragma once

#include <string>

class Employee {
protected:
    std::string name;
    int id;

public:
    Employee(const std::string& name, int id);
    virtual ~Employee() = default;

    virtual double calculateSalary() const = 0;
    virtual void printInfo() const;

    std::string getName() const;
    int getId() const;
};
