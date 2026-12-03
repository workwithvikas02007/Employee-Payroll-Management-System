
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "employees.dat"

struct Employee {
    int id;
    char name[50];
    char department[50];
    char designation[50];
    float basicSalary;
    float hra;
    float da;
    float pf;
    float tax;
    float grossSalary;
    float netSalary;
};

void calculateSalary(struct Employee *e) {
    e->hra = e->basicSalary * 0.20;
    e->da = e->basicSalary * 0.10;
    e->pf = e->basicSalary * 0.12;
    e->grossSalary = e->basicSalary + e->hra + e->da;
    e->tax = e->grossSalary * 0.05;
    e->netSalary = e->grossSalary - e->pf - e->tax;
}

int idExists(int id) {
    FILE *fp = fopen(FILE_NAME, "rb");
    struct Employee e;

    if (fp == NULL)
        return 0;

    while (fread(&e, sizeof(e), 1, fp) == 1) {
        if (e.id == id) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void addEmployee() {
    FILE *fp;
    struct Employee e;

    printf("\n--- ADD EMPLOYEE ---\n");

    printf("Enter Employee ID: ");
    scanf("%d", &e.id);

    if (idExists(e.id)) {
        printf("Employee ID already exists!\n");
        return;
    }

    printf("Enter Employee Name: ");
    scanf(" %49[^\n]", e.name);

    printf("Enter Department: ");
    scanf(" %49[^\n]", e.department);

    printf("Enter Designation: ");
    scanf(" %49[^\n]", e.designation);

    printf("Enter Basic Salary: ");
    scanf("%f", &e.basicSalary);

    if (e.basicSalary < 0) {
        printf("Invalid salary!\n");
        return;
    }

    calculateSalary(&e);

    fp = fopen(FILE_NAME, "ab");

    if (fp == NULL) {
        printf("Unable to open file!\n");
        return;
    }

    fwrite(&e, sizeof(e), 1, fp);
    fclose(fp);

    printf("\nEmployee added successfully!\n");
    printf("Net Salary: %.2f\n", e.netSalary);
}

void displayEmployees() {
    FILE *fp = fopen(FILE_NAME, "rb");
    struct Employee e;
    int count = 0;

    if (fp == NULL) {
        printf("\nNo employee records found!\n");
        return;
    }

    printf("\n========== EMPLOYEE RECORDS ==========\n");

    while (fread(&e, sizeof(e), 1, fp) == 1) {
        printf("\nEmployee ID: %d\n", e.id);
        printf("Name: %s\n", e.name);
        printf("Department: %s\n", e.department);
        printf("Designation: %s\n", e.designation);
        printf("Basic Salary: %.2f\n", e.basicSalary);
        printf("HRA: %.2f\n", e.hra);
        printf("DA: %.2f\n", e.da);
        printf("PF: %.2f\n", e.pf);
        printf("Tax: %.2f\n", e.tax);
        printf("Gross Salary: %.2f\n", e.grossSalary);
        printf("Net Salary: %.2f\n", e.netSalary);

        count++;
    }

    if (count == 0)
        printf("No employee records found!\n");

    fclose(fp);
}

void searchEmployee() {
    FILE *fp = fopen(FILE_NAME, "rb");
    struct Employee e;
    int id, found = 0;

    printf("\nEnter Employee ID to search: ");
    scanf("%d", &id);

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    while (fread(&e, sizeof(e), 1, fp) == 1) {
        if (e.id == id) {
            printf("\nEmployee Found!\n");
            printf("ID: %d\n", e.id);
            printf("Name: %s\n", e.name);
            printf("Department: %s\n", e.department);
            printf("Designation: %s\n", e.designation);
            printf("Gross Salary: %.2f\n", e.grossSalary);
            printf("Net Salary: %.2f\n", e.netSalary);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Employee not found!\n");

    fclose(fp);
}

void updateEmployee() {
    FILE *fp = fopen(FILE_NAME, "rb+");
    struct Employee e;
    int id, found = 0;

    printf("\nEnter Employee ID to update: ");
    scanf("%d", &id);

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    while (fread(&e, sizeof(e), 1, fp) == 1) {
        if (e.id == id) {
            printf("Enter New Name: ");
            scanf(" %49[^\n]", e.name);

            printf("Enter New Department: ");
            scanf(" %49[^\n]", e.department);

            printf("Enter New Designation: ");
            scanf(" %49[^\n]", e.designation);

            printf("Enter New Basic Salary: ");
            scanf("%f", &e.basicSalary);

            if (e.basicSalary < 0) {
                printf("Invalid salary!\n");
                fclose(fp);
                return;
            }

            calculateSalary(&e);

            fseek(fp, -(long)sizeof(e), SEEK_CUR);
            fwrite(&e, sizeof(e), 1, fp);

            printf("Employee updated successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Employee not found!\n");

    fclose(fp);
}

void deleteEmployee() {
    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");

    struct Employee e;
    int id, found = 0;

    printf("\nEnter Employee ID to delete: ");
    scanf("%d", &id);

    if (fp == NULL || temp == NULL) {
        printf("Unable to open files!\n");

        if (fp != NULL) fclose(fp);
        if (temp != NULL) fclose(temp);
        return;
    }

    while (fread(&e, sizeof(e), 1, fp) == 1) {
        if (e.id == id) {
            found = 1;
        } else {
            fwrite(&e, sizeof(e), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        if (remove(FILE_NAME) != 0 ||
            rename("temp.dat", FILE_NAME) != 0) {
            printf("Error updating employee file!\n");
        } else {
            printf("Employee deleted successfully!\n");
        }
    } else {
        remove("temp.dat");
        printf("Employee not found!\n");
    }
}

void salarySlip() {
    FILE *fp = fopen(FILE_NAME, "rb");
    struct Employee e;
    int id, found = 0;

    printf("\nEnter Employee ID: ");
    scanf("%d", &id);

    if (fp == NULL) {
        printf("No employee records found!\n");
        return;
    }

    while (fread(&e, sizeof(e), 1, fp) == 1) {
        if (e.id == id) {
            printf("\n========== SALARY SLIP ==========\n");
            printf("Employee ID : %d\n", e.id);
            printf("Name        : %s\n", e.name);
            printf("Department  : %s\n", e.department);
            printf("---------------------------------\n");
            printf("Basic Salary: %.2f\n", e.basicSalary);
            printf("HRA         : %.2f\n", e.hra);
            printf("DA          : %.2f\n", e.da);
            printf("Gross Salary: %.2f\n", e.grossSalary);
            printf("PF Deduction: %.2f\n", e.pf);
            printf("Tax         : %.2f\n", e.tax);
            printf("---------------------------------\n");
            printf("NET SALARY  : %.2f\n", e.netSalary);
            printf("=================================\n");

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Employee not found!\n");

    fclose(fp);
}

int main() {
    int choice;

    do {
        printf("\n\n");
        printf("====================================\n");
        printf("   EMPLOYEE PAYROLL MANAGEMENT\n");
        printf("====================================\n");
        printf("1. Add Employee\n");
        printf("2. Display All Employees\n");
        printf("3. Search Employee\n");
        printf("4. Update Employee\n");
        printf("5. Delete Employee\n");
        printf("6. Generate Salary Slip\n");
        printf("7. Exit\n");
        printf("====================================\n");

        printf("Enter Your Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return 1;
        }

        switch (choice) {
            case 1:
                addEmployee();
                break;

            case 2:
                displayEmployees();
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
                salarySlip();
                break;

            case 7:
                printf("Thank you for using Payroll System!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 7);

    return 0;
}
