#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <ctype.h>
#include "billing_report.h"
#include "patients.h"
#include "doctors.h"

Billing *bills_data = NULL;
Billing b = {0};
int count_bills = 0;
int next_service_id = 1;

Service *services=NULL;
int count_serv = 0;

void init_services() {
    free(services);
    count_serv = 15;
    next_service_id = 16;
    Service *temp = malloc((count_serv) * sizeof(Service));
    if (!temp) {
        printf("Memory error!\n");
        return;
    }
    services = temp;
    services[0]  = (Service){1, "General Consultation", 20};
    services[1]  = (Service){2, "Specialist Consultation", 40};
    services[2]  = (Service){3, "Blood Test", 15};
    services[3]  = (Service){4, "Urine Test", 10};
    services[4]  = (Service){5, "X-Ray", 30};
    services[5]  = (Service){6, "Ultrasound", 35};
    services[6]  = (Service){7, "MRI Scan", 120};
    services[7]  = (Service){8, "CT Scan", 100};
    services[8]  = (Service){9, "ECG", 25};
    services[9]  = (Service){10, "Vaccination", 18};
    services[10] = (Service){11, "Minor Surgery", 150};
    services[11] = (Service){12, "Dental Cleaning", 50};
    services[12] = (Service){13, "Tooth Extraction", 70};
    services[13] = (Service){14, "Physiotherapy", 30};
    services[14] = (Service){15, "Emergency Service", 60};
}

void add_bill(Billing b) {

    Billing *tmp = realloc(bills_data, (count_bills + 1) * sizeof(Billing));

    if (!tmp) {
        printf("Memory error!\n");
        return;
    }
    bills_data = tmp;
    bills_data[count_bills] = b;
    count_bills++;
}

Patient* find_patient_by_id(int id) {
    for (int i = 0; i < count_pat; i++) {
        if (patients[i].id == id) {
            return &patients[i];
        }
    }
    return NULL;
}

void generate_bill(Billing *b, Patient *p, int *ids, int count) {
    b->bill_id = count_bills + 1;
    b->patient_id = p->id;
    float sum = 0;
    for (int i = 0; i < count; i++) {
        bool found = false;
        for (int j = 0; j < count_serv; j++) {
            if (services[j].id_of_procedure == ids[i]) {
                sum += services[j].price;
                found = true;
                break;
            }
        }
        if (!found) {
                printf("Warning: Service ID %d not found\n", ids[i]);
            }
    }
    b->left_to_pay=sum;
    b->amount= sum;
    b->paid = false;

    add_bill(*b);
}

void pay_bill(Billing *b) {
    float pay;
    printf("Enter sum paid: ");
    scanf("%f", &pay);
    if (pay <= 0) {
        printf("Invalid amount\n");
        return;
    }
    if (pay + 0.001 >= b->left_to_pay) {
        b->paid = true;
        if (pay > b->left_to_pay) {
            printf("Your change: %.2f\n", pay - b->left_to_pay);
        }
    }
    else {

        b->left_to_pay -= pay;
        b->paid = false;
        printf("Remaining: %.2f\n", b->left_to_pay);
    }
    for (int i = 0; i < count_bills; i++) {
        if (bills_data[i].bill_id== b->bill_id) {
            bills_data[i] = *b;
            break;
        }
    }
}

void print_bill(Billing *b) {
    Patient *p = find_patient_by_id(b->patient_id);
    if (p != NULL){
        printf("Patient: %s\n", p->name);
    }
    else{
        printf("Patient: not found\n");
    }
    if(b->paid==true){
            printf("Amount: %.2f\n", b->amount);
    }
    else{
            printf("Amount: %.2f\n", b->left_to_pay);
    }
    printf("Status: %s\n", b->paid ? "Paid" : "Not Paid");
}

