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
struct Attendance attendance[MAX_ATTENDANCE];
struct Payroll payroll[MAX_PAYROLL];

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
        printf("\n ===Payroll Management System===\n");
        printf("\n ~~~~~MAIN MENU~~~~~ \n");
        printf("1. Admin Login\n");
        printf("2. User Registration\n");
        printf("3. User Login\n");
        printf("4. Exit\n");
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


    if(strcmp(username, "Arnab") == 0 && strcmp(password, "arnab123") == 0 ){
        printf("Admin Logging in .......\n");
        printf("ACCESS GRANTED");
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
        printf("\n=== ADMIN DASHBOARD ===\n");
        printf("1. Add Employee\n");
        printf("2. View Employees\n");
        printf("3. Search Employee\n");
        printf("4. Update Employee\n");
        printf("5. Delete Employee\n");
        printf("6. Record Attendance\n");
        printf("7. Calculate Payroll\n");
        printf("8. Generate Reports\n");
        printf("9. Configure Payroll Rules\n");
        printf("10. Logout\n");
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































//! PLACE HOLDERS, WILL DELETE LATER
// === PLACEHOLDER STUBS (DELETE THESE AS YOU WRITE THE REAL CODE) ===

void loadAll(void) { printf("Coming soon...\n"); }
void saveAll(void) { printf("Coming soon...\n"); }
void userRegistration(void) { printf("Coming soon...\n"); }

int userLogin(void) { 
    printf("Coming soon...\n"); 
    return -1; // -1 means login failed
}

void userMenu(int employeeId) { printf("Coming soon...\n"); }
void viewOwnAttendance(int employeeId) { printf("Coming soon...\n"); }
void addEmployee(void) { printf("Coming soon...\n"); }
void viewEmployees(void) { printf("Coming soon...\n"); }
void searchEmployee(void) { printf("Coming soon...\n"); }
void updateEmployee(void) { printf("Coming soon...\n"); }
void deleteEmployee(void) { printf("Coming soon...\n"); }
void recordAttendance(void) { printf("Coming soon...\n"); }
void calculatePayroll(void) { printf("Coming soon...\n"); }
void generateReports(void) { printf("Coming soon...\n"); }
void configurePayrollRules(void) { printf("Coming soon...\n"); }
void viewOwnProfile(int employeeId) { printf("Coming soon...\n"); }
void viewPayslip(int employeeId) { printf("Coming soon...\n"); }
void viewSalaryHistory(int employeeId) { printf("Coming soon...\n"); }