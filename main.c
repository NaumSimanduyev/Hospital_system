#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <ctype.h>
#define Max_Docs 100 //Numbers for maximum doctors

// Data Structure part
typedef struct {
    int id;
    char name[50];
    char spec[50];
    char contact[20];
} Doctor;

Doctor *doctors = NULL;
int count_doc=0;

typedef struct{
    char name[100];
    int age;
    int cont;
    char **dis;
    int countdis;
    int id;
    Doctor Doctor;

}Patient;

Patient patients[5] = {0}; //*
int count_pat = 0;

typedef struct {
    int appointment_id;
    Patient patient;
    Doctor doctor;
    struct tm time;
} Appointment;

Appointment *appointments = NULL;
int count_app = 0;

typedef struct {
    Patient patients;
    float amount;
    bool paid; 
} Billing;

int count_bill=0;
Billing bills[100];// potom pomenyat na rashireniye po x2

typedef struct {
    int id_of_procedure;
    char name[100];
    int price;
}Service;

Service services[] = {
    {1, "General Consultation", 20},
    {2, "Specialist Consultation", 40},
    {3, "Blood Test", 15},
    {4, "Urine Test", 10},
    {5, "X-Ray", 30},
    {6, "Ultrasound (USM)", 35},
    {7, "MRI Scan", 120},
    {8, "CT Scan", 100},
    {9, "ECG", 25},
    {10, "Vaccination", 18},
    {11, "Minor Surgery", 150},
    {12, "Dental Cleaning", 50},
    {13, "Tooth Extraction", 70},
    {14, "Physiotherapy Session", 30},
    {15, "Emergency Service", 60}
};

// Showing all records in the list
void display_docs() {
    if (count_doc == 0) {
        printf("\nThe list is empty! (-_-)\n");
        return;
    }
    printf("\n%-5s %-20s %-20s %-15s\n", "ID", "Name", "Specialization", "Contact");
    printf("--------------------------------------------------------------------------------\n");
    for (int i=0; i<count_doc; i++) {
        printf("%-5d %-20s %-20s %-15s\n", 
               doctors[i].id, doctors[i].name, doctors[i].spec, doctors[i].contact);
    }
}

// Done
void view_appointments() {
    char *appointment;
    printf("ID WD Mnth Day  Time   Year Doctor\n");
    printf("-----------------------------------\n");
    for (int i = 0; i < count_app; i++) {
        appointment = asctime(&(appointments[i].time));
        appointment[24] = '\0';
        printf("%d  %s %s\n", appointments[i].appointment_id,appointment, appointments[i].doctor.name);
    }
}

// Done
int check_availability(struct tm app_time) {
    if (appointments == NULL)
        return 1;
    int i = 0;
    time_t tm = mktime(&app_time);
    time_t t;
    for (int i = 0; i < count_app; i++) {
        t = mktime(&appointments[i].time);
        if (tm = t)
            return 1;
    }
    return 0;
}

