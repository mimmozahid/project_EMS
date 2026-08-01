#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <argon2.h>
#include "all_header.h"

void approveLeaveRequest()
{
    FILE *fp = fopen(LEAVE_FILE, "r");

    if (fp == NULL)
    {
        printf("No leave records found.\n");
        return;
    }

    Leave requests[1000];
    int total = 0;
    char line[300];

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0')
            continue;

        char *token;

        token = strtok(line, "|");
        if (!token) continue;
        requests[total].empId = atoi(token);

        token = strtok(NULL, "|");
        if (!token) continue;
        strcpy(requests[total].applyDate, token);

        token = strtok(NULL, "|");
        if (!token) continue;
        strcpy(requests[total].fromDate, token);

        token = strtok(NULL, "|");
        if (!token) continue;
        strcpy(requests[total].toDate, token);

        token = strtok(NULL, "|");
        if (!token) continue;
        strcpy(requests[total].reason, token);

        token = strtok(NULL, "|");
        if (!token) continue;
        requests[total].status = atoi(token);

        total++;
    }

    fclose(fp);

    int pendingCount = 0;
    for (int i = 0; i < total; i++)
    {
        if (requests[i].status == 0)
            pendingCount++;
    }

    if (pendingCount == 0)
    {
        printf("\nNo pending leave requests.\n");
        return;
    }

    int currentPending = 0;
    int modified = 0;

    printf("\n========== LEAVE REQUEST APPROVAL ==========\n");
    printf("Total pending requests: %d\n", pendingCount);

    for (int i = 0; i < total; i++)
    {
        if (requests[i].status == 0)
        {
            currentPending++;
            printf("\n--- Pending Request (%d of %d) ---\n", currentPending, pendingCount);
            printf("Employee ID : %d\n", requests[i].empId);
            printf("Apply Date  : %s\n", requests[i].applyDate);
            printf("From Date   : %s\n", requests[i].fromDate);
            printf("To Date     : %s\n", requests[i].toDate);
            printf("Reason      : %s\n", requests[i].reason);

            int choice = 0;
            printf("\n1. Accept (Approve)\n");
            printf("2. Reject\n");
            printf("3. Skip\n");
            printf("4. Exit\n");
            printf("Choice: ");
            scanf("%d", &choice);

            if (choice == 1)
            {
                requests[i].status = 1;
                modified = 1;
                printf("Leave request accepted.\n");
            }
            else if (choice == 2)
            {
                requests[i].status = 2;
                modified = 1;
                printf("Leave request rejected.\n");
            }
            else if (choice == 3)
            {
                printf("Skipped.\n");
            }
            else if (choice == 4)
            {
                printf("Exiting leave approval.\n");
                break;
            }
            else
            {
                printf("Invalid choice. Skipped.\n");
            }
        }
    }

    if (modified)
    {
        FILE *temp = fopen("temp_leave.txt", "w");
        if (temp == NULL)
        {
            printf("Error saving leave updates.\n");
            return;
        }

        for (int i = 0; i < total; i++)
        {
            fprintf(temp, "%d|%s|%s|%s|%s|%d\n",
                    requests[i].empId,
                    requests[i].applyDate,
                    requests[i].fromDate,
                    requests[i].toDate,
                    requests[i].reason,
                    requests[i].status);
        }

        fclose(temp);
        remove(LEAVE_FILE);
        rename("temp_leave.txt", LEAVE_FILE);

        printf("\nLeave requests updated successfully.\n");
    }
}

int countPresentDays(int empId)
{
    FILE *fp = fopen(ATT_FILE, "r");
    int count = 0;
    Attendance att;

    if (fp == NULL)
        return 0;

    char line[100];

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line[strcspn(line, "\n")] = '\0';

        char *token;

        // Employee ID
        token = strtok(line, "|");
        if (token == NULL)
            continue;
        att.empId = atoi(token);

        // Date (DD/MM/YYYY)
        token = strtok(NULL, "|");
        if (token == NULL)
            continue;

        sscanf(token, "%d/%d/%d",
               &att.day,
               &att.month,
               &att.year);

        // Status
        token = strtok(NULL, "|");
        if (token == NULL)
            continue;
        att.status = atoi(token);

        if (att.empId == empId && att.status == 1)
        {
            count++;
        }
    }

    fclose(fp);
    return count;
}

float calculateSalary(Employee emp)
{
    int presentDays = countPresentDays(emp.id);

    float dailySalary = emp.baseSalary / 30.0f;

    float finalSalary =
        (dailySalary * presentDays)
        + emp.bonus
        - emp.deduction;

    if (finalSalary < 0)
    {
        finalSalary = 0;
    }

    return finalSalary;
}


void managerMenu(AdminManager user) {
    int choice;

    do {
        printf("\n========== MANAGER MENU ==========\n");
        printf("1. View Employee Records\n");
        printf("2. Search Employee\n");
        printf("3. View Attendance\n");
        printf("4. Payroll Processing\n");
        printf("5. Approve Leave Request\n");
        printf("6. Change Manager Password\n");
        printf("7. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        clearScreen();

        switch (choice) {
            case 1: viewEmployees(); break;
            case 2: searchEmployee(); break;
            case 3: viewAttendance(); break;
            case 4: payrollProcessing(); break;
            case 5: approveLeaveRequest(); break;
            case 6: change_admin_manager_pass(&user); break;
            case 7: printf("Logged out successfully.\n"); break;
            default: printf("Invalid choice.\n");
        }

    } while (choice != 7);
}