#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HOSP_FILE "hospitals.dat"
#define PAT_FILE  "patients.dat"

// Structure to store hospital details
struct Hospital {
    char city[30];
    char name[40];
    int id;
    int beds;
    float bedPrice;
    float rating;
    int reviews;
};

// Structure to store patient details
struct Patient {
    char name[40];
    int id;
    int age;
    char disease[40];
    int hospitalID;
};

/* ---------- Function Prototypes ---------- */
int isHospitalIDUnique(int id);
void addHospital();
void displayHospitals();
void displayHospitalsByCity();
void sortByBedPrice();
void sortByBeds();
void sortByName();
void sortByRatingReviews();
int isPatientIDUnique(int id);
void addPatient();
void displayPatients();
void decreaseBed(int hospitalID);

void menu();

/* ---------- Main ---------- */
int main() {
    menu();
    return 0;
}

/* ---------- Menu ---------- */

void menu() {
    int choice;
    do {
        printf("\n===== HOSPITAL MANAGEMENT SYSTEM =====\n");
        printf("1. Add Hospital\n");
        printf("2. Display Hospitals\n");
        printf("3. Display Hospitals by City\n");
        printf("4. Sort Hospitals by Bed Price\n");
        printf("5. Sort Hospitals by Available Beds\n");
        printf("6. Sort Hospitals by Name\n");
        printf("7. Sort by Rating & Reviews\n");
        printf("8. Add Patient\n");
        printf("9. Display Patients\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addHospital(); break;
            case 2: displayHospitals(); break;
            case 3: displayHospitalsByCity(); break;
            case 4: sortByBedPrice(); break;
            case 5: sortByBeds(); break;
            case 6: sortByName(); break;
            case 7: sortByRatingReviews(); break;
            case 8: addPatient(); break;
            case 9: displayPatients(); break;
            case 0: printf("Exiting Program...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while(choice != 0);
}

/* ---------- Hospital Functions ---------- */
// Function to check if a hospital ID is unique
int isHospitalIDUnique(int id) {
    FILE *fp = fopen("hospitals.dat", "rb");
    if (!fp) return 1; 
    struct Hospital h;
    while(fread(&h, sizeof(h), 1, fp)) {
        if (h.id == id) {
            fclose(fp);
            return 0; 
        }
    }
    fclose(fp);
    return 1; 
}
// function to add hospitals
void addHospital() {
    FILE *fp = fopen(HOSP_FILE, "ab");
    struct Hospital h;

    if(fp == NULL) {
        printf("File error!\n");
        return;
    }

    printf("City: ");
    scanf(" %[^\n]", h.city);
    printf("Hospital Name: ");
    scanf(" %[^\n]", h.name);
    do{
        printf("Hospital ID: ");
        scanf("%d", &h.id);
         if (!isHospitalIDUnique(h.id))
        printf("Hospital ID already exists! Enter a unique ID.\n");
    else
        break;
    } while(1);
    printf("Available Beds: ");
    scanf("%d", &h.beds);
    printf("Bed Price per Day: ");
    scanf("%f", &h.bedPrice);
    printf("Rating (0-5): ");
    scanf("%f", &h.rating);
    printf("Number of Reviews: ");
    scanf("%d", &h.reviews);

    fwrite(&h, sizeof(h), 1, fp);
    fclose(fp);
    printf("Hospital added successfully!\n");
}

// function to display hospitals
void displayHospitals() {
    FILE *fp = fopen(HOSP_FILE, "rb");
    struct Hospital h;

    if(fp == NULL) {
        printf("No hospital data found.\n");
        return;
    }

    printf("\n--- Hospital Records ---\n");
    while(fread(&h, sizeof(h), 1, fp)) {
        printf("%s | %s | ID:%d | Beds:%d | Price:%.2f | Rating:%.1f | Reviews:%d\n",
               h.city, h.name, h.id, h.beds, h.bedPrice, h.rating, h.reviews);
    }
    fclose(fp);
}

// function to display hospitals by city
void displayHospitalsByCity() {
    char city[30];
    struct Hospital h;
    FILE *fp = fopen(HOSP_FILE, "rb");

    if(fp == NULL) {
        printf("File error!\n");
        return;
    }

    printf("Enter City Name: ");
    scanf(" %[^\n]", city);

    printf("\nHospitals in %s:\n", city);
    while(fread(&h, sizeof(h), 1, fp)) {
        if(strcmp(h.city, city) == 0) {
            printf("%s (ID:%d)\n", h.name, h.id);
        }
    }
    fclose(fp);
}

/* ---------- Sorting ---------- */

int countHospitals(struct Hospital arr[]) {
    FILE *fp = fopen(HOSP_FILE, "rb");
    int n = 0;
    while(fread(&arr[n], sizeof(struct Hospital), 1, fp))
        n++;
    fclose(fp);
    return n;
}

// Function to sort hospitals by bed price (high to low) and display
void sortByBedPrice() {
    struct Hospital h[100], temp;
    int n = countHospitals(h);

    for(int i=0;i<n-1;i++)
        for(int j=i+1;j<n;j++)
            if(h[i].bedPrice < h[j].bedPrice) {
                temp = h[i]; h[i] = h[j]; h[j] = temp;
            }

    for(int i=0;i<n;i++)
        printf("%s - %.2f\n", h[i].name, h[i].bedPrice);
}

// Function to sort hospitals by available beds (high to low) and display
void sortByBeds() {
    struct Hospital h[100], temp;
    int n = countHospitals(h);

    for(int i=0;i<n-1;i++)
        for(int j=i+1;j<n;j++)
            if(h[i].beds < h[j].beds) {
                temp = h[i]; h[i] = h[j]; h[j] = temp;
            }

    for(int i=0;i<n;i++)
        printf("%s - Beds:%d\n", h[i].name, h[i].beds);
}

// Function to sort hospitals alphabetically by name
void sortByName() {
    struct Hospital h[100], temp;
    int n = countHospitals(h);

    for(int i=0;i<n-1;i++)
        for(int j=i+1;j<n;j++)
            if(strcmp(h[i].name, h[j].name) > 0) {
                temp = h[i]; h[i] = h[j]; h[j] = temp;
            }

    for(int i=0;i<n;i++)
        printf("%s\n", h[i].name);
}

// Function to sort hospitals by rating and reviews (primary: rating, secondary: reviews)
void sortByRatingReviews() {
    struct Hospital h[100], temp;
    int n = countHospitals(h);

    for(int i=0;i<n-1;i++)
        for(int j=i+1;j<n;j++)
            if(h[i].rating < h[j].rating ||
              (h[i].rating == h[j].rating && h[i].reviews < h[j].reviews)) {
                temp = h[i]; h[i] = h[j]; h[j] = temp;
            }

    for(int i=0;i<n;i++)
        printf("%s - Rating:%.1f Reviews:%d\n",
               h[i].name, h[i].rating, h[i].reviews);
}


/* ---------- Patient Functions ---------- */
int isPatientIDUnique(int id) {
    FILE *fp = fopen("patients.dat", "rb");
    if (!fp) return 1; 

    struct Patient p;
    while(fread(&p, sizeof(p), 1, fp)) {
        if (p.id == id) {
            fclose(fp);
            return 0; 
        }
    }
    fclose(fp);
    return 1; 
}
// Function to add a new patient record
void addPatient() {
    FILE *fp = fopen(PAT_FILE, "ab");
    struct Patient p;

    if(fp == NULL) {
        printf("File error!\n");
        return;
    }

    printf("Patient Name: ");
    scanf(" %[^\n]", p.name);
    do{
        printf("Patient ID: ");
        scanf("%d", &p.id);
        if (!isPatientIDUnique(p.id))
        printf("Patient ID already exists! Enter a unique ID.\n");
    else
        break;
} while(1);
    printf("Age: ");
    scanf("%d", &p.age);
    printf("Disease: ");
    scanf(" %[^\n]", p.disease);
    int hospitalID;
    while (1) {
        printf("Enter Hospital ID to admit: ");
        scanf("%d", &hospitalID);

        FILE *hf = fopen("hospitals.dat", "rb");
        int found = 0;
        struct Hospital h;
        while (fread(&h, sizeof(h), 1, hf)) {
            if (h.id == hospitalID) {
                found = 1;
                break;
            }
        }
        fclose(hf);

        if (found) break;
        else printf("Hospital ID not found! Enter a valid hospital.\n");
    }

    p.hospitalID = hospitalID;

    decreaseBed(p.hospitalID);

    fwrite(&p, sizeof(p), 1, fp);
    fclose(fp);
    printf("Patient added successfully!\n");
}
// Decrease the number of available beds in hospital
void decreaseBed(int hospitalID) {
    FILE *fp = fopen("hospitals.dat", "rb+");
    if (!fp) {
        printf("Error opening hospital file!\n");
        return;
    }

    struct Hospital h;
    while(fread(&h, sizeof(h), 1, fp)) {
        if(h.id == hospitalID) {
            if(h.beds > 0) {
                h.beds -= 1;
                fseek(fp, -sizeof(h), SEEK_CUR);
                fwrite(&h, sizeof(h), 1, fp);
            } else {
                printf("Warning: No beds available in hospital %s!\n", h.name);
            }
            break;
        }
    }
    fclose(fp);
}
// Function to display all patient records
void displayPatients() {
    FILE *pf = fopen(PAT_FILE, "rb");
    FILE *hf = fopen(HOSP_FILE, "rb");
    struct Patient p;
    struct Hospital h;
    int found;

    if(pf == NULL) {
        printf("No patient data found.\n");
        return;
    }

    while(fread(&p, sizeof(p), 1, pf)) {
        found = 0;
        rewind(hf);
        while(fread(&h, sizeof(h), 1, hf)) {
            if(h.id == p.hospitalID) {
                printf("%s | %d | %s | Hospital: %s\n",
                       p.name, p.age, p.disease, h.name);
                found = 1;
                break;
            }
        }
        if(!found)
            printf("%s | Hospital not found\n", p.name);
    }

    fclose(pf);
    fclose(hf);
}

