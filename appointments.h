#ifndef appointments_h
#define appointments_h

#include <time.h>

typedef struct {
    int appointment_id;
    int patient_id;
    int doctor_id;
    struct tm time;
} Appointment;

extern Appointment *appointments;
extern int count_app;

void view_appointments();
int check_availability(struct tm app_time, int id);
int is_leap_year(int year);
int search_for_id_appointment(int id);
void book_appointment();
void cancel_appointment();
void Menu_appointment();

#endif