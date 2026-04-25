#ifndef files_h
#define files_h

#include "doctors.h"
#include "patients.h"
#include "appointments.h"
#include "billing_report.h"

void save_doctors();
void load_doctors();
void save_patients();
void load_patients();
void save_appointments();
void load_appointments();
void save_services();
void load_services();
void save_bills();
void load_bills();
void free_all();

#endif