//Done
void book_appointment() {
    int id;
    int target_ind;
    int find = 0;
    int year, month, day, hour, minute;
    time_t t = time(NULL);
    struct tm *now = localtime(&t);
    int month_days[12] = {1,-2,1,0,1,0,1,1,0,1,0,1};
    display_docs();
    printf("Enter a doctor's id: ");
    scanf("%d", &id);
    getchar();
    for (int i = 0; i < count_doc; i++) {
        if (doctors[i].id == id) {
            target_ind = i;
            find = 1;
            break;
        }
    }
    if (!find) {
        printf("Enter a valid id!\n");
        return;
    }
    printf("Enter the date in format yy/mm/dd hh(9:00-17:00): ");
    scanf("%d/", &year);
    if (!(now->tm_year <= year-1900)) {
        printf("Enter a proper date");
        return;
    }
    scanf("%d/", &month);
    if ((now->tm_mon > month-1) && now->tm_year == year) {
        printf("Enter a proper date");
        return;
    }
    scanf("%d ", &day);
    if (!((now->tm_mon == month-1 && now->tm_mday < day) || (now->tm_mon < month-1)) && now->tm_year == year) {
        printf("Enter a proper date");
        return;
    }
    if (!(1 <= month && month <= 12 && 1 <= day && day <= 30)) {
        if (!(day == month_days[month-1] + 30)) {
        printf("Enter a proper date");
        return;
        }
    }
    if (month == 2 && !(1 <= day && day <= 28)) {
        printf("Enter a proper date");
        return;
    }
    scanf("%d", &hour);
    getchar();
    if (!(9 <= hour <= 17)) {
        printf("Enter a proper date");
    }
    struct tm app_time = {0};
    app_time.tm_year = year - 1900;
    app_time.tm_mon  = month - 1;
    app_time.tm_mday = day;
    app_time.tm_hour = hour;
    mktime(&app_time);

    if (check_availability(app_time)) {
        Appointment *temp = realloc(appointments, sizeof(Appointment)*(count_app+1));
        if (!temp) {
            printf("Memory error occurred");
            return;
        }
        appointments = temp;
        appointments[count_app].time = app_time;
        appointments[count_app].doctor = doctors[target_ind];
        appointments[count_app].appointment_id = count_app + 1;
        count_app++;
    }
    else {
        printf("This time is already booked, please choose another date.");
        return;
    }
}

// Done
void cancel_appointment() {
    int id;
    int target_ind;
    Appointment *temp = NULL;
    view_appointments();
    printf("Enter an appointment id to delete: ");
    scanf("%d", &id);
    for (int i = 0; i <count_app; i++) {
        if (appointments[i].appointment_id == id) {
            target_ind = i;
            break;
        }
    }
    temp = appointments;
    if (!temp) {
        printf("Memory error occurred\n");
        return;
    }
    appointments = NULL;
    appointments = malloc((count_app-1)*sizeof(Appointment));
    for (int j = 0; j < target_ind; j++) {
        appointments[j] = temp[j];
    }
    for (int k = target_ind; k < count_app-1; k++) {
        appointments[k] = temp[k+1];
    }
    free(temp);
    count_app--;
    printf("Appointment canceled successfully!\n");
}


// Helper function to remove the extra newline character from fgets
void clean_newline(char *str) {
    str[strcspn(str, "\n")] = 0;
}

// Adding new doctor
void add_doc() {
    // Increasing the memory for 1 extra doctor
    Doctor *temp = realloc(doctors, (count_doc+1) * sizeof(Doctor));
    if (temp == NULL) {
        printf("Memory error!\n");
        return;
    }
    doctors = temp;
    printf("\nAdd New Doctor\n");
    doctors[count_doc].id = count_doc+1;
    printf("Enter Name: ");
    fgets(doctors[count_doc].name, 50, stdin);
    clean_newline(doctors[count_doc].name);
    printf("Enter Specialization: ");
    fgets(doctors[count_doc].spec, 50, stdin);
    clean_newline(doctors[count_doc].spec);
    printf("Enter Contact: ");
    fgets(doctors[count_doc].contact, 20, stdin);
    clean_newline(doctors[count_doc].contact);
    count_doc++;
    printf("Doctor registered successfully!\n");
}



// Searching system for all registered doctors
void search_doc() {
    int choice;
    char query[50];
    if (count_doc == 0) {
        printf("\nNo records to search! (-_-)\n");
        return;
    }
    printf("\nSearch by: 1. Name  2. Specialization: ");
    scanf("%d", &choice);
    getchar();
    printf("Enter search term: ");
    fgets(query, 50, stdin);
    clean_newline(query);
    printf("\nSearch Results:\n");
    for (int i=0; i<count_doc; i++) {
        if ((choice == 1 && strstr(doctors[i].name, query)) || 
            (choice == 2 && strstr(doctors[i].spec, query))) {
            printf("ID: %d | Name: %s | Spec: %s\n", 
                   doctors[i].id, doctors[i].name, doctors[i].spec);
        }
    }
}

