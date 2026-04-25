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

void save_doctors() {
    FILE *f = fopen("doctors.dat", "wb");
    if (f == NULL) {
        printf("Error occurred while saving doctors\n");
        return;
    }
    fwrite(&count_doc, sizeof(int), 1, f);
    fwrite(doctors, sizeof(Doctor), count_doc, f);
    fclose(f);
}

void load_doctors() {
    FILE *f = fopen("doctors.dat", "rb");
    if (f == NULL) {
        printf("Error occurred while loading doctors\n");
        return;
    }
    fread(&count_doc, sizeof(int), 1, f);
    doctors = malloc(count_doc*sizeof(Doctor));
    if (doctors == NULL && count_doc > 0) {
        printf("Memory error\n");
        fclose(f);
        return;
    }
    fread(doctors, sizeof(Doctor), count_doc, f);
    next_id = doctors[count_doc-1].id + 1;
}

void save_patients() {
    FILE *f = fopen("patients.dat", "wb");
    if (f == NULL) {
        printf("Error occurred while saving patients\n");
        return;
    }
    fwrite(&count_pat, sizeof(int), 1, f);
    fwrite(patients, sizeof(Patient), count_pat, f);
    fclose(f);
}

void load_patients() {
    FILE *f = fopen("patients.dat", "rb");
    if (f == NULL) {
        printf("Error occurred while loading patients\n");
        return;
    }
    fread(&count_pat, sizeof(int), 1, f);
    patients = malloc(count_pat*sizeof(Patient));
    if (patients == NULL && count_pat > 0) {
        printf("Memory error\n");
        return;
    }
    fread(patients, sizeof(Patient), count_pat, f);
    for (int i = 0; i < count_pat; i++)  {
        patients[i].dis = NULL;
        patients[i].countdis = 0;
    }
    fclose(f);
}

void save_appointments() {
    FILE *f = fopen("appointments.dat", "wb");
    if (f == NULL) {
        printf("Error occurred while saving appointments\n");
        return;
    }
    fwrite(&count_app, sizeof(int), 1, f);
    fwrite(appointments, sizeof(Appointment), count_app, f);
    fclose(f);
}

void load_appointments() {
    FILE *f = fopen("appointments.dat", "rb");
    if (f == NULL) {
        printf("Error occurred while loading appointments\n");
        return;
    }
    fread(&count_app, sizeof(int), 1, f);
    appointments = malloc(sizeof(Appointment)*count_app);
    if (appointments == NULL && count_app > 0) {
        printf("Memory error\n");
        return;        
    }
    fread(appointments, sizeof(Appointment), count_app, f);
    fclose(f);
}

void save_services() {
    FILE *f = fopen("services.dat", "wb");
    if (f == NULL) {
        printf("Error occurred while saving services\n");
        return;
    }
    fwrite(&count_serv, sizeof(int), 1, f);
    fwrite(services, sizeof(Service), count_serv, f);
    fclose(f);
}

void load_services() {
    FILE *f = fopen("services.dat", "rb");
    if (f == NULL) {
        printf("Error occurred while loading services\n");
        return;
    }
    fread(&count_serv, sizeof(int), 1, f);
    services = malloc(sizeof(Service)*count_serv);
    if (services == NULL && count_serv > 0) {
        printf("Memory error\n");
        return;        
    }
    fread(services, sizeof(Service), count_serv, f);
    next_service_id = services[count_serv-1].id_of_procedure + 1;
    fclose(f);
}

void save_bills() {
    FILE *f = fopen("bills.dat", "wb");
    if (f == NULL) {
        printf("Error occurred while saving bills\n");
        return;        
    }
    fwrite(&count_bills, sizeof(int), 1, f);
    fwrite(bills_data, sizeof(Billing), count_bills, f);
    fclose(f);
}

void load_bills() {
    FILE *f = fopen("bills.dat", "rb");
    if (f == NULL) {
        printf("Error occurred while loading bills\n");
        return;         
    }
    fread(&count_bills, sizeof(int), 1, f);
    bills_data = malloc(sizeof(Billing)*count_bills);
    if (bills_data == NULL && count_bills > 0) {
        printf("Memory error\n");
        return;
    }
    fread(bills_data, sizeof(Billing), count_bills, f);
    fclose(f);
}

void free_all() {
    free(doctors);
    free(patients);
    free(appointments);
    free(services);
    free(bills_data);
}
