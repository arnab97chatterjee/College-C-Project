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

struct Employee
{
    int employeeId;
    char name[50];
    char designation[30];
    char department[30];
    float basicSalary;
    int active;
};

struct User
{
    int employeeId;
    char password[30];
};

struct Attendance
{
    int employeeId;
    int month;
    int year;
    int daysPresent;
};

struct Payroll
{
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

struct PayrollRules
{
    float hraPercent;
    float daPercent;
    float fixedDeduction;
};

struct Employee employees[MAX_EMPLOYEES];
struct User users[MAX_USERS];
struct Attendance attendances[MAX_ATTENDANCE];
struct Payroll payrolls[MAX_PAYROLL];

int employeeCount = 0;
int userCount = 0;
int attendanceCount = 0;
int payrollCount = 0;

float hraPercent = 10.0;
float daPercent = 5.0;
float fixedDeduction = 200.0;

void mainMenu(void);
int adminLogin(void);
void userRegistration(void);
int userLogin(void);
void adminMenu(void);
void userMenu(int employeeId);
void viewOwnAttendance(int employeeId);
void loadAll(void);
void saveAll(void);

void addEmployee(void);
void viewEmployees(void);
void searchEmployee(void);
void updateEmployee(void);
void deleteEmployee(void);
void recordAttendance(void);
void calculatePayroll(void);
void generateReports(void);
void configurePayrollRules(void);

void viewOwnProfile(int employeeId);
void viewPayslip(int employeeId);
void viewSalaryHistory(int employeeId);

int main()
{

    loadAll();
    mainMenu();
    saveAll();

    return 0;
}

void mainMenu(void)
{
    int choice = 0;
    int loggedInId = -1;
    while (choice != 4)
    {
        printf("\n+--------------------------------------+\n");
        printf("|    EMPLOYEE PAYROLL MANAGEMENT       |\n");
        printf("|             SYSTEM                   |\n");
        printf("+--------------------------------------+\n");
        printf("|  1. Admin Login                      |\n");
        printf("|  2. User Registration                |\n");
        printf("|  3. User Login                       |\n");
        printf("|  4. Exit                             |\n");
        printf("+--------------------------------------+\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            if (adminLogin() == 1)
            {
                adminMenu();
            }
            break;

        case 2:
            userRegistration();
            break;

        case 3:
            loggedInId = userLogin();
            if (loggedInId != -1)
            {
                userMenu(loggedInId);
            }
            break;

        case 4:
            printf("Exitting program.....\n");
            break;

        default:
            printf("Invalid choice! Please try again.\n");
            break;
        }
    }
}

int adminLogin(void)
{
    char username[30];
    char password[30];
    printf("Enter Your Username : ");
    scanf("%29s", username);
    printf("Enter Your Password : ");
    scanf("%29s", password);

    if (strcmp(username, "admin") == 0 && strcmp(password, "admin123") == 0)
    {
        printf("Admin Logging in .......\n");
        printf("ACCESS GRANTED!!!\n");
        return 1;
    }
    else
    {
        printf("Invalid login Credentials!!!\n");
        printf("ACCESS DENIED!!!\n");
        return 0;
    }
}

void adminMenu(void)
{
    int choice = 0;

    while (choice != 10)
    {
        printf("\n+--------------------------------------+\n");
        printf("|            ADMIN DASHBOARD           |\n");
        printf("+--------------------------------------+\n");
        printf("|  1. Add Employee                     |\n");
        printf("|  2. View Employees                   |\n");
        printf("|  3. Search Employee                  |\n");
        printf("|  4. Update Employee                  |\n");
        printf("|  5. Delete Employee                  |\n");
        printf("|  6. Record Attendance                |\n");
        printf("|  7. Calculate Payroll                |\n");
        printf("|  8. Generate Reports                 |\n");
        printf("|  9. Configure Payroll Rules          |\n");
        printf("| 10. Logout                           |\n");
        printf("+--------------------------------------+\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addEmployee();
            break;
        case 2:
            viewEmployees();
            break;
        case 3:
            searchEmployee();
            break;
        case 4:
            updateEmployee();
            break;
        case 5:
            deleteEmployee();
            break;
        case 6:
            recordAttendance();
            break;
        case 7:
            calculatePayroll();
            break;
        case 8:
            generateReports();
            break;
        case 9:
            configurePayrollRules();
            break;
        case 10:
            printf("Logging out...\n");
            break;
        default:
            printf("Invalid choice! Try again.\n");
            break;
        }
    }
}

void loadAll(void)
{
    FILE *fp;
    int tempCount = 0;

    fp = fopen(EMP_FILE, "rb");
    if (fp == NULL)
    {
        employeeCount = 0;
    }
    else
    {
        if (fread(&tempCount, sizeof(int), 1, fp) == 1)
        {
            if (tempCount >= 0 && tempCount <= MAX_EMPLOYEES)
            {
                employeeCount = fread(employees, sizeof(struct Employee), tempCount, fp);
            }
            else
            {
                employeeCount = 0;
            }
        }
        else
        {
            employeeCount = 0;
        }
        fclose(fp);
    }

    fp = fopen(USER_FILE, "rb");
    if (fp == NULL)
    {
        userCount = 0;
    }
    else
    {
        if (fread(&tempCount, sizeof(int), 1, fp) == 1)
        {
            if (tempCount >= 0 && tempCount <= MAX_USERS)
            {
                userCount = fread(users, sizeof(struct User), tempCount, fp);
            }
            else
            {
                userCount = 0;
            }
        }
        else
        {
            userCount = 0;
        }
        fclose(fp);
    }

    fp = fopen(ATT_FILE, "rb");
    if (fp == NULL)
    {
        attendanceCount = 0;
    }
    else
    {
        if (fread(&tempCount, sizeof(int), 1, fp) == 1)
        {
            if (tempCount >= 0 && tempCount <= MAX_ATTENDANCE)
            {
                attendanceCount = fread(attendances, sizeof(struct Attendance), tempCount, fp);
            }
            else
            {
                attendanceCount = 0;
            }
        }
        else
        {
            attendanceCount = 0;
        }
        fclose(fp);
    }

    fp = fopen(PAY_FILE, "rb");
    if (fp == NULL)
    {
        payrollCount = 0;
    }
    else
    {
        if (fread(&tempCount, sizeof(int), 1, fp) == 1)
        {
            if (tempCount >= 0 && tempCount <= MAX_PAYROLL)
            {
                payrollCount = fread(payrolls, sizeof(struct Payroll), tempCount, fp);
            }
            else
            {
                payrollCount = 0;
            }
        }
        else
        {
            payrollCount = 0;
        }
        fclose(fp);
    }

    struct PayrollRules rules;
    fp = fopen(SETTINGS_FILE, "rb");
    if (fp != NULL)
    {

        if (fread(&rules, sizeof(struct PayrollRules), 1, fp) == 1)
        {
            hraPercent = rules.hraPercent;
            daPercent = rules.daPercent;
            fixedDeduction = rules.fixedDeduction;
        }
        fclose(fp);
    }
}

void saveAll(void)
{
    FILE *fp;
    fp = fopen(EMP_FILE, "wb");
    if (fp == NULL)
    {
        printf("ERROR : Could not save employees.dat\n");
    }
    else
    {
        fwrite(&employeeCount, sizeof(int), 1, fp);
        if (employeeCount > 0)
        {
            int written = fwrite(employees, sizeof(struct Employee), employeeCount, fp);
            if (written != employeeCount)
            {
                printf("Warning!!! only %d of %d employees were saved. \n", written, employeeCount);
            }
        }
        fclose(fp);
    }

    fp = fopen(USER_FILE, "wb");
    if (fp == NULL)
    {
        printf("ERROR : Could not save users.dat\n");
    }
    else
    {
        fwrite(&userCount, sizeof(int), 1, fp);
        if (userCount > 0)
        {
            int written = fwrite(users, sizeof(struct User), userCount, fp);
            if (written != userCount)
            {
                printf("Warning!!! only %d of %d users were saved. \n", written, userCount);
            }
        }
        fclose(fp);
    }

    fp = fopen(ATT_FILE, "wb");
    if (fp == NULL)
    {
        printf("Error: Could not save attendance.dat\n");
    }
    else
    {
        fwrite(&attendanceCount, sizeof(int), 1, fp);
        if (attendanceCount > 0)
        {
            if (fwrite(attendances, sizeof(struct Attendance), attendanceCount, fp) != (size_t)attendanceCount)
            {
                printf("Warning: Could not write all attendance records.\n");
            }
        }
        fclose(fp);
    }

    fp = fopen(PAY_FILE, "wb");
    if (fp == NULL)
    {
        printf("Error: Could not save payroll.dat\n");
    }
    else
    {
        fwrite(&payrollCount, sizeof(int), 1, fp);
        if (payrollCount > 0)
        {
            if (fwrite(payrolls, sizeof(struct Payroll), payrollCount, fp) != (size_t)payrollCount)
            {
                printf("Warning: Could not write all payroll records.\n");
            }
        }
        fclose(fp);
    }

    struct PayrollRules rules;
    rules.hraPercent = hraPercent;
    rules.daPercent = daPercent;
    rules.fixedDeduction = fixedDeduction;
    fp = fopen(SETTINGS_FILE, "wb");
    if (fp == NULL)
    {
        printf("ERROR : Could not save settings.dat\n");
    }
    else
    {
        if (fwrite(&rules, sizeof(struct PayrollRules), 1, fp) != 1)
        {
            printf("WARNING : could not save payroll rules.\n");
        }

        fclose(fp);
    }
}

void addEmployee(void)
{
    struct Employee temp;
    int i;
    int deptChoice;

    if (employeeCount >= MAX_EMPLOYEES)
    {
        printf("Error: Employee list is full!\n");
        return;
    }

    printf("\n=== ADD NEW EMPLOYEE ===\n");
    printf("Enter Employee ID: ");
    scanf("%d", &temp.employeeId);

    if (temp.employeeId <= 0)
    {
        printf("Error: Employee ID must be a positive number!\n");
        return;
    }

    for (i = 0; i < employeeCount; i++)
    {
        if (employees[i].employeeId == temp.employeeId)
        {
            printf("Error: Employee ID %d already exists!\n", temp.employeeId);
            return;
        }
    }

    printf("Enter Name (Name_Surname): ");
    scanf("%49s", temp.name);

    printf("Enter Designation (single word, e.g., Developer): ");
    scanf("%29s", temp.designation);

    printf("Select Department:\n");
    printf("1. HR\n");
    printf("2. IT\n");
    printf("3. Accounts\n");
    printf("Enter choice: ");
    scanf("%d", &deptChoice);

    switch (deptChoice)
    {
    case 1:
        strcpy(temp.department, "HR");
        break;
    case 2:
        strcpy(temp.department, "IT");
        break;
    case 3:
        strcpy(temp.department, "Accounts");
        break;
    default:
        printf("Error: Invalid department choice! Employee not added.\n");
        return;
    }

    printf("Enter Monthly Basic Salary: ");
    scanf("%f", &temp.basicSalary);

    if (temp.basicSalary <= 0)
    {
        printf("Error: Basic salary must be greater than 0!\n");
        return;
    }

    temp.active = 1;
    employees[employeeCount] = temp;
    employeeCount++;

    saveAll();
    printf("Employee %s (ID: %d) added successfully!\n", temp.name, temp.employeeId);
}

void viewEmployees(void)
{
    int i;
    int activeFound = 0;

    if (employeeCount == 0)
    {
        printf("\nNo employee records found.\n");
        return;
    }

    printf("\n+--------------------------------------+\n");
    printf("|          ACTIVE EMPLOYEE LIST        |\n");
    printf("+--------------------------------------+\n");
    for (i = 0; i < employeeCount; i++)
    {
        if (employees[i].active == 1)
        {
            printf("|  Employee ID : %-21d |\n", employees[i].employeeId);
            printf("|  Name        : %-21s |\n", employees[i].name);
            printf("|  Designation : %-21s |\n", employees[i].designation);
            printf("|  Department  : %-21s |\n", employees[i].department);
            printf("|  Salary      : %-21.2f |\n", employees[i].basicSalary);
            printf("+--------------------------------------+\n");
            activeFound++;
        }
    }

    if (activeFound == 0)
    {
        printf("No active employees to display.\n");
    }
}

void searchEmployee(void)
{
    int searchId;
    int i;
    int found = 0;

    if (employeeCount == 0)
    {
        printf("\nNo employee records found.\n");
        return;
    }

    printf("\nEnter Employee ID to search: ");
    scanf("%d", &searchId);

    for (i = 0; i < employeeCount; i++)
    {
        if (employees[i].employeeId == searchId && employees[i].active == 1)
        {
            printf("\n=== EMPLOYEE DETAILS ===\n");
            printf("Employee ID   : %d\n", employees[i].employeeId);
            printf("Name          : %s\n", employees[i].name);
            printf("Designation   : %s\n", employees[i].designation);
            printf("Department    : %s\n", employees[i].department);
            printf("Basic Salary  : %.2f\n", employees[i].basicSalary);
            printf("Status        : Active\n");
            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("Active employee with ID %d not found.\n", searchId);
    }
}

void updateEmployee(void)
{
    int searchId;
    int i;
    int idx = -1;
    int choice;
    int deptChoice;
    float newSalary;
    int updated = 0;

    if (employeeCount == 0)
    {
        printf("\nNo employee records found.\n");
        return;
    }

    printf("\nEnter Employee ID to update: ");
    scanf("%d", &searchId);

    for (i = 0; i < employeeCount; i++)
    {
        if (employees[i].employeeId == searchId && employees[i].active == 1)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
    {
        printf("Active employee with ID %d not found.\n", searchId);
        return;
    }

    printf("\nUpdating Employee: %s (ID: %d)\n", employees[idx].name, employees[idx].employeeId);
    printf("1. Update Name\n");
    printf("2. Update Designation\n");
    printf("3. Update Department\n");
    printf("4. Update Basic Salary\n");
    printf("5. Cancel\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
        printf("Enter new Name (single word): ");
        scanf("%49s", employees[idx].name);
        updated = 1;
        break;
    case 2:
        printf("Enter new Designation (single word): ");
        scanf("%29s", employees[idx].designation);
        updated = 1;
        break;
    case 3:
        printf("Select new Department (1. HR, 2. IT, 3. Accounts): ");
        scanf("%d", &deptChoice);
        if (deptChoice == 1)
        {
            strcpy(employees[idx].department, "HR");
            updated = 1;
        }
        else if (deptChoice == 2)
        {
            strcpy(employees[idx].department, "IT");
            updated = 1;
        }
        else if (deptChoice == 3)
        {
            strcpy(employees[idx].department, "Accounts");
            updated = 1;
        }
        else
        {
            printf("Invalid department choice! Update cancelled.\n");
        }
        break;
    case 4:
        printf("Enter new Monthly Basic Salary: ");
        scanf("%f", &newSalary);
        if (newSalary > 0)
        {
            employees[idx].basicSalary = newSalary;
            updated = 1;
        }
        else
        {
            printf("Error: Salary must be greater than 0! Update cancelled.\n");
        }
        break;
    case 5:
        printf("Update cancelled.\n");
        break;
    default:
        printf("Invalid choice!\n");
        break;
    }

    if (updated == 1)
    {
        saveAll();
        printf("Employee ID %d updated successfully!\n", searchId);
    }
}

void deleteEmployee(void)
{
    int searchId;
    int i;
    int idx = -1;
    int confirm;

    if (employeeCount == 0)
    {
        printf("\nNo employee records found.\n");
        return;
    }

    printf("\nEnter Employee ID to delete: ");
    scanf("%d", &searchId);

    for (i = 0; i < employeeCount; i++)
    {
        if (employees[i].employeeId == searchId && employees[i].active == 1)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
    {
        printf("Active employee with ID %d not found.\n", searchId);
        return;
    }

    printf("Are you sure you want to delete %s (ID: %d)? (1 = Yes, 0 = No): ",
           employees[idx].name, employees[idx].employeeId);
    scanf("%d", &confirm);

    if (confirm == 1)
    {
        employees[idx].active = 0;
        saveAll();
        printf("Employee ID %d marked as inactive (deleted).\n", searchId);
    }
    else
    {
        printf("Deletion cancelled.\n");
    }
}

void userRegistration(void)
{
    int empId;
    int i;
    int empFound = 0;
    char typedName[50];
    if (userCount >= MAX_USERS)
    {
        printf("User storage is full.\n");
        return;
    }
    printf("Enter Employee ID to register: ");
    scanf("%d", &empId);

    for (i = 0; i < employeeCount; i++)
    {
        if (employees[i].employeeId == empId && employees[i].active == 1)
        {
            empFound = 1;
            break;
        }
    }

    if (empFound == 0)
    {
        printf("Active Employee ID not found. Ask Admin to add you first.\n");
        return;
    }

    printf("Enter your name as the admin entered it: ");
    scanf("%49s", typedName);
    if (strcmp(employees[i].name, typedName) != 0)
    {
        printf("Name does not match.\n");
        return;
    }

    for (i = 0; i < userCount; i++)
    {
        if (users[i].employeeId == empId)
        {
            printf("Already registered! Please login.\n");
            return;
        }
    }
    users[userCount].employeeId = empId;

    printf("Enter password (single word): ");
    scanf("%29s", users[userCount].password);

    userCount++;
    saveAll();

    printf("Registration successful! You can now login.\n");
}

int userLogin(void)
{
    int empId;
    char password[30];
    int i;
    int j;
    if (userCount == 0)
    {
        printf("No registered users yet.\n");
        return -1;
    }
    printf("Enter Employee ID: ");
    scanf("%d", &empId);

    printf("Enter Password: ");
    scanf("%29s", password);
    for (i = 0; i < userCount; i++)
    {
        if (users[i].employeeId == empId && strcmp(users[i].password, password) == 0)
        {

            for (j = 0; j < employeeCount; j++)
            {
                if (employees[j].employeeId == empId && employees[j].active == 1)
                {
                    printf("Login successful! Welcome, %s!\n", employees[j].name);
                    return empId;
                }
            }

            printf("Account is inactive. Contact Admin.\n");
            return -1;
        }
    }

    printf("Invalid Employee ID or Password!\n");
    return -1;
}

void recordAttendance(void)
{
    int empId;
    int month;
    int year;
    int days;
    int i;
    int empFound = 0;
    if (employeeCount == 0)
    {
        printf("No employees exist yet.\n");
        return;
    }
    printf("Enter Employee ID: ");
    scanf("%d", &empId);
    for (i = 0; i < employeeCount; i++)
    {
        if (employees[i].employeeId == empId && employees[i].active == 1)
        {
            empFound = 1;
            break;
        }
    }
    if (empFound == 0)
    {
        printf("Active employee not found.\n");
        return;
    }
    printf("Enter Month (1-12): ");
    scanf("%d", &month);
    if (month < 1 || month > 12)
    {
        printf("Invalid month!\n");
        return;
    }
    printf("Enter Year (2000-2100): ");
    scanf("%d", &year);
    if (year < 2000 || year > 2100)
    {
        printf("Invalid year!\n");
        return;
    }

    printf("Enter Days Present (0-30): ");
    scanf("%d", &days);
    if (days < 0 || days > 30)
    {
        printf("Invalid days! Must be between 0 and 30.\n");
        return;
    }
    for (i = 0; i < attendanceCount; i++)
    {
        if (attendances[i].employeeId == empId &&
            attendances[i].month == month &&
            attendances[i].year == year)
        {
            attendances[i].daysPresent = days;
            saveAll();
            printf("Existing attendance updated!\n");
            return;
        }
    }

    if (attendanceCount >= MAX_ATTENDANCE)
    {
        printf("Attendance storage is full.\n");
        return;
    }
    attendances[attendanceCount].employeeId = empId;
    attendances[attendanceCount].month = month;
    attendances[attendanceCount].year = year;
    attendances[attendanceCount].daysPresent = days;

    attendanceCount++;
    saveAll();
    printf("Attendance recorded successfully!\n");
}

void viewOwnAttendance(int employeeId)
{
    int i;
    int found = 0;
    float percent;

    printf("\n========================================\n");
    printf("      MY ATTENDANCE (ID: %d)\n", employeeId);
    printf("========================================\n");

    for (i = 0; i < attendanceCount; i++)
    {
        if (attendances[i].employeeId == employeeId)
        {
            percent = (attendances[i].daysPresent / 30.0) * 100.0;

            printf("Month        : %d\n", attendances[i].month);
            printf("Year         : %d\n", attendances[i].year);
            printf("Days Present : %d/30\n", attendances[i].daysPresent);
            printf("Attendance   : %.2f%%\n", percent);
            printf("----------------------------------------\n");

            found = 1;
        }
    }

    if (found == 0)
    {
        printf("No attendance records found yet.\n");
        printf("========================================\n");
    }
}

void userMenu(int employeeId)
{
    int choice = 0;

    while (choice != 5)
    {
        printf("\n+--------------------------------------+\n");
        printf("|      EMPLOYEE DASHBOARD (ID: %-4d)   |\n", employeeId);
        printf("+--------------------------------------+\n");
        printf("|  1. View Own Profile                 |\n");
        printf("|  2. View Own Attendance              |\n");
        printf("|  3. View Own Payslip                 |\n");
        printf("|  4. View Salary History              |\n");
        printf("|  5. Logout                           |\n");
        printf("+--------------------------------------+\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            viewOwnProfile(employeeId);
            break;
        case 2:
            viewOwnAttendance(employeeId);
            break;
        case 3:
            viewPayslip(employeeId);
            break;
        case 4:
            viewSalaryHistory(employeeId);
            break;
        case 5:
            printf("Logging out...\n");
            break;
        default:
            printf("Invalid choice! Try again.\n");
            break;
        }
    }
}

void calculatePayroll(void)
{
    int i, j, k;
    int month, year;
    int daysPresent;
    int attendanceFound;
    int payrollIndex;
    int changed = 0;
    float earnedBasic, hra, da;
    float grossSalary, deduction, netSalary;

    printf("\n===== Calculate Payroll =====\n");
    printf("Enter Month (1-12): ");
    scanf("%d", &month);
    printf("Enter Year: ");
    scanf("%d", &year);

    if (month < 1 || month > 12 || year < 2000 || year > 2100)
    {
        printf("\nInvalid Month!\n");
        return;
    }

    for (i = 0; i < employeeCount; i++)
    {
        if (employees[i].active == 1)
        {
            attendanceFound = 0;
            daysPresent = 0;

            for (j = 0; j < attendanceCount; j++)
            {
                if (attendances[j].employeeId == employees[i].employeeId &&
                    attendances[j].month == month &&
                    attendances[j].year == year)
                {
                    daysPresent = attendances[j].daysPresent;
                    attendanceFound = 1;
                    break;
                }
            }

            if (attendanceFound == 1)
            {
                earnedBasic = (employees[i].basicSalary / 30.0) * daysPresent;
                hra = (hraPercent / 100.0) * earnedBasic;
                da = (daPercent / 100.0) * earnedBasic;
                grossSalary = earnedBasic + hra + da;
                if (grossSalary == 0)
                {
                    deduction = 0;
                }
                else
                {
                    deduction = fixedDeduction;
                }
                netSalary = grossSalary - deduction;
                if (netSalary < 0)
                {
                    netSalary = 0;
                }

                payrollIndex = -1;
                for (k = 0; k < payrollCount; k++)
                {
                    if (payrolls[k].employeeId == employees[i].employeeId &&
                        payrolls[k].month == month &&
                        payrolls[k].year == year)
                    {
                        payrollIndex = k;
                        break;
                    }
                }

                if (payrollIndex == -1)
                {
                    if (payrollCount < MAX_PAYROLL)
                    {
                        payrollIndex = payrollCount;
                        payrollCount++;
                    }
                    else
                    {
                        printf("\nPayroll Array is Full!\n");
                    }
                }

                if (payrollIndex != -1)
                {
                    payrolls[payrollIndex].employeeId = employees[i].employeeId;
                    payrolls[payrollIndex].month = month;
                    payrolls[payrollIndex].year = year;
                    payrolls[payrollIndex].earnedBasic = earnedBasic;
                    payrolls[payrollIndex].hra = hra;
                    payrolls[payrollIndex].da = da;
                    payrolls[payrollIndex].grossSalary = grossSalary;
                    payrolls[payrollIndex].deduction = deduction;
                    payrolls[payrollIndex].netSalary = netSalary;
                    changed = 1;
                    printf("\nPayroll Calculated for Employee ID: %d\n", employees[i].employeeId);
                }
            }
            else
            {
                printf("\nAttendance Not Found for Employee ID: %d\n", employees[i].employeeId);
            }
        }
    }

    if (changed == 1)
    {
        saveAll();
        printf("\nPayroll Saved Successfully!\n");
    }
    else
    {
        printf("\nNo Payroll Records Updated.\n");
    }
}

void generateReports(void)
{
    int i, j;
    int month, year;
    int totalEmployees = 0;
    int hrCount = 0, itCount = 0, accCount = 0;
    float totalGross = 0, totalDeduction = 0, totalNet = 0;
    float hrGross = 0, hrDeduction = 0, hrNet = 0;
    float itGross = 0, itDeduction = 0, itNet = 0;
    float accGross = 0, accDeduction = 0, accNet = 0;

    printf("\n===== Generate Payroll Reports =====\n");
    printf("Enter Month (1-12): ");
    scanf("%d", &month);
    printf("Enter Year: ");
    scanf("%d", &year);

    if (month < 1 || month > 12 || year < 2000 || year > 2100)
    {
        printf("\nInvalid Month or Year!\n");
        return;
    }

    for (i = 0; i < payrollCount; i++)
    {
        if (payrolls[i].month == month && payrolls[i].year == year)
        {
            for (j = 0; j < employeeCount; j++)
            {
                if (employees[j].employeeId == payrolls[i].employeeId)
                {
                    totalEmployees++;
                    totalGross = totalGross + payrolls[i].grossSalary;
                    totalDeduction = totalDeduction + payrolls[i].deduction;
                    totalNet = totalNet + payrolls[i].netSalary;

                    if (strcmp(employees[j].department, "HR") == 0)
                    {
                        hrCount++;
                        hrGross = hrGross + payrolls[i].grossSalary;
                        hrDeduction = hrDeduction + payrolls[i].deduction;
                        hrNet = hrNet + payrolls[i].netSalary;
                    }
                    else if (strcmp(employees[j].department, "IT") == 0)
                    {
                        itCount++;
                        itGross = itGross + payrolls[i].grossSalary;
                        itDeduction = itDeduction + payrolls[i].deduction;
                        itNet = itNet + payrolls[i].netSalary;
                    }
                    else if (strcmp(employees[j].department, "Accounts") == 0)
                    {
                        accCount++;
                        accGross = accGross + payrolls[i].grossSalary;
                        accDeduction = accDeduction + payrolls[i].deduction;
                        accNet = accNet + payrolls[i].netSalary;
                    }
                    break;
                }
            }
        }
    }

    if (totalEmployees == 0)
    {
        printf("\nNo payroll records found for %02d/%d.\n", month, year);
        return;
    }

    printf("\n========== MONTHLY PAYROLL SUMMARY ==========\n");
    printf("Month: %d  Year: %d\n", month, year);
    printf("Total Employees Processed: %d\n", totalEmployees);
    printf("Total Gross Salary       : %.2f\n", totalGross);
    printf("Total Deductions         : %.2f\n", totalDeduction);
    printf("Total Net Salary         : %.2f\n", totalNet);

    printf("\n========== DEPARTMENT-WISE REPORT ==========\n");
    printf("\nHR Department\n");
    printf("Employees    : %d\n", hrCount);
    printf("Gross Salary : %.2f\n", hrGross);
    printf("Deduction    : %.2f\n", hrDeduction);
    printf("Net Salary   : %.2f\n", hrNet);

    printf("\nIT Department\n");
    printf("Employees    : %d\n", itCount);
    printf("Gross Salary : %.2f\n", itGross);
    printf("Deduction    : %.2f\n", itDeduction);
    printf("Net Salary   : %.2f\n", itNet);

    printf("\nAccounts Department\n");
    printf("Employees    : %d\n", accCount);
    printf("Gross Salary : %.2f\n", accGross);
    printf("Deduction    : %.2f\n", accDeduction);
    printf("Net Salary   : %.2f\n", accNet);
    printf("============================================\n");
}

void configurePayrollRules(void)
{
    float newHra, newDa, newDeduction;

    printf("\n===== Configure Payroll Rules =====\n");
    printf("Current HRA Percentage  : %.2f\n", hraPercent);
    printf("Current DA Percentage   : %.2f\n", daPercent);
    printf("Current Fixed Deduction : %.2f\n", fixedDeduction);

    printf("\nEnter NEW HRA Percentage: ");
    scanf("%f", &newHra);
    printf("Enter NEW DA Percentage: ");
    scanf("%f", &newDa);
    printf("Enter NEW Fixed Deduction: ");
    scanf("%f", &newDeduction);

    if (newHra < 0 || newHra > 100 || newDa < 0 || newDa > 100 || newDeduction < 0)
    {
        printf("\nError! Values are out of range.\n");
    }
    else
    {
        hraPercent = newHra;
        daPercent = newDa;
        fixedDeduction = newDeduction;
        saveAll();
        printf("\nPayroll Rules Updated Successfully!\n");
    }
}

void viewOwnProfile(int employeeId)
{
    int i;

    for (i = 0; i < employeeCount; i++)
    {
        if (employees[i].employeeId == employeeId && employees[i].active == 1)
        {
            printf("\n===== MY PROFILE =====\n");
            printf("Employee ID  : %d\n", employees[i].employeeId);
            printf("Name         : %s\n", employees[i].name);
            printf("Designation  : %s\n", employees[i].designation);
            printf("Department   : %s\n", employees[i].department);
            printf("Basic Salary : %.2f\n", employees[i].basicSalary);
            printf("======================\n");
            return;
        }
    }

    printf("Employee Profile Not Found!\n");
}

void viewPayslip(int employeeId)
{
    int i, j;
    int month, year;
    int found = 0;

    printf("\n===== View Payslip =====\n");
    printf("Enter Month (1-12): ");
    scanf("%d", &month);
    printf("Enter Year: ");
    scanf("%d", &year);

    for (i = 0; i < payrollCount; i++)
    {
        if (payrolls[i].employeeId == employeeId &&
            payrolls[i].month == month &&
            payrolls[i].year == year)
        {
            for (j = 0; j < employeeCount; j++)
            {
                if (employees[j].employeeId == employeeId)
                {
                    printf("\n========== EMPLOYEE PAYSLIP ==========\n");
                    printf("Employee ID  : %d\n", employeeId);
                    printf("Name         : %s\n", employees[j].name);
                    printf("Department   : %s\n", employees[j].department);
                    printf("Designation  : %s\n", employees[j].designation);
                    printf("--------------------------------------\n");
                    printf("Month: %d   Year: %d\n", payrolls[i].month, payrolls[i].year);
                    printf("--------------------------------------\n");
                    printf("Earned Basic : %.2f\n", payrolls[i].earnedBasic);
                    printf("HRA          : %.2f\n", payrolls[i].hra);
                    printf("DA           : %.2f\n", payrolls[i].da);
                    printf("--------------------------------------\n");
                    printf("Gross Salary : %.2f\n", payrolls[i].grossSalary);
                    printf("Deduction    : %.2f\n", payrolls[i].deduction);
                    printf("--------------------------------------\n");
                    printf("Net Salary   : %.2f\n", payrolls[i].netSalary);
                    printf("======================================\n");
                    found = 1;
                    break;
                }
            }
            break;
        }
    }

    if (found == 0)
    {
        printf("\nPayslip Not Found!\n");
    }
}

void viewSalaryHistory(int employeeId)
{
    int i;
    int found = 0;

    printf("\n===== Salary History =====\n");
    printf("Employee ID: %d\n", employeeId);

    for (i = 0; i < payrollCount; i++)
    {
        if (payrolls[i].employeeId == employeeId)
        {
            printf("--------------------------------------\n");
            printf("Month        : %d\n", payrolls[i].month);
            printf("Year         : %d\n", payrolls[i].year);
            printf("Earned Basic : %.2f\n", payrolls[i].earnedBasic);
            printf("HRA          : %.2f\n", payrolls[i].hra);
            printf("DA           : %.2f\n", payrolls[i].da);
            printf("Gross Salary : %.2f\n", payrolls[i].grossSalary);
            printf("Deduction    : %.2f\n", payrolls[i].deduction);
            printf("Net Salary   : %.2f\n", payrolls[i].netSalary);
            found = 1;
        }
    }

    if (found == 0)
    {
        printf("\nNo Salary History Found for this employee.\n");
    }
}