void doctor_report(int doctor_id) {
    int doc_index = -1;
    for (int i = 0; i < count_doc; i++) {
        if (doctors[i].id == doctor_id) {
            doc_index = i;
            break;
        }
    }

    if (doc_index == -1) {
        printf("Invalid doctor ID!\n");
        return;
    }

    printf("\n=========== DOCTOR REPORT ===========\n");
    printf("Doctor: %s\n", doctors[doc_index].name);
    printf("Specialization: %s\n", doctors[doc_index].spec);

    int patient_count = 0;
    for (int i = 0; i < count_pat; i++) {
        if (patients[i].doc_id_struct == doctors[doc_index].id) {
            patient_count++;
        }
    }
    printf("\n--- PATIENT STATISTICS ---\n");
    printf("Total patients assigned to doctor %s : %d\n",doctors[doc_index].name, patient_count);
    float total_revenue = 0;
    float paid_revenue = 0;
    float unpaid_revenue = 0;
    printf("\n--- PATIENT LIST ---\n");
    for (int i = 0; i < count_pat; i++) {
        if (patients[i].doc_id_struct == doctors[doc_index].id) {
            printf("Patient: %s (ID: %d)\n",
                    patients[i].name,
                    patients[i].id);
            for (int j = 0; j < count_bills; j++) {
                if (bills_data[j].patient_id == patients[i].id) {
                    total_revenue += bills_data[j].amount;
                    if (bills_data[j].paid){
                        paid_revenue += bills_data[j].amount;
                    } else {
                        unpaid_revenue += bills_data[j].left_to_pay;
                        paid_revenue += bills_data[j].amount - bills_data[j].left_to_pay;
                    }
                }
            }
        }
    }

    printf("\n--- REVENUE FOR THIS DOCTOR ---\n");
    printf("Total: %.2f\n", total_revenue);
    printf("Paid: %.2f\n", paid_revenue);
    printf("Unpaid: %.2f\n", unpaid_revenue);

    printf("\n=====================================\n");
}

void Service_add() {
    Service *tmp = realloc(services, (count_serv + 1) * sizeof(Service));
    if (!tmp) {
        printf("Memory error!\n");
        return;
    }
    services = tmp;
    Service *s = &services[count_serv];
    printf("Enter name: \n");
    fgets(s->name, sizeof(s->name), stdin);
    s->name[strcspn(s->name, "\n")] = 0;
    printf("Enter price: \n");
    scanf("%d", &s->price);
    s->id_of_procedure = next_service_id++;
    count_serv++;
}

void delete_service(int id) {
    int index = -1;
    Service *tmp;
    for (int i = 0; i < count_serv; i++) {
        if (services[i].id_of_procedure == id) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Not found\n");
        return;
    }
    for (int i = index; i < count_serv - 1; i++) {
        services[i]=services[i+1];
    }
    count_serv--;
    tmp = realloc(services, sizeof(Service) * count_serv);
    if (!tmp && count_serv > 0) {
        printf("Memory error occurred\n");
        return;
    }
    services = tmp;
    printf("Deleted\n");
}

void show_services() {
    if (count_serv == 0) {
        printf("No services available!\n");
        return;
    }

    printf("\n=== SERVICES LIST ===\n");

    for (int i = 0; i < count_serv; i++) {
        printf("ID: %d\n", services[i].id_of_procedure);
        printf("Name: %s\n", services[i].name);
        printf("Price: %d\n", services[i].price);
        printf("----------------------\n");
    }
}