// Updating data for already registered doctors
void update_doc() {
    int id, found = 0;
    printf("\nEnter Doctor ID to update: ");
    scanf("%d", &id);
    getchar();
    for (int i=0; i<count_doc; i++) {
        if (doctors[i].id == id) {
            found = 1;
            printf("Updating record for Dr. %s\n", doctors[i].name);
            printf("Enter New Specialization: ");
            fgets(doctors[i].spec, 50, stdin); // Add changing of age
            clean_newline(doctors[i].spec);
            printf("Enter New Contact: ");
            fgets(doctors[i].contact, 20, stdin);
            clean_newline(doctors[i].contact);
            printf("Enter New Availability: ");
            printf("\nRecord updated successfully!\n");
            break;
        }
    }
    if (!found) printf("Doctor with ID %d not found!\n", id);
}

// Menu
void Menu() {
    int choice;
    do {
        printf("\n#=*= DOCTOR MANAGEMENT SYSTEM =*=#\n");
        printf("1. Add Doctor\n");
        printf("2. View All Doctors\n");
        printf("3. Search Doctor\n");
        printf("4. Update Doctor\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) { // With this one we don't let endless loop if user write smth else like text etc. 
            while(getchar() != '\n'); 
            printf("%s", "Enter only 1, 2, 3, 4 or 5 !");
            continue;
        }
        getchar();
        switch (choice) {
            case 1: add_doc(); break;
            case 2: display_docs(); break;
            case 3: search_doc(); break;
            case 4: update_doc(); break;
            case 5: 
                printf("Exiting... Memory freed.\n");

                break;
            default: printf("Just press 1 to 5!\n");
        }
    } while (choice != 5);
}

/*Write id as a global variable*/
void regist(Patient patients[],int num){
    for(int i=count_pat;i<num+count_pat;i++){
        patients[i].dis = NULL;
        patients[i].countdis = 0;//forget to write them (garbage value )
        printf("Enter the name of patient: ");
        fgets(patients[i].name,sizeof(patients[i].name),stdin);
        patients[i].name[strlen(patients[i].name)-1]='\0';

        printf("Enter the age of patient: ");
        scanf("%d",&patients[i].age);

        printf("Enter the contact number: ");
        scanf("%d",&patients[i].cont);
        
        getchar();
        printf("Enter the doctor's name of patient: ");
        fgets(patients[i].Doctor.name,sizeof(patients[i].Doctor.name),stdin);
        patients[i].Doctor.name[strlen(patients[i].Doctor.name)-1]='\0';
        patients[i].id=i+1;
    }
    count_pat += num;
} //accidentally confused its place and closed incorrectly

void retrieve(Patient patients[],int id,int num){
    for (int i=0;i<num;i++){
        if(patients[i].id==id){
            printf("Patient's name :%s\n",patients[i].name);
            printf("Patient's age :%d\n",patients[i].age);
            printf("Patient's contact number :%d\n",patients[i].cont);
            printf("Patient's disease history: ");
            for (int j=0;j<patients[i].countdis;j++){
                printf("%s ",patients[i].dis[j]);
            }
            printf("\n");
            printf("Patient's doctor: %s\n",patients[i].Doctor.name);
        }
    }
}

void generate_bill(Billing *b, Patient *p,int bill_id[],Service services[],int length_of_bill_id) {
    b->patients.id = p->id; // Possible to change name of some vars
    float sum=0;
    for (int i = 0; i <length_of_bill_id ; i++) {
        for( int j=0;j<15;j++) // Make a counter with amount of procedures(instead of 15) to make our program more flexible
        {
            if(services[j].id_of_procedure==bill_id[i]){
                sum=sum+services[j].price;
                break;
            }
        }
    }
    b->amount =sum;
    bills[count_bill] = *b;
    count_bill++;
}

// Done
void pay_bill(Billing *b) {
    int sum_paid = 0;
    printf("Enter sum paid: ");
    scanf("%d", &sum_paid);
    if (sum_paid >= b->amount){
        b->paid = true;
        if(sum_paid > b->amount){
            printf("Here is your change: %.2f\n", sum_paid-(b->amount));
        }
    }
    else{
        printf("Entered amount of money is not enough, WE NEED MORE!\n");
        b->amount=b->amount-sum_paid;
        printf("Balance due: %.2f\n",b->amount);
        b->paid=false;
    }
    for (int i = 0; i < count_bill; i++) {
        if (bills[i].patients.id == b->patients.id) { // Rename patients to patient
            bills[i] = *b;
            break;
        }
    }

    return;
}

void print_bill(Billing *b) { 
    printf("Patient: %s\n", b->patients.name);
    printf("Amount: %.2f\n", b->amount);
    printf("Status: %s\n", b->paid ? "Paid" : "Not Paid");
}

FILE *fptr;
FILE *fptr2;

// Very good
void doctor_report(int doctor_id) {
    if (doctor_id < 0 || doctor_id >= count_doc) {//Note for Naum-->prosto proverka sushestvuet li doktor
        printf("Invalid doctor ID!\n");
        return;
    }

    printf("\n=========== DOCTOR REPORT ===========\n");
    printf("Doctor: %s\n", doctors[doctor_id].name);
    printf("Specialization: %s\n", doctors[doctor_id].spec);

    int patient_count = 0;
    for (int i = 0; i < count_pat; i++) {
        if (patients[i].Doctor.id == doctors[doctor_id].id) {//Note for Naum--->tut schitaem skolko u nashego vracha pazientov
            patient_count++;
        }
    }
    printf("\n--- PATIENT STATISTICS ---\n");
    printf("Total patients assigned to %s Doctor: %d\n",doctors[doctor_id].name, patient_count);//Note for Naum--> a tut printim dlya krasoti chto bi bilo KRASIIIVO
    float total_revenue = 0;//Note for Naum---> 3 raznix otcheta dlya pafosa
    float paid_revenue = 0;
    float unpaid_revenue = 0;
    printf("\n--- PATIENT LIST ---\n");
    for (int i = 0; i < count_pat; i++) {//Note for Naum---> printim vsex pazientov nashego vracha( ya xz che doljno vixodit voobshe v etoy funkzii tak chto dumayu etogo vsego xvatit)
        if (patients[i].Doctor.id == doctors[doctor_id].id) {
            printf("Patient: %s (ID: %d)\n",
                    patients[i].name,
                    patients[i].id);
            for (int j = 0; j < count_bill; j++) {
                if (bills[j].patients.id == patients[i].id) {
                    total_revenue += bills[j].amount;
                    if (bills[j].paid)//Note for Naum--->eto chtobi schitat to chto ludi oplatili i net po otdelnosti
                        paid_revenue = paid_revenue + bills[j].amount;
                    else
                        unpaid_revenue = unpaid_revenue + bills[j].amount;
                }
            }
        }
    }//Note for Naum---> mojno potom eshe sdelat bolezni istoriya no tut ya uje xz chestno govorya, potom reshim

    printf("\n--- REVENUE FOR THIS DOCTOR ---\n");//Note for Naum--->vot i revenue s oplatoy ne oplatoy i obshim
    printf("Total: %.2f\n", total_revenue);
    printf("Paid: %.2f\n", paid_revenue);
    printf("Unpaid: %.2f\n", unpaid_revenue);

    printf("\n=====================================\n");
}

// Done
int last_id() {
    FILE *file2 = fopen("Data.bin", "rb");
    if (file2 == NULL) {
        return 0;
    }

    int last_id = 0;
    fread(&last_id, sizeof(int), 1, file2);
    fclose(file2);
    return last_id;
}

// Done
void save_id(int last_id){
    FILE *file2=fopen("Data.bin","wb");
    fwrite(&last_id, sizeof(int), 1, file2);
    fclose(file2);
}

int main(void) {

    // int exit = 0;
    // Menu();
    // regist(patients, 1);
    // while (exit != 1) {
    // book_appointment();
    // view_appointments();
    // printf("Do you want to exit?: ");
    // scanf("%d", &exit);
    // }
    // cancel_appointment();
    // view_appointments();
}
