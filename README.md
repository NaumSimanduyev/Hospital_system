# 🏥 Hospital Management System (C)

## 📌 Overview

This is a simple console-based Hospital Management System written in C.
It allows managing **patients, doctors, and appointments** using dynamic memory and file handling.

---

## ⚙️ Features

### 👨‍⚕️ Doctor Management

* Add new doctors
* View all doctors
* Store doctor details (ID, name, specialization, contact, availability)

### 🧑‍🤝‍🧑 Patient Management

* Register patients
* View all patients
* Search patient by ID
* Update patient details
* Assign doctor to patient
* Add disease history (not saved to file)

### 📅 Appointment Management

* Book appointments
* Cancel appointments
* View all appointments

---

## 💾 Data Storage

* Data is saved using **binary files (`.dat`)**
* Automatically stores:

  * Doctors
  * Patients
  * Appointments
* Disease history is stored in memory only and is **not persisted**

---

## 🧠 Concepts Used

* Structures (`struct`)
* Dynamic memory (`malloc`, `realloc`, `free`)
* File handling (`fopen`, `fread`, `fwrite`)
* Input validation
* Modular programming (multiple `.c` and `.h` files)

---

## ▶️ How to Run

1. Compile the project:

```bash
gcc main.c doctors.c patients.c appointments.c files.c billing_report.c -o hospital
```

2. Run the program:

```bash
./hospital
```

---

## ⚠️ Notes

* Make sure all `.c` and `.h` files are in the same directory
* Do not delete `.dat` files if you want to keep saved data
* Disease history resets after restarting the program

---

## 🚀 Future Improvements

* Save/load disease history
* Improve UI formatting
* Add authentication system

---

## 👨‍💻 Authors

* Naum Simanfuyev
* Khayal Teyyubov
* Timofey Yarkovoy
* Zahra Ahmadzada
* Narmin Gasimova
* Aylin Batiyeva

---
