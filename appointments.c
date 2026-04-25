#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <ctype.h>
#include "doctors.h"
#include "patients.h"
#include "appointments.h"

Appointment *appointments = NULL;
int count_app = 0;

void view_appointments() {
    if (count_app == 0) {
        printf("There are no appointments\n");
        return;
    }

    printf("%-5s %-25s %-25s %-20s %-25s\n", "ID", "WD Mnth Day  Time   Year", "Doctor", "Specialization", "Patient");
    printf("-----------------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < count_app; i++) {
        char *doc = "Unknown";
        char *p = "Unknown";
        char *spec = "Unknown";
        for (int j = 0; j < count_doc; j++) {
            if (appointments[i].doctor_id == doctors[j].id) {
                doc = doctors[j].name;
                spec = doctors[j].spec;
                break;
            }
        }
        for (int k = 0; k < count_pat; k++) {
            if (appointments[i].patient_id == patients[k].id) {
                p = patients[k].name;
                break;
            }
        }
            char appointment[26];
            strftime(appointment, sizeof(appointment), "%a %b %d %H:%M %Y", &appointments[i].time);
            printf("%-5d %-25s %-25s %-20s %-25s\n", appointments[i].appointment_id,appointment, doc, spec, p);
    }
}

int check_availability(struct tm app_time, int id) {
    if (count_app == 0)
        return 1;
    time_t tm = mktime(&app_time);
    time_t t;
    for (int i = 0; i < count_app; i++) {
        t = mktime(&appointments[i].time);
        if (tm == t && appointments[i].doctor_id == id)
            return 0;
    }
    return 1;
}

int is_leap_year(int year) {
    if ((year % 400 == 0) || (year % 4 == 0 && year % 100 != 0)) {
        return 1;
    } 
    else {
        return 0;
    }
}

int search_for_id_appointment(int id) {
    for (int i = 0; i < count_app; i++) {
        if (id == appointments[i].appointment_id)
            return 1;
    }
    return 0;
}

void book_appointment() {
    int cont = 0;
    int id_doc;
    int id_pat;
    int target_ind_doc;
    int target_int_pat;
    int find_doc = 0;
    int find_pat = 0;
    char buffer[50];
    int year, month, day, hour, minute;
    time_t t = time(NULL);
    struct tm *now = localtime(&t);
    int month_days[12] = {31,29,31,30,31,30,31,31,30,31,30,31};
    while (true) {
        find_doc = 0;
        find_pat = 0;
        display_docs();
        printf("Enter a doctor's id: ");
        scanf("%d", &id_doc);
        if (getchar() != '\n') {
            printf("Enter a valid doctor's id!\n");
            while (getchar() != '\n') {}
            return;
        }
        for (int i = 0; i < count_doc; i++) {
            if (doctors[i].id == id_doc) {
                target_ind_doc = i;
                find_doc = 1;
                break;
            }
        }
        if (!find_doc) {
            printf("Enter a valid doctor's id!\n");
            return;
        }
        retrieve_all();
        printf("Enter a patient's id: ");
        scanf("%d", &id_pat);
        if (getchar() != '\n') {
            printf("Enter a valid patient's id!\n");
            while (getchar() != '\n') {}
            return;
        }
        for (int j = 0; j < count_pat; j++) {
            if (patients[j].id == id_pat) {
                target_int_pat = j;
                find_pat = 1;
                break;
            }
        }
        if (!find_pat) {
            printf("Enter a valid patient's id: ");
            return;
        }
        cont = 1;
        break;
    }
    while (cont) {
        printf("Enter the date in format yyyy/mm/dd HH:MM (Worktime of doctors 9:00-17:00): ");
        if (fgets(buffer, 50, stdin) == NULL) {
            printf("Memory error occurred!\n");
            return;
        }
        if (sscanf(buffer, "%d/%d/%d %d:%d", &year, &month, &day, &hour, &minute) != 5) {
            printf("Invalid format of date\n");
            continue;
        }
        if (now->tm_year + 1900 > year) {
            printf("Enter a proper date\n");
            continue;
        }
        if ((now->tm_mon > month-1) && now->tm_year == year) {
            printf("Enter a proper date\n");
            continue;
        }
        if (!((now->tm_mon == month-1 && now->tm_mday < day) || (now->tm_mon < month-1)) && now->tm_year == year) {
            printf("Enter a proper date\n");
            continue;
        }
        if (!(1 <= month && month <= 12 && 1 <= day && day <= month_days[month-1])) {
            printf("Enter a proper date\n");
            continue;
        }
        if (month == 2 && day == 29 && !(is_leap_year(year))) {
            printf("Enter a proper date\n");
            continue;
        }
        if (!(9 <= hour && hour <= 17)) {
            printf("You can only book an appointment within 9:00-17:00 time interval\n");
            continue;
        }
        if (minute < 0 || minute >= 60) {
            printf("Enter a proper date\n");
            continue;
        }
        break;
    }
    struct tm app_time = {0};
    app_time.tm_year = year - 1900;
    app_time.tm_mon  = month - 1;
    app_time.tm_mday = day;
    app_time.tm_hour = hour;
    mktime(&app_time);

    if (check_availability(app_time, id_doc)) {
        Appointment *temp = realloc(appointments, sizeof(Appointment)*(count_app+1));
        if (!temp) {
            printf("Memory error occurred\n");
            return;
        }
        appointments = temp;
        appointments[count_app].time = app_time;
        appointments[count_app].doctor_id = doctors[target_ind_doc].id;
        appointments[count_app].patient_id = patients[target_int_pat].id;
        int app_id = count_app + 1;
        while (true) {
            if (search_for_id_appointment(app_id)) {
                app_id++;
                continue;
            }
            appointments[count_app].appointment_id = app_id;
            break;
        }
        count_app++;
    }
    else {
        printf("This time is already booked, please choose another date.\n");
        return;
    }
    printf("Appointment has been successfully booked\n");
}

void cancel_appointment() {
    int id = 0;
    int target_ind = -1;
    Appointment *temp = NULL;
    while (true) {
        view_appointments();
        if (count_app == 0) return;
        printf("Enter an appointment id to cancel: ");
        scanf("%d", &id);
        if (getchar() != '\n') {
                printf("Enter a valid appointment's id!\n");
                while (getchar() != '\n') {}
                return;
        }
        for (int i = 0; i <count_app; i++) {
            if (appointments[i].appointment_id == id) {
                target_ind = i;
                break;
            }
        }
        if (target_ind == -1) {
            printf("Enter a valid appointment's id!\n");
            return;
        }
        break;
    }
    for (int k = target_ind; k < count_app-1; k++) {
        appointments[k] = appointments[k+1];
    }
    temp = realloc(appointments, (count_app-1)*sizeof(Appointment));
    if (!temp && count_app - 1 > 0) {
        printf("Memory error occurred\n");
        return;
    }
    appointments = temp;
    count_app--;
    printf("Appointment canceled successfully!\n");
}

void Menu_appointment(){
    int choice;
    do{
        printf("\n#=*= APPOINTMENT MANAGEMENT =*=#\n");
        printf("1. Book Appointment\n");
        printf("2. View\n");
        printf("3. Cancel Appointment\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n'); 
            printf("%s", "Enter only 1, 2, 3 or 4 !");
            continue;
        }
        getchar();
        switch(choice){
            case 1:
                book_appointment();
                break;
            case 2:
                view_appointments();
                break;
            case 3:
                cancel_appointment();
                break;
            case 4:
                printf("Exiting... \n");
                break;
            default:
                printf("Just press 1 to 4!\n");
        }
    } while(choice!=4);
}