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




void mainMenu(void); //done
int adminLogin(void); //done
void userRegistration(void);
int userLogin(void);
void adminMenu(void); //done
void userMenu(int employeeId);
void viewOwnAttendance(int employeeId);
void loadAll(void); //done
void saveAll(void); //done


void addEmployee(void); //done
void viewEmployees(void);  //done
void searchEmployee(void); //done
void updateEmployee(void); //done
void deleteEmployee(void); //done
void recordAttendance(void); //done
void calculatePayroll(void); //done
void generateReports(void); //done
void configurePayrollRules(void); //done


void viewOwnProfile(int employeeId);
void viewPayslip(int employeeId);
void viewSalaryHistory(int employeeId);




int main() {
    
    loadAll();
    mainMenu();
    saveAll();
    





    return 0;
}


void mainMenu(void) {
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
            if(adminLogin() ==1){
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



int adminLogin(void){
    char username[30];
    char password[30];
    printf("Enter Your Username : ");
    scanf("%s", username);
    printf("Enter Your Password : ");
    scanf("%s", password);


    if(strcmp(username, "admin") == 0 && strcmp(password, "admin123") == 0 ){
        printf("Admin Logging in .......\n");
        printf("ACCESS GRANTED\n");
        return 1;

    }else{
        printf("Invalid login Credentials!!!\n");
        printf("ACCESS DENIED!!!\n");
        return 0;
    }


}

void adminMenu(void){
    int choice = 0;

    while(choice !=10){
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

        switch (choice) {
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




void loadAll(void) { 
    FILE *fp;
    int tempCount = 0;



    fp = fopen(EMP_FILE, "rb");
    if (fp == NULL) {
        employeeCount =0;
    }
    else{
        if (fread(&tempCount, sizeof(int), 1, fp) == 1) {
            if (tempCount >= 0 && tempCount <= MAX_EMPLOYEES) {
                employeeCount = fread(employees, sizeof(struct Employee), tempCount, fp);
            } else {
                employeeCount = 0;
            }
        } else {
            employeeCount = 0;
        }
        fclose(fp);
    }




    fp = fopen(USER_FILE, "rb");
    if (fp == NULL) {
        userCount = 0;
    }
    else{
        if (fread(&tempCount, sizeof(int), 1, fp) == 1) {
            if (tempCount >= 0 && tempCount <= MAX_USERS) {
                userCount = fread(users, sizeof(struct User), tempCount, fp);
            } else {
                userCount = 0;
            }
        } else {
            userCount = 0;
        }
        fclose(fp);
    }




    fp = fopen(ATT_FILE, "rb");
    if (fp == NULL) {
        attendanceCount = 0;
    }
    else{
        if (fread(&tempCount, sizeof(int), 1, fp) == 1) {
            if (tempCount >= 0 && tempCount <= MAX_ATTENDANCE) {
                attendanceCount = fread(attendances, sizeof(struct Attendance), tempCount, fp);
            } else {
                attendanceCount = 0;
            }
        } else {
            attendanceCount = 0;
        }
        fclose(fp);
    }





    fp = fopen(PAY_FILE, "rb");
    if (fp == NULL) {
        payrollCount = 0;
    }
    else{
        if (fread(&tempCount, sizeof(int), 1, fp) == 1) {
            if (tempCount >= 0 && tempCount <= MAX_PAYROLL) {
                payrollCount = fread(payrolls, sizeof(struct Payroll), tempCount, fp);
            } else {
                payrollCount = 0;
            }
        } else {
            payrollCount = 0;
        }
        fclose(fp);
    }


    struct PayrollRules rules;
    fp = fopen(SETTINGS_FILE, "rb");
    if(fp != NULL){
        
        if(fread(&rules, sizeof(struct PayrollRules), 1, fp) == 1){
            hraPercent = rules.hraPercent;
            daPercent = rules.daPercent;
            fixedDeduction = rules.fixedDeduction;
        }
        fclose(fp);
    }


}




void saveAll(void) { 
    FILE *fp;
    fp = fopen(EMP_FILE , "wb");
    if(fp == NULL){
        printf("ERROR : Could not save employees.dat\n");
    } 
    else{
        fwrite(&employeeCount, sizeof(int),1,fp);
        if(employeeCount>0){
           int written = fwrite(employees, sizeof(struct Employee),employeeCount,fp);
           if(written != employeeCount){
            printf("Warning!!! only %d of %d employees were saved. \n", written , employeeCount);
           }
        }
        fclose(fp);
    } 



    fp = fopen(USER_FILE , "wb");
    if(fp == NULL){
        printf("ERROR : Could not save users.dat\n");
    }
    else{
        fwrite(&userCount,sizeof(int),1,fp);
        if (userCount>0)
        {
            int written = fwrite(users, sizeof(struct User),userCount , fp);
            if (written != userCount){
                printf("Warning!!! only %d of %d users were saved. \n", written , userCount);
            }
        }
        fclose(fp);
    }





        fp = fopen(ATT_FILE, "wb");
    if (fp == NULL) {
        printf("Error: Could not save attendance.dat\n");
    } else {
        fwrite(&attendanceCount, sizeof(int), 1, fp);
        if (attendanceCount > 0) {
            if (fwrite(attendances, sizeof(struct Attendance), attendanceCount, fp) != (size_t)attendanceCount) {
                printf("Warning: Could not write all attendance records.\n");
            }
        }
        fclose(fp);
    }




        fp = fopen(PAY_FILE, "wb");
    if (fp == NULL) {
        printf("Error: Could not save payroll.dat\n");
    } else {
        fwrite(&payrollCount, sizeof(int), 1, fp);
        if (payrollCount > 0) {
            if (fwrite(payrolls, sizeof(struct Payroll), payrollCount, fp) != (size_t)payrollCount) {
                printf("Warning: Could not write all payroll records.\n");
            }
        }
        fclose(fp);
    }



    struct PayrollRules rules;
    rules.hraPercent = hraPercent;
    rules.daPercent = daPercent;
    rules.fixedDeduction = fixedDeduction;
    fp = fopen(SETTINGS_FILE , "wb");
    if(fp == NULL){
        printf("ERROR : Could not save settings.dat\n");
    }else{
        if(fwrite(&rules,sizeof(struct PayrollRules),1,fp) != 1){
            printf("WARNING : could not save payroll rules.\n");
        }
    
        fclose(fp);
    }

}



void addEmployee(void) {
    struct Employee temp;
    int i;
    int deptChoice;

    if (employeeCount >= MAX_EMPLOYEES) {
        printf("Error: Employee list is full!\n");
        return;
    }

    printf("\n=== ADD NEW EMPLOYEE ===\n");
    printf("Enter Employee ID: ");
    scanf("%d", &temp.employeeId);

    if (temp.employeeId <= 0) {
        printf("Error: Employee ID must be a positive number!\n");
        return;
    }

    for (i = 0; i < employeeCount; i++) {
        if (employees[i].employeeId == temp.employeeId) {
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

    switch (deptChoice) {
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

    if (temp.basicSalary <= 0) {
        printf("Error: Basic salary must be greater than 0!\n");
        return;
    }

    temp.active = 1;
    employees[employeeCount] = temp;
    employeeCount++;

    saveAll();
    printf("Employee %s (ID: %d) added successfully!\n", temp.name, temp.employeeId);
}

void viewEmployees(void) {
    int i;
    int activeFound = 0;

    if (employeeCount == 0) {
        printf("\nNo employee records found.\n");
        return;
    }

    printf("\n+--------------------------------------+\n");
    printf("|          ACTIVE EMPLOYEE LIST        |\n");
    printf("+--------------------------------------+\n");
    for (i = 0; i < employeeCount; i++) {
        if (employees[i].active == 1) {
            printf("|  Employee ID : %-21d |\n", employees[i].employeeId);
            printf("|  Name        : %-21s |\n", employees[i].name);
            printf("|  Designation : %-21s |\n", employees[i].designation);
            printf("|  Department  : %-21s |\n", employees[i].department);
            printf("|  Salary      : %-21.2f |\n", employees[i].basicSalary);
            printf("+--------------------------------------+\n");
            activeFound++;
        }
    }

    if (activeFound == 0) {
        printf("No active employees to display.\n");
    }
  
}

void searchEmployee(void) {
    int searchId;
    int i;
    int found = 0;

    if (employeeCount == 0) {
        printf("\nNo employee records found.\n");
        return;
    }

    printf("\nEnter Employee ID to search: ");
    scanf("%d", &searchId);

    for (i = 0; i < employeeCount; i++) {
        if (employees[i].employeeId == searchId && employees[i].active == 1) {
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

    if (found == 0) {
        printf("Active employee with ID %d not found.\n", searchId);
    }
}

void updateEmployee(void) {
    int searchId;
    int i;
    int idx = -1;
    int choice;
    int deptChoice;
    float newSalary;
    int updated = 0;

    if (employeeCount == 0) {
        printf("\nNo employee records found.\n");
        return;
    }

    printf("\nEnter Employee ID to update: ");
    scanf("%d", &searchId);

    for (i = 0; i < employeeCount; i++) {
        if (employees[i].employeeId == searchId && employees[i].active == 1) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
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

    switch (choice) {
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
            if (deptChoice == 1) {
                strcpy(employees[idx].department, "HR");
                updated = 1;
            } else if (deptChoice == 2) {
                strcpy(employees[idx].department, "IT");
                updated = 1;
            } else if (deptChoice == 3) {
                strcpy(employees[idx].department, "Accounts");
                updated = 1;
            } else {
                printf("Invalid department choice! Update cancelled.\n");
            }
            break;
        case 4:
            printf("Enter new Monthly Basic Salary: ");
            scanf("%f", &newSalary);
            if (newSalary > 0) {
                employees[idx].basicSalary = newSalary;
                updated = 1;
            } else {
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

    if (updated == 1) {
        saveAll();
        printf("Employee ID %d updated successfully!\n", searchId);
    }
}

void deleteEmployee(void) {
    int searchId;
    int i;
    int idx = -1;
    int confirm;

    if (employeeCount == 0) {
        printf("\nNo employee records found.\n");
        return;
    }

    printf("\nEnter Employee ID to delete: ");
    scanf("%d", &searchId);

    for (i = 0; i < employeeCount; i++) {
        if (employees[i].employeeId == searchId && employees[i].active == 1) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        printf("Active employee with ID %d not found.\n", searchId);
        return;
    }

    printf("Are you sure you want to delete %s (ID: %d)? (1 = Yes, 0 = No): ",
           employees[idx].name, employees[idx].employeeId);
    scanf("%d", &confirm);

    if (confirm == 1) {
        employees[idx].active = 0;
        saveAll();
        printf("Employee ID %d marked as inactive (deleted).\n", searchId);
    } else {
        printf("Deletion cancelled.\n");
    }
}





void userRegistration(void) { printf("Coming soon...\n"); }



int userLogin(void) {

printf("Coming soon...\n");

return -1; 

}


void userMenu(int employeeId) { printf("Coming soon...\n"); }

void viewOwnAttendance(int employeeId) { printf("Coming soon...\n"); }





void recordAttendance(void) { printf("Coming soon...\n"); }

void calculatePayroll(void) { printf("Coming soon...\n"); }

void generateReports(void) { printf("Coming soon...\n"); }

void configurePayrollRules(void) { printf("Coming soon...\n"); }

void viewOwnProfile(int employeeId) { printf("Coming soon...\n"); }

void viewPayslip(int employeeId) { printf("Coming soon...\n"); }

void viewSalaryHistory(int employeeId) { printf("Coming soon...\n"); }




























