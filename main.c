#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <ctype.h>
#include "doctors.h"
#include "patients.h"
#include "appointments.h"
#include "billing_report.h"
#include "files.h"

int main(void) {
    init_services(NULL);
    load_doctors();
    load_patients();
    load_appointments();
    load_services();
    load_bills();
    int choice;
    do{
        printf("\n#=*= HOSPITAL MANAGEMENT SYSTEM =*=#\n");
        printf("1. Doctor Management\n");
        printf("2. Patient Management\n");
        printf("3. Appointment Management\n");
        printf("4. Services\n");
        printf("5. Billing\n");
        printf("6. Reporting\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n'); 
            printf("%s", "Enter only 1, 2, 3, 4, 5, 6 or 7!");
            continue;
        }
        getchar();
        switch(choice){
            case 1:
                Menu_doc();
                break;
            case 2:
                Menu_patient();
                break;
            case 3:
                Menu_appointment();
                break;
            case 4:
                Menu_services();
                break;
            case 5:
                Menu_billing();
                break;
            case 6:
                Menu_reporting();
                break;
            case 7:
                printf("Exiting... Thank you for your work!\n");
                break;
            default:
                printf("Just press 1 to 6!\n");
        }
    } while(choice != 7);
    free_dis();
    save_doctors();
    save_patients();
    save_appointments();
    save_services();
    save_bills();
    free_all();
}