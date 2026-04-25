#ifndef billing_report_h
#define billing_report_h

#include "patients.h"
#include "doctors.h"

typedef struct {
    int bill_id;
    int patient_id;
    float amount;
    bool paid; 
    float left_to_pay;
} Billing;

extern Billing *bills_data;
extern Billing b;
extern int count_bills;

typedef struct {
    int id_of_procedure;
    char name[100];
    int price;
} Service;

extern Service *services;
extern int count_serv;
extern int next_service_id;

void init_services();
void add_bill(Billing b);
Patient* find_patient_by_id(int id);
void generate_bill(Billing *b, Patient *p, int *ids, int count);
void pay_bill(Billing *b);
void print_bill(Billing *b);
void doctor_report(int doctor_id);
void Service_add();
void delete_service(int id);
void show_services();
int* choose_services(int *count);
void Menu_services();
void Menu_billing();
void Menu_reporting();


#endif