int* choose_services(int *count) {
    int *ids = NULL;
    int temp_id;

    *count = 0;

    while (1) {
        show_services();
        printf("Enter service ID (0 to finish): ");

        if (scanf("%d", &temp_id) != 1) {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }
        if (temp_id == 0){
            break;
        }
        int found = 0;
        for (int i = 0; i < count_serv; i++) {
            if (services[i].id_of_procedure == temp_id) {
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("Service not found!\n");
            continue;
        }
        int *tmp = realloc(ids, (*count + 1) * sizeof(int));
        if (!tmp) {
            printf("Memory error!\n");
            free(ids);
            return NULL;
        }
        ids = tmp;
        ids[*count] = temp_id;
        (*count)++;
    }
    getchar(); 
    return ids;
}

void Menu_services(){
    int choice;
    int id;
    do{
        printf("\n#=*= SERVICE MANAGEMENT =*=#\n");
        printf("1. Add Service\n");
        printf("2. Delete Service\n");
        printf("3. View Services\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n');
            printf("%s", "Enter only 1, 2, 3 or 4 !\n");
            continue;
        }
        getchar();
        switch(choice){
            case 1:
                Service_add(&services);
                break;
            case 2:
                printf("Enter service ID to delete: ");
                if(scanf("%d",&id) != 1){
                    while(getchar()!='\n');
                    printf("Enter a valid service's ID!\n");
                    continue;
                }
                getchar();
                delete_service(id);
                break;
            case 3:
                show_services();
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Just press 1 to 4!\n");
        }
    } while(choice != 4);
}


void Menu_billing(){
    int choice;
    Billing b;
    do {
        printf("\n#=*= BILLING =*=#\n");
        printf("1. Generate Bill\n");
        printf("2. Pay Bill\n");
        printf("3. View Bill\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n'); 
            printf("%s", "Enter only 1, 2, 3 or 4 !");
            continue;
        }
        getchar();
        switch(choice){
            case 1:
                int pat_id;
                int pat_i=-1;
                int count;
                retrieve_all();
                while(1){
                    printf("Enter patient's ID:");
                    if (scanf("%d",&pat_id) != 1) {
                        while(getchar()!='\n');
                        printf("Enter a valid patient's ID!\n");
                        continue;
                        }
                    getchar();
                    int found_pat=0;
                    for(int i=0;i<count_pat;i++){
                        if(patients[i].id == pat_id){
                            pat_i=i;
                            found_pat=1;
                            break;
                        }
                    }
                    if(!found_pat){
                        printf("Enter a valid patient's ID\n");
                    }
                    else break;
                }
                int *ids=choose_services(&count);
                generate_bill(&b,&patients[pat_i],ids,count);
                printf("Bill generated:\n");
                print_bill(&b);
                free(ids);
                break;
            case 2:
                retrieve_all();
                while(1){
                    printf("Enter patient's ID:");
                    if (scanf("%d",&pat_id) != 1) {
                        while(getchar()!='\n');
                        printf("Enter a valid patient's ID!\n");
                        continue;
                        }
                    getchar();
                    int found_pat=0;
                    for(int i=0;i<count_pat;i++){
                        if(patients[i].id == pat_id){
                            pat_i=i;
                            found_pat=1;
                            break;
                        }
                    }
                    if(!found_pat){
                        printf("Enter a valid patient's ID!\n");
                    }
                    else break;
                }
                int found = 0;
                for (int i = 0; i < count_bills; i++) {
                    if (bills_data[i].patient_id == pat_id && bills_data[i].paid == 0) {
                        print_bill(&bills_data[i]); 
                        pay_bill(&bills_data[i]);   
                        found = 1;
                        break;
                        }
                    }
                if(!found){
                    printf("No unpaid bills found!\n");
                }
                break;
            case 3:
                for (int i = 0; i < count_bills; i++) {
                        print_bill(&bills_data[i]);
                    }
                break;
            case 4:
                printf("Exiting... \n");
                break;
            default:
                printf("Just press 1 to 4!\n");
        }

    } while(choice != 4);
}


void Menu_reporting(){
    int choice;
    int id;
    do{
        printf("\n#=*= REPORT MENU =*=#\n");
        printf("1. Doctor Report\n");
        printf("2. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n'); 
            printf("%s", "Enter only 1, 2, 3 or 4 !");
            continue;
        }
        getchar();
        switch(choice){
            case 1:
                display_docs();
                while(1){
                    printf("Enter Doctor ID: ");
                    if(scanf("%d",&id) != 1){
                        while(getchar()!='\n');
                        printf("Enter a valid Doctor's ID!\n");
                        continue;
                    }
                    getchar();
                    int found_doc=0;
                    for(int i=0;i<count_doc;i++){
                        if(doctors[i].id == id){
                            found_doc=1;
                            break;
                        }
                    }
                    if(!found_doc){
                        printf("Enter a valid Doctor's ID!\n");
                    }
                    else break;
                }
                doctor_report(id);
                break;
            case 2:
                printf("Exiting... \n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while(choice != 2);
}