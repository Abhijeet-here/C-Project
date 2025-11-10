/*================================================================================
    PAYROLL AND HR MANAGEMENT SYSTEM IN C
    Console-based application for employee records, payroll, and HR features
================================================================================*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// CONSTANTS
#define MAX_EMPLOYEES 100
#define FILE_NAME "employees.dat"

// STRUCTURE DEFINITION
struct Employee {
    int empId;
    char name[50];
    int age;
    char gender;
    char designation[50];
    char department[50];
    char joiningDate[15];
    char phone[15];
    float basicSalary;
    float hra;
    float ta;
    float da;
    float bonus;
    float pf;
    float esi;
    float pt;
    float incomeTax;
    float grossSalary;
    float totalDeductions;
    float netSalary;
    int presentDays;
    int absentDays;
    int workingHours;
};

struct Employee employees[MAX_EMPLOYEES];
int employeeCount = 0;

// FUNCTION PROTOTYPES
void mainMenu();
void addEmployee();
void displayAllEmployees();
void searchEmployee();
void updateEmployee();
void deleteEmployee();
void calculateSalary(struct Employee *emp);
void generatePayslip(int empId);
void markAttendance();
void viewAttendance();
void saveToFile();
void loadFromFile();
void clearScreen();
void pauseScreen();

// MAIN FUNCTION
int main() {
    loadFromFile(); // Load data if exists
    mainMenu();
    return 0;
}

// MAIN MENU
void mainMenu() {
    int choice;
    while(1) {
        clearScreen();
        printf("\n╔════════════════════════════════════════════════════════════╗\n");
        printf("║     PAYROLL AND HR MANAGEMENT SYSTEM                     ║\n");
        printf("╠════════════════════════════════════════════════════════════╣\n");
        printf("║  1. Add New Employee                                     ║\n");
        printf("║  2. Display All Employees                                ║\n");
        printf("║  3. Search Employee                                      ║\n");
        printf("║  4. Update Employee Details                              ║\n");
        printf("║  5. Delete Employee                                      ║\n");
        printf("║  6. Calculate Salary                                     ║\n");
        printf("║  7. Generate Payslip                                     ║\n");
        printf("║  8. Mark Attendance                                      ║\n");
        printf("║  9. View Attendance                                      ║\n");
        printf("║  0. Exit                                                 ║\n");
        printf("╚════════════════════════════════════════════════════════════╝\n");
        printf("\n  Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addEmployee(); break;
            case 2: displayAllEmployees(); break;
            case 3: searchEmployee(); break;
            case 4: updateEmployee(); break;
            case 5: deleteEmployee(); break;
            case 6: {
                int id;
                printf("\n  Enter Employee ID: ");
                scanf("%d", &id);
                for(int i = 0; i < employeeCount; i++) {
                    if(employees[i].empId == id) {
                        calculateSalary(&employees[i]);
                        printf("\n  Salary calculated successfully!\n");
                        break;
                    }
                }
                pauseScreen();
                break;
            }
            case 7: {
                int id;
                printf("\n  Enter Employee ID: ");
                scanf("%d", &id);
                generatePayslip(id);
                pauseScreen();
                break;
            }
            case 8: markAttendance(); break;
            case 9: viewAttendance(); break;
            case 0:
                saveToFile();
                printf("\n  Thank you for using the system!\n");
                exit(0);
            default:
                printf("\n  Invalid choice! Please try again.\n");
                pauseScreen();
        }
    }
}

// ADD EMPLOYEE
void addEmployee() {
    clearScreen();
    if(employeeCount >= MAX_EMPLOYEES) {
        printf("\n  Maximum employee limit reached!\n");
        pauseScreen();
        return;
    }
    struct Employee newEmp;

    printf("\n╔════════════════════════════════════════╗\n");
    printf("║     ADD NEW EMPLOYEE                   ║\n");
    printf("╚════════════════════════════════════════╝\n");
    printf("\n  Enter Employee ID: ");
    scanf("%d", &newEmp.empId);
    printf("  Enter Name: ");
    getchar();
    fgets(newEmp.name, sizeof(newEmp.name), stdin);
    newEmp.name[strcspn(newEmp.name, "\n")] = 0;
    printf("  Enter Age: ");
    scanf("%d", &newEmp.age);
    printf("  Enter Gender (M/F): ");
    scanf(" %c", &newEmp.gender);
    printf("  Enter Designation: ");
    getchar();
    fgets(newEmp.designation, sizeof(newEmp.designation), stdin);
    newEmp.designation[strcspn(newEmp.designation, "\n")] = 0;
    printf("  Enter Department: ");
    fgets(newEmp.department, sizeof(newEmp.department), stdin);
    newEmp.department[strcspn(newEmp.department, "\n")] = 0;
    printf("  Enter Joining Date (DD/MM/YYYY): ");
    fgets(newEmp.joiningDate, sizeof(newEmp.joiningDate), stdin);
    newEmp.joiningDate[strcspn(newEmp.joiningDate, "\n")] = 0;
    printf("  Enter Phone Number: ");
    fgets(newEmp.phone, sizeof(newEmp.phone), stdin);
    newEmp.phone[strcspn(newEmp.phone, "\n")] = 0;
    printf("  Enter Basic Salary: ");
    scanf("%f", &newEmp.basicSalary);

    newEmp.presentDays = 0; newEmp.absentDays = 0; newEmp.workingHours = 0;
    calculateSalary(&newEmp);

    employees[employeeCount++] = newEmp;

    printf("\n  Employee added successfully!\n");
    saveToFile();
    pauseScreen();
}

// DISPLAY ALL EMPLOYEES
void displayAllEmployees() {
    clearScreen();
    if(employeeCount == 0) {
        printf("\n  No employee records found!\n");
        pauseScreen();
        return;
    }
    printf("\n╔════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                          EMPLOYEE RECORDS LIST                                   ║\n");
    printf("╠════════╦═══════════════════╦════════╦════════════════╦════════════════╦═══════════╣\n");
    printf("║  ID    ║  Name             ║  Age   ║  Designation   ║  Department    ║  Salary   ║\n");
    printf("╠════════╬═══════════════════╬════════╬════════════════╬════════════════╬═══════════╣\n");
    for(int i = 0; i < employeeCount; i++) {
        printf("║ %-6d ║ %-17s ║ %-6d ║ %-14s ║ %-14s ║ %9.2f ║\n",
            employees[i].empId, employees[i].name,
            employees[i].age, employees[i].designation,
            employees[i].department, employees[i].netSalary);
    }
    printf("╚════════╩═══════════════════╩════════╩════════════════╩════════════════╩═══════════╝\n");
    pauseScreen();
}

// SEARCH EMPLOYEE
void searchEmployee() {
    clearScreen();
    int id, found = 0;
    printf("\n  Enter Employee ID to Search: ");
    scanf("%d", &id);
    for(int i=0; i<employeeCount; i++) {
        if(employees[i].empId == id) {
            found = 1;
            printf("\nEMPLOYEE DETAILS:\n");
            printf("  ID: %d\n", employees[i].empId);
            printf("  Name: %s\n", employees[i].name);
            printf("  Age: %d\n", employees[i].age);
            printf("  Gender: %c\n", employees[i].gender);
            printf("  Designation: %s\n", employees[i].designation);
            printf("  Department: %s\n", employees[i].department);
            printf("  Joining Date: %s\n", employees[i].joiningDate);
            printf("  Phone: %s\n", employees[i].phone);
            printf("  Net Salary: %.2f\n", employees[i].netSalary);
            break;
        }
    }
    if(!found) printf("\n  Employee not found!\n");
    pauseScreen();
}

// UPDATE EMPLOYEE
void updateEmployee() {
    clearScreen();
    int id, found = 0;
    printf("\n  Enter Employee ID to Update: ");
    scanf("%d", &id);
    for(int i=0; i<employeeCount; i++) {
        if(employees[i].empId == id) {
            found = 1;
            printf("\n  Updating Details for %s\n", employees[i].name);
            printf("  New Basic Salary: ");
            scanf("%f", &employees[i].basicSalary);
            calculateSalary(&employees[i]);
            printf("  New Phone Number: ");
            getchar();
            fgets(employees[i].phone, sizeof(employees[i].phone), stdin);
            employees[i].phone[strcspn(employees[i].phone, "\n")] = 0;
            printf("  New Designation: ");
            fgets(employees[i].designation, sizeof(employees[i].designation), stdin);
            employees[i].designation[strcspn(employees[i].designation, "\n")] = 0;
            printf("  Employee updated successfully!\n");
            saveToFile();
            break;
        }
    }
    if(!found) printf("\n  Employee not found!\n");
    pauseScreen();
}

// DELETE EMPLOYEE
void deleteEmployee() {
    clearScreen();
    int id, found = 0;
    printf("\n  Enter Employee ID to Delete: ");
    scanf("%d", &id);
    for(int i=0; i<employeeCount; i++) {
        if(employees[i].empId == id) {
            found = 1;
            for(int j=i; j<employeeCount-1; j++) employees[j]=employees[j+1];
            employeeCount--;
            printf("  Employee deleted successfully!\n");
            saveToFile();
            break;
        }
    }
    if(!found) printf("\n  Employee not found!\n");
    pauseScreen();
}

// SALARY CALCULATION FUNCTION
void calculateSalary(struct Employee *emp) {
    emp->hra = emp->basicSalary * 0.10;
    emp->ta = emp->basicSalary * 0.04;
    emp->da = emp->basicSalary * 0.05;
    emp->bonus = 5000.0;

    emp->grossSalary = emp->basicSalary + emp->hra + emp->ta + emp->da + emp->bonus;
    emp->pf = (emp->basicSalary + emp->da) * 0.12;
    emp->esi = (emp->grossSalary <= 21000) ? emp->grossSalary * 0.0075 : 0;
    emp->pt = 200.0;

    if(emp->grossSalary * 12 <= 250000) emp->incomeTax = 0;
    else if(emp->grossSalary * 12 <= 500000)
        emp->incomeTax = (emp->grossSalary * 12 - 250000) * 0.05 / 12;
    else
        emp->incomeTax = ((250000 * 0.05) + (emp->grossSalary * 12 - 500000) * 0.10) / 12;

    emp->totalDeductions = emp->pf + emp->esi + emp->pt + emp->incomeTax;
    emp->netSalary = emp->grossSalary - emp->totalDeductions;
}

// PAYSLIP GENERATION
void generatePayslip(int empId) {
    clearScreen();
    int found = 0;
    for(int i=0; i<employeeCount; i++) {
        if(employees[i].empId == empId) {
            found = 1;
            struct Employee emp = employees[i];
            printf("\n╔════════════════════════════════════════════════════════════╗\n");
            printf("║                    SALARY SLIP                           ║\n");
            printf("╠════════════════════════════════════════════════════════════╣\n");
            printf("║  Employee ID       : %-37d ║\n", emp.empId);
            printf("║  Employee Name     : %-37s ║\n", emp.name);
            printf("║  Designation       : %-37s ║\n", emp.designation);
            printf("║  Department        : %-37s ║\n", emp.department);
            printf("╠════════════════════════════════════════════════════════════╣\n");
            printf("║  EARNINGS                                        ║\n");
            printf("║  Basic Salary      : ₹%-36.2f ║\n", emp.basicSalary);
            printf("║  HRA (10%%)         : ₹%-36.2f ║\n", emp.hra);
            printf("║  TA (4%%)           : ₹%-36.2f ║\n", emp.ta);
            printf("║  DA (5%%)           : ₹%-36.2f ║\n", emp.da);
            printf("║  Bonus             : ₹%-36.2f ║\n", emp.bonus);
            printf("╠════════════════════════════════════════════════════════════╣\n");
            printf("║  GROSS SALARY      : ₹%-36.2f ║\n", emp.grossSalary);
            printf("╠════════════════════════════════════════════════════════════╣\n");
            printf("║  DEDUCTIONS                                        ║\n");
            printf("║  PF (12%%)           : ₹%-36.2f ║\n", emp.pf);
            printf("║  ESI (0.75%%)        : ₹%-36.2f ║\n", emp.esi);
            printf("║  Professional Tax   : ₹%-36.2f ║\n", emp.pt);
            printf("║  Income Tax         : ₹%-36.2f ║\n", emp.incomeTax);
            printf("╠════════════════════════════════════════════════════════════╣\n");
            printf("║  TOTAL DEDUCTIONS  : ₹%-36.2f ║\n", emp.totalDeductions);
            printf("╠════════════════════════════════════════════════════════════╣\n");
            printf("║  NET SALARY        : ₹%-36.2f ║\n", emp.netSalary);
            printf("╚════════════════════════════════════════════════════════════╝\n");
            break;
        }
    }
    if(!found) printf("\n  Employee not found!\n");
}

// ATTENDANCE MARKING
void markAttendance() {
    clearScreen();
    int id, found = 0;
    printf("\n  Enter Employee ID to Mark Attendance: ");
    scanf("%d", &id);
    for(int i=0; i<employeeCount; i++) {
        if(employees[i].empId == id) {
            found = 1;
            char status;
            printf("  Mark Present (P) or Absent (A)? ");
            scanf(" %c", &status);
            if(status == 'P' || status == 'p') employees[i].presentDays++;
            else if(status == 'A' || status == 'a') employees[i].absentDays++;
            printf("  Attendance marked!\n");
            saveToFile();
            break;
        }
    }
    if(!found) printf("\n  Employee not found!\n");
    pauseScreen();
}

// VIEW ATTENDANCE
void viewAttendance() {
    clearScreen();
    printf("\n╔═════════════════════════════════════════════╗\n");
    printf("║           ATTENDANCE RECORDS                ║\n");
    printf("╚═════════════════════════════════════════════╝\n");
    for(int i=0; i<employeeCount; i++) {
        printf("\n  ID: %d | Name: %s\n", employees[i].empId, employees[i].name);
        printf("  Present Days: %d | Absent Days: %d\n",
            employees[i].presentDays, employees[i].absentDays);
    }
    pauseScreen();
}

// FILE HANDLING
void saveToFile() {
    FILE *fp = fopen(FILE_NAME, "wb");
    if(fp == NULL) {
        printf("\n  Error opening file for write!\n");
        return;
    }
    fwrite(&employeeCount, sizeof(int), 1, fp);
    fwrite(employees, sizeof(struct Employee), employeeCount, fp);
    fclose(fp);
}

void loadFromFile() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if(fp == NULL) return;
    fread(&employeeCount, sizeof(int), 1, fp);
    fread(employees, sizeof(struct Employee), employeeCount, fp);
    fclose(fp);
}

// UTILITY FUNCTIONS
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    printf("\n  Press Enter to continue...");
    getchar();
    getchar();
}
