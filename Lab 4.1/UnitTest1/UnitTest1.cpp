#include "pch.h"
#include "CppUnitTest.h"
#include <typeinfo>

#include "D:\education\ООП\Lab 4.1\Employee.h"
#include "D:\education\ООП\Lab 4.1\HourlyEmployee.h"
#include "D:\education\ООП\Lab 4.1\SalariedEmployee.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab41UnitTests
{
    TEST_CLASS(EmployeeHierarchyTests)
    {
    public:
        TEST_METHOD(HourlyEmployeeRegularHoursSalary)
        {
            HourlyEmployee emp("Olena Kovalenko", 101, 250.0, 160.0);

            Assert::AreEqual(101, emp.getId());
            Assert::AreEqual(std::string("Olena Kovalenko"), emp.getName());
            Assert::AreEqual(160.0, emp.getHoursWorked(), 0.001);
            Assert::AreEqual(40000.0, emp.calculateSalary(), 0.001);
        }

        TEST_METHOD(HourlyEmployeeOvertimeSalary)
        {
            HourlyEmployee emp("Iryna Shevchenko", 103, 300.0, 172.0);

            // 160 * 300 + 12 * 300 * 1.5 = 48000 + 5400 = 53400
            Assert::AreEqual(53400.0, emp.calculateSalary(), 0.001);
        }

        TEST_METHOD(SalariedEmployeeWithAndWithoutBonus)
        {
            SalariedEmployee withBonus("Andrii Melnyk", 102, 28000.0, 4000.0);
            SalariedEmployee withoutBonus("Maksym Bondar", 104, 32000.0, 0.0);

            Assert::AreEqual(4000.0, withBonus.getBonus(), 0.001);
            Assert::AreEqual(32000.0, withBonus.calculateSalary(), 0.001);
            Assert::AreEqual(32000.0, withoutBonus.calculateSalary(), 0.001);
        }

        TEST_METHOD(PolymorphismAndRttiCheck)
        {
            Employee* staff[2];
            staff[0] = new HourlyEmployee("Test Hourly", 201, 200.0, 100.0);
            staff[1] = new SalariedEmployee("Test Salaried", 202, 25000.0, 2000.0);

            Assert::IsTrue(typeid(*staff[0]) == typeid(HourlyEmployee));
            Assert::IsTrue(typeid(*staff[1]) == typeid(SalariedEmployee));

            Assert::IsNotNull(dynamic_cast<HourlyEmployee*>(staff[0]));
            Assert::IsNull(dynamic_cast<SalariedEmployee*>(staff[0]));

            Assert::IsNotNull(dynamic_cast<SalariedEmployee*>(staff[1]));
            Assert::IsNull(dynamic_cast<HourlyEmployee*>(staff[1]));

            Assert::AreEqual(20000.0, staff[0]->calculateSalary(), 0.001);
            Assert::AreEqual(27000.0, staff[1]->calculateSalary(), 0.001);

            delete staff[0];
            delete staff[1];
        }
    };
}