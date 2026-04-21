#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <ctype.h>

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

Patient *patients=NULL;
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

Billing *bills_data = NULL;
int count_bills = 0;

typedef struct {
    int id_of_procedure;
    char name[100];
    int price;
} Service;

Service *services=NULL;
int count_serv = 0;

void init_services(Service *s) {
    count_serv=count_serv+15;
    Service *temp = realloc(services, (count_serv) * sizeof(Service));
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

void generate_bill(Billing *b, Patient *p, int bill_id[], Service *services, int length) {
    b->patients = *p;
    float sum = 0;
    for (int i = 0; i < length; i++) {
        for (int j = 0; j < count_serv; j++) {
            if (services[j].id_of_procedure == bill_id[i]) {
                sum += services[j].price;
                break;
            }
        }
    }
    b->amount = sum;
    b->paid = false;
    add_bill(*b);

}

void pay_bill(Billing *b) {
    float pay;
    printf("Enter sum paid: ");
    scanf("%f", &pay);
    if (pay >= b->amount) {
        b->paid = true;
        if (pay > b->amount) {
            printf("Your change: %.2f\n", pay - b->amount);
        }
        b->amount = 0;
    }
    else {

        b->amount -= pay;
        b->paid = false;
        printf("Remaining: %.2f\n", b->amount);
    }
    for (int i = 0; i < count_bills; i++) {
        if (bills_data[i].patients.id == b->patients.id) {
            bills_data[i] = *b;
            break;
        }
    }
}

void print_bill(Billing *b) {
    printf("Patient: %s\n", b->patients.name);
    printf("Amount: %.2f\n", b->amount);
    printf("Status: %s\n", b->paid ? "Paid" : "Not Paid");
}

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
void retrieve(int id){
    int found = 0;

    printf("\n%-5s %-20s %-5s %-15s %-20s %-20s\n", 
           "ID", "Name", "Age", "Contact", "Doctor", "Disease");
    printf("-----------------------------------------------------------------------------------------------\n");

    for (int i=0; i<count_pat; i++){
        if (patients[i].id == id){
            found=1;
            printf("%-5d %-20s %-5d %-15d %-20s", patients[i].id,patients[i].name,patients[i].age,patients[i].cont,patients[i].Doctor.name);      

            
            for(int j=0;j<patients[i].countdis;j++){
                printf("%-20s ",patients[i].dis[j]);
            }
            printf("\n");
        }
    }

    if (!found){
        printf("Enter the right id\n");
    }
}

// Done
void retrieve_all(){
    printf("\n%-5s %-20s %-5s %-15s %-20s %-20s\n", 
           "ID", "Name", "Age", "Contact", "Doctor", "Disease");
    printf("-----------------------------------------------------------------------------------------------\n");
    for(int i=0;i<count_pat;i++){
        printf("%-5d %-20s %-5d %-15d %-20s", patients[i].id,patients[i].name,patients[i].age,patients[i].cont,patients[i].Doctor.name);      
            for(int j=0;j<patients[i].countdis;j++){
                printf("%-20s ",patients[i].dis[j]);
            }
            printf("\n");
    }
}

// Done
void view_appointments() {
    char *appointment;
    printf("%-5s %-25s %-25s %-20s %-25s\n", "ID", "WD Mnth Day  Time   Year", "Doctor", "Speciality", "Patient");
    printf("-----------------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < count_app; i++) {
        appointment = asctime(&(appointments[i].time));
        appointment[24] = '\0';
        printf("%-5d %-25s %-25s %-20s %-25s\n", appointments[i].appointment_id,appointment, appointments[i].doctor.name, appointments[i].doctor.spec, appointments[i].patient.name);
    }
}

// Done
int check_availability(struct tm app_time, int id) {
    if (appointments == NULL)
        return 1;
    int i = 0;
    time_t tm = mktime(&app_time);
    time_t t;
    for (int i = 0; i < count_app; i++) {
        t = mktime(&appointments[i].time);
        if (tm == t && appointments[i].doctor.id == id)
            return 0;
    }
    return 1;
}

// Done
int is_leap_year(int year) {
    if ((year % 400 == 0) || (year % 4 == 0 && year % 100 != 0)) {
        return 1;
    } 
    else {
        return 0;
    }
}

//Done
void book_appointment() {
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
    int month_days[12] = {1,-2,1,0,1,0,1,1,0,1,0,1};
    while (!find_doc) {
        display_docs();
        printf("Enter a doctor's id: ");
        scanf("%d", &id_doc);
        if (getchar() != '\n') {
            printf("Enter a valid doctor's id!\n");
            while (getchar() != '\n') {}
            continue;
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
            continue;
        }
    }
    while (!find_pat) {
        retrieve_all();
        printf("Enter a patient's id: ");
        scanf("%d", &id_pat);
        if (getchar() != '\n') {
            printf("Enter a valid patient's id!\n");
            while (getchar() != '\n') {}
            continue;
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
            continue;
        }
    }
    while (true) {
        printf("Enter the date in format yyyy/mm/dd HH:MM (Worktime of doctors 9:00-17:00): ");
        if (fgets(buffer, 50, stdin) == NULL) {
            printf("Memory error occurred!");
            return;
        }
        if (sscanf(buffer, "%d/%d/%d %d:%d", &year, &month, &day, &hour, &minute) != 5) {
            printf("Invalid format of date\n");
            continue;
        }
        if (!(now->tm_year <= year-1900)) {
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
        if (!(1 <= month && month <= 12 && 1 <= day && day <= 30)) {
            if (!(day == month_days[month-1] + 30)) {
            printf("Enter a proper date\n");
            continue;
            }
        }
        if (month == 2 && !(1 <= day && day <= 28)) {
            if (!(is_leap_year(year) && day == 29)) {
                printf("Enter a proper date\n");
                continue;
            }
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
        appointments[count_app].doctor = doctors[target_ind_doc];
        appointments[count_app].patient = patients[target_int_pat];
        appointments[count_app].appointment_id = count_app + 1;
        count_app++;
    }
    else {
        printf("This time is already booked, please choose another date.\n");
        return;
    }
    printf("Appointment has been successfully booked\n");
}

// Done
void cancel_appointment() {
    int id = 0;
    int target_ind = -1;
    Appointment *temp = NULL;
    while (true) {
        view_appointments();
        printf("Enter an appointment id to cancel: ");
        scanf("%d", &id);
        if (getchar() != '\n') {
                printf("Enter a valid appointment's id!\n");
                while (getchar() != '\n') {}
                continue;
        }
        for (int i = 0; i <count_app; i++) {
            if (appointments[i].appointment_id == id) {
                target_ind = i;
                break;
            }
        }
        if (target_ind == -1) {
            printf("Enter a valid appointment's id!\n");
            continue;
        }
        break;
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

int letter_space(const char *str){
    int hasc=0; // We'll use "hasc" to see if we have at least one letter to avoid name/spec. that just contains spaces
    for (int i=0; str[i]!='\0'; i++){
        if (!isalpha(str[i]) && !isspace(str[i])) // It's wrong if name/spec contain anything except letter and spaces
            return 0;
        if (!isspace(str[i]))
            hasc=1; // We found at least one letter
    }
    return hasc; // If name/spec. hasn't any letter and contains just spaces, it returns 0
}

int number_space(const char *str){
    int hasd=0; // We'll use "hasd" to see if we have at least one number to avoid contact that just contains spaces
    for (int i=0; str[i]!='\0'; i++){
        if (!isdigit(str[i]) && !isspace(str[i])) // It's wrong if contact contain anything except number and spaces
            return 0;
        if (!isspace(str[i]))
            hasd=1; // We found at least one number
    }
    return hasd; // If contact hasn't any number and contains just spaces, it returns 0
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
    do{
        printf("Enter Name: ");
        fgets(doctors[count_doc].name, 50, stdin);
        clean_newline(doctors[count_doc].name);
        if(!letter_space(doctors[count_doc].name))
            printf("Name must contain only letters and spaces(at least 1 letter)\n");
    } while(!letter_space(doctors[count_doc].name));

    do{
        printf("Enter Specialization: ");
        fgets(doctors[count_doc].spec, 50, stdin);
        clean_newline(doctors[count_doc].spec);
        if(!letter_space(doctors[count_doc].spec))
            printf("Spacialization must contain only letters and spaces(at least 1 letter)\n");
    } while(!letter_space(doctors[count_doc].spec));

    do{
        printf("Enter Contact: ");
        fgets(doctors[count_doc].contact, 20, stdin);
        clean_newline(doctors[count_doc].contact);
        if(!number_space(doctors[count_doc].contact))
            printf("Contact must contain only numbers and spaces(at least 1 number)\n");
    } while(!number_space(doctors[count_doc].contact));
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

// Deleting a doctor from the list
void delete_doc(){
    int id, found = 0;
    Doctor *tmp;

    if (count_doc==0){
        printf("No records to delete! (-_-)\n");
        return;
    }
    printf("Enter Doctor ID to delete:\n");
    scanf("%d", &id);
    for (int i=0; i<count_doc; i++){
        if(doctors[i].id == id){
            found=1;
            for(int j=i; j< count_doc-1; j++){
                doctors[j] = doctors[j+1];
            }
            count_doc--;
            tmp = doctors;
            tmp = realloc(doctors, count_doc* sizeof(Doctor));
            if (!tmp) {
                printf("Memory error occurred.\n");
                return;
            }
            free(doctors);
            doctors = tmp;
            printf("Doctor deleted succesfully!\n");
            break;
        }
    }
    if (!found)
        printf("Doctor with this ID %d not found!\n", id);
}

// Menu
void Menu_doc() {
    int choice;
    do {
        printf("\n#=*= DOCTOR MANAGEMENT SYSTEM =*=#\n");
        printf("1. Add Doctor\n");
        printf("2. View All Doctors\n");
        printf("3. Search Doctor\n");
        printf("4. Update Doctor\n");
        printf("5. Delete Doctor\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) { // With this one we don't let endless loop if user write smth else like text etc. 
            while(getchar()!='\n'); 
            printf("%s", "Enter only 1, 2, 3, 4, 5 or 6!\n");
            continue;
        }
        getchar();
        switch (choice) {
            case 1: add_doc(); break;
            case 2: display_docs(); break;
            case 3: search_doc(); break;
            case 4: update_doc(); break;
            case 5: delete_doc(); break;
            case 6:
                printf("Exiting... Memory freed.\n");

                break;
            default: printf("Just press 1 to 6!\n");
        }
    } while (choice != 6);
}

// Done
void regist(int num){
    printf("----------PATIENTS REGISTRATION-----------\n\n");
    //write int instead of patient
    Patient *temp = realloc(patients,(count_pat+num)*sizeof(Patient));
    if (!temp) {
        printf("Memory error occurred\n");
        return;
    }
    patients = temp;

    for(int i=count_pat;i<num+count_pat;i++){
        patients[i].dis = NULL;
        patients[i].countdis = 0; //forget to write them (garbage value )
        patients[i].id = i + 1;
        printf("PATIENT number %d\n\n",i+1);
        bool continue_pat=true;
        bool continue_doc=true;
        while(continue_pat){
            bool ischarpat=true;
            printf("Enter the name of patient: ");
            fgets(patients[i].name,sizeof(patients[i].name),stdin);
            patients[i].name[strlen(patients[i].name)-1]='\0';
            if (strlen(patients[i].name) == 0) {
                printf("Name cannot be empty!\n");
                continue;
            }
            for(int k=0;k<strlen(patients[i].name);k++){
                if(!((patients[i].name[k]>='A' && patients[i].name[k]<='Z')||(patients[i].name[k]>='a' && patients[i].name[k]<='z')||(patients[i].name[k] == ' '))){
                    printf("Name can only contain letters!");
                    ischarpat=false;
                    break;
                }
                  
            }
            if(ischarpat){
                continue_pat=false;
            }

        }
        
        while (true) {
            printf("Enter the age of patient: ");
            if(scanf("%d",&patients[i].age)==1){
                if(getchar()!='\n'){
                    while (getchar()!='\n');
                }
                else{
                    break;
                }
            } 
            else{
                printf("Incorrect input! Try again.\n");
                while(getchar()!='\n');
        }
    }
        
        while(true){
            printf("Enter contact number: ");
            
            if(scanf("%d",&patients[i].cont)==1){
                if(getchar()!='\n'){
                    while (getchar()!='\n');
                }
                else{
                    break;
                }
            } 
            else{
                printf("Incorrect input! Try again.\n");
                while(getchar()!='\n');
        }
    }

        while(continue_doc){
            bool ischardoc=true;
            int doc_id;
            int t=0;
            display_docs();
            printf("Enter the doctor's id: ");
            scanf ("%d",&doc_id);
            getchar();
            for(int k=0;k<count_doc;k++){
                if(doc_id==doctors[k].id){
                    patients[i].Doctor=doctors[k];
                    t=1;
                }
            }
            if(!t){
                printf("id is not found\n");
            }
            else {
                continue_doc = false;           
            }
}   
    }
     count_pat+=num;
     printf("Patient(s) registered successfully!\n");
}
// Done
void update (int id){
    while (true){
        int i=0;
        for (i=0;i<count_pat;i++){
            if (id==patients[i].id){
                int choice;
                
                printf("\n1-name\n2-age\n3-contact number\n4-disease history\n5-doctor\nEnter what to change: ");
                scanf("%d",&choice);
                getchar();//forgot getchar

                switch(choice){
                    case 1: 
                        bool continue_pat=true;
                        while(continue_pat){
                            bool ischarpat=true;
                            printf("Enter the new name of patient: ");
                            fgets(patients[i].name,sizeof(patients[i].name),stdin);
                            patients[i].name[strlen(patients[i].name)-1]='\0';
                            if (strlen(patients[i].name) == 0) {
                                printf("Name cannot be empty!\n");
                                continue;
                            }
                            for(int k=0;k<strlen(patients[i].name);k++){
                                if(!((patients[i].name[k]>='A' && patients[i].name[k]<='Z')||(patients[i].name[k]>='a' && patients[i].name[k]<='z')||(patients[i].name[k] == ' '))){
                                    printf("Name can only contain letters!");
                                    ischarpat=false;
                                    break;
                                }
                            }                        
                            if (ischarpat) continue_pat = false;
                        }                            
                        break;

                    case 2:
                        while (true) {
                        printf("Enter the new age of patient: ");
                        if(scanf("%d",&patients[i].age)==1){
                            if(getchar()!='\n'){
                                while (getchar()!='\n');
                            }
                            else{
                                break;
                            }
                        } 
                        else{
                            printf("Incorrect input! Try again.\n");
                            while(getchar()!='\n');
                    }
                }
                        
                        break;
                    case 3:
                        while(true){
                        printf("Enter new contact number: ");
                        
                        if(scanf("%d",&patients[i].cont)==1){
                            if(getchar()!='\n'){
                                while (getchar()!='\n');
                            }
                            else{
                                break;
                            }
                        } 
                        else{
                            printf("Incorrect input! Try again.\n");
                            while(getchar()!='\n');
                    }
                    
                }
                break;
                        
                    case 4:
                        char tempdis[200];
                        printf("Enter the disease that you want to add: ");
                        fgets(tempdis,sizeof(tempdis),stdin);
                        tempdis[strlen(tempdis)-1] = '\0';
                        patients[i].dis=realloc(patients[i].dis,(patients[i].countdis+1)*sizeof(char*));//forgot *
                        patients[i].dis[patients[i].countdis]=malloc((strlen(tempdis)+1)*sizeof(char));//forgot i in countdis and +1 in strlen
                        if (patients[i].dis[patients[i].countdis]==NULL) {
                            printf("Memory allocation error\n");
                            return;
                        }
                        strcpy(patients[i].dis[patients[i].countdis], tempdis);
                        patients[i].countdis++;
                        
                        break;
                     case 5: {
                        bool continue_doc=true;
                        while(continue_doc){
                            int doc_id;
                            int t=0;
                            printf("Enter the doctor's id: ");
                            scanf("%d",&doc_id);
                            getchar();
                            for(int k=0;k<count_doc;k++){
                                if(doc_id==doctors[k].id){
                                    patients[i].Doctor=doctors[k];
                                    t=1;
                                }
                            }
                            if(!t){
                                printf("id is not found, try again: ");
                            }
                            else{
                                continue_doc=false;
                            }
                        }                    
                        break;
                    }                        
                }                            
                break;                      
            }                                
        }                                    
        if(i == count_pat){
            printf("ID not found! Try again: ");
            scanf("%d", &id);
            getchar();
        }
        else {
            break;                           
        }
    }                                       
}   

FILE *fptr;
FILE *fptr2;

void doctor_report(int doctor_id) {

    /*Fix (Tima ebalay)*/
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
            for (int j = 0; j < count_bills; j++) {
                if (bills_data[j].patients.id == patients[i].id) {
                    total_revenue += bills_data[j].amount;
                    if (bills_data[j].paid)//Note for Naum--->eto chtobi schitat to chto ludi oplatili i net po otdelnosti
                        paid_revenue = paid_revenue + bills_data[j].amount;
                    else
                        unpaid_revenue = unpaid_revenue + bills_data[j].amount;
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

void save_id(int last_id){
    FILE *file2=fopen("Data.bin","wb");
    fwrite(&last_id, sizeof(int), 1, file2);
    fclose(file2);
}


void Service_add(Service **services) {
    Service *tmp = realloc(*services, (count_serv + 1) * sizeof(Service));
    if (!tmp) {
        printf("Memory error!\n");
        return;
    }

    *services = tmp;

    Service *s = &(*services)[count_serv];

    printf("Enter name: \n");//otstupi tok ostalos
    scanf(" %99[^\n]", s->name);//NOTE FOR NAUM--> Смотри это типо он берет 99 символов до конца строки, это будет лучше, но работает или нет , это уже совсем другой вопрос
    printf("Enter price: \n");//i tuta
    scanf("%d", &s->price);

    s->id_of_procedure = count_serv + 1;
    count_serv++;
}

void delete_service(Service *services, int id) {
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
    tmp=realloc(services, sizeof(Doctor)*count_serv);
    if (!tmp) {
        printf("Memory error occurred\n");
        return;
    }
    free(services);
    services = tmp;
    printf("Deleted\n");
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

void Menu_patient(){
    int choice;
    int num;
    int id;
    do{
        printf("\n#=*= PATIENT MANAGEMENT =*=#\n");
        printf("1. Register Patients\n");
        printf("2. View Patient\n");
        printf("3. Search Patient by ID\n");
        printf("4. Update Patient\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n'); 
            printf("%s", "Enter only 1, 2, 3, 4 or 5!");
            continue;
        }
        getchar();
        switch(choice){
            case 1:
                printf("Enter the number of people that you want to register: ");
                scanf("%d",&num);
                getchar();
                regist(num);
                break;
            case 2:
                retrieve_all();
                break;
            case 3:
                printf("Enter id: ");
                scanf("%d",&id);
                retrieve(id);
                break;
            case 4:
                printf("Enter id: ");
                scanf("%d",&id);
                update(id);
                break;
            case 5:
                printf("Exiting... \n");
                break;
            default:
                printf("Just press 1 to 5!\n");
        }
    } while(choice!=5);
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

int main(void) {
    // Menu();
    // regist(2);


    // int exit = 0;
    // while (exit != 1) {
    // book_appointment();
    // view_appointments();
    // printf("Do you want to exit?: ");
    // scanf("%d", &exit);
    // }
    // cancel_appointment();
    // view_appointments();

    int choice;
    do{
        printf("\n#=*= HOSPITAL MANAGEMENT SYSTEM =*=#\n");
        printf("1. Doctor Management\n");
        printf("2. Patient Management\n");
        printf("3. Appointment Management\n");
        printf("4. Billing\n");
        printf("5. Reporting\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1){
            while(getchar() != '\n'); 
            printf("%s", "Enter only 1, 2, 3, 4, 5 or 6 !");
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
                //Menu_billing();
            case 5:
                //Menu_reporting();
            case 6:
                printf("Exiting... \n");
                break;
            default:
                printf("Just press 1 to 6!\n");
        }
    } while(choice != 6);
}
