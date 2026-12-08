#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMPLOYEES 100
#define MAX_USERS 100
#define MAX_ATTENDANCE 1200
#define MAX_PAYROLL 1200

#define EMP_FILE "employees.dat"  
#define USER_FILE "users.dat"
#define ATT_FILE "attendance.dat"
#define PAY_FILE "payroll.dat"
#define SETTINGS_FILE "settings.dat"



struct Employee {
    int employeeId;
    char name[50];
    char designation[30];
    char department[30];
    float basicSalary;
    int active;
};

struct User {
    int employeeId;
    char password[30];
    int role;
};

struct Attendance {
    int employeeId;
    int month;
    int year;
    int daysPresent;
};

struct Payroll {
    int employeeId;
    int month;
    int year;
    float earnedBasic;
    float hra;
    float da;
    float grossSalary;
    float deduction;
    float netSalary;
};

struct PayrollRules {
    float hraPercent;
    float daPercent;
    float fixedDeduction;
};





struct Employee employees[MAX_EMPLOYEES];
struct Users users[MAX_USERS];
struct Attendance attendance[MAX_ATTENDANCE];
struct Payroll payroll[MAX_PAYROLL];

int employeeCounr = 0;
int userCount = 0;
int attendanceCount = 0;
int payrollCount = 0;


float hraPercent = 10.0;
float daPercent = 5.0;
float fixedDeduction = 200.0;

int main() {
    
    return 0;
}