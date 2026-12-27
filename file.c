#include <stdio.h>
#include <stdlib.h>

struct Car {
    int id;
    char brand[50];
    char model[50];
    float rentPerDay;
    int isAvailable;
};
void viewCars();

void showMenu() {
    printf("________________________________________________\n");
    printf("Car Rental System Menu:\n");
    printf("1. View Cars\n");
    printf("2. Add Car\n");
    printf("3. Update Car\n");
    printf("4. Rent a Car\n");
    printf("5. Return Car\n");
    printf("6. Delete Car\n");
    printf("7. Exit\n");
    printf("________________________________________________\n");
}
void updateCar() {
    int carid, found = 0, count = 0;
    struct Car c, cars[100];

    FILE *fp = fopen("myfile.txt", "r+");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    viewCars();
    printf("Enter the ID of the car you want to update: ");
    scanf("%d", &carid);

    // 1. Read all existing cars into the array
    while (fscanf(fp, "%d %s %s %f %d", &c.id, c.brand, c.model, &c.rentPerDay, &c.isAvailable) == 5) {
        if (c.id == carid) {
            found = 1;
            if (c.isAvailable == 0) {
                printf("You can't edit this car! (It is currently on rent)\n");
                fclose(fp);
                return; // Yahin se wapis chala jao, kuch edit na karo
            }
            printf("Enter new Brand: ");
            scanf("%s", c.brand);
            printf("Enter new Model: ");
            scanf("%s", c.model);
            printf("Enter new Rent Per Day: ");
            scanf("%f", &c.rentPerDay);
            printf("Car details updated successfully!\n");
        }
        cars[count++] = c;
    }

    if (!found) {
        printf("Car with ID %d not found!\n", carid);
        fclose(fp);
        return;
    }

    // 2. Move back to the VERY start of the file (offset 0)
    fseek(fp, 0, SEEK_SET);
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d %s %s %.2f %d\n", cars[i].id, cars[i].brand, cars[i].model, cars[i].rentPerDay, cars[i].isAvailable);
    }

    fclose(fp);
}
void addCar(){
    struct Car c;
    FILE *fp = fopen("myfile.txt", "a"); 

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\n--- Add New Car ---\n");
    printf("Enter Car ID: ");
    scanf("%d", &c.id);
    printf("Enter Brand: ");
    scanf("%s", c.brand);
    printf("Enter Model: ");
    scanf("%s", c.model);
    printf("Enter Rent Per Day: ");
    scanf("%f", &c.rentPerDay);
    c.isAvailable = 1; // Nayi car by default available hogi

    fprintf(fp, "%d %s %s %.2f %d\n", c.id, c.brand, c.model, c.rentPerDay, c.isAvailable);
    fclose(fp);

    printf("\nCar added successfully!\n");
}
void viewCars() {
    struct Car c;
    FILE *fp = fopen("myfile.txt", "r");

    if (fp == NULL) {
        printf("\nNo cars found! Add a car first.\n");
        return;
    }

    printf("\n--- All Cars ---\n");
    int found = 0;
    int ids[100];   // Print ki hui IDs yaad rakhne ke liye
    int count = 0;

    while (fscanf(fp, "%d %s %s %f %d", &c.id, c.brand, c.model, &c.rentPerDay, &c.isAvailable) == 5) {
        
        // Check karo: kya ye ID pehle print ho chuki hai?
        int alreadyShown = 0;
        for (int i = 0; i < count; i++) {
            if (ids[i] == c.id) {
                alreadyShown = 1;
            }
        }

        // Agar pehle nahi aayi, tab hi print karo
        if (alreadyShown == 0) {
            ids[count] = c.id;
            count++;

            if (c.isAvailable == 1) {
                printf("ID: %d | Brand: %s | Model: %s | Rent Per Day: %.2f (Available)\n",
                       c.id, c.brand, c.model, c.rentPerDay);
                printf("--------------------------------------------------\n");
                found = 1;
            }
            else if (c.isAvailable == 0) {
                printf("ID: %d | Brand: %s | Model: %s | Rent Per Day: %.2f (On Rent)\n",
                       c.id, c.brand, c.model, c.rentPerDay);
                printf("--------------------------------------------------\n");
                found = 1;
            }
        }
    }

    if (!found) {
        printf("No cars found in the system.\n");
    }

    fclose(fp);
}

void rentCar() {
    struct Car c;
    FILE *fp = fopen("myfile.txt", "r+");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    viewCars();
    printf("\nEnter the ID of the car you want to rent: ");
    int rentId, found = 0;
    scanf("%d", &rentId);

    while (fscanf(fp, "%d %s %s %f %d", &c.id, c.brand, c.model, &c.rentPerDay, &c.isAvailable) == 5) {
        if (c.id == rentId) {
            found = 1;
            if (c.isAvailable == 1) {
                // Pointer ko 1 character peeche '1' ke upar le jao
                fseek(fp, -1, SEEK_CUR);
                // Sirf '1' ko '0' se badal do (poori line mat likho)
                fprintf(fp, "0");
                printf("\nCar rented successfully!\n");
            } else {
                printf("\nThis car is already on rent!\n");
            }
            break; // Car mil gayi aur update ho gayi, ab loop rok do
        }
    }

    if (!found) {
        printf("\nInvalid Car ID!\n");
    }

    fclose(fp);
}
void returnCar(){
    int carid;
    struct Car c;
    FILE *fp = fopen("myfile.txt", "r+");
    printf("Enter the ID of the car you want to return: ");
    scanf("%d", &carid);
    while(fscanf(fp,"%d %s %s %f %d", &c.id, c.brand, c.model, &c.rentPerDay, &c.isAvailable) == 5){
        if(c.id == carid){
            if(c.isAvailable == 0){
                fseek(fp, -1, SEEK_CUR);
                fprintf(fp, "1");
                printf("Car returned successfully!\n");
            } else {
                printf("This car was not rented out!\n");
            }
            fclose(fp);
            return;
        }
    }
    printf("Invalid Car ID!\n");
    fclose(fp);
}   
void deleteCar(){
    int carid, found = 0, count = 0;
    struct Car c, cars[100];

    FILE *fp = fopen("myfile.txt", "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    viewCars();
    printf("Enter the ID of the car you want to delete: ");
    scanf("%d", &carid);

    // 1. Saari cars ko file se parh kar array mein save karein
    while(fscanf(fp, "%d %s %s %f %d", &c.id, c.brand, c.model, &c.rentPerDay, &c.isAvailable) == 5){
        if(c.id == carid){
            found = 1;
            if(c.isAvailable == 0){
                printf("Cannot delete! This car is currently on rent.\n");
                cars[count++] = c; // Rent par hai, is liye array mein rakho
            } else {
                printf("Car deleted successfully!\n");
                // Available hai -> array mein NA dalo (file se delete ho jayegi)
            }
        } else {
            cars[count++] = c; // Baqi sab cars array mein rakho
        }
    }
    fclose(fp);

    if(!found){
        printf("Invalid Car ID!\n");
        return;
    }

    // 2. File ko "w" mode mein khol kar sirf bachi hui cars wapis likh do
    fp = fopen("myfile.txt", "w");
    for(int i = 0; i < count; i++){
        fprintf(fp, "%d %s %s %.2f %d\n", cars[i].id, cars[i].brand, cars[i].model, cars[i].rentPerDay, cars[i].isAvailable);
    }
    fclose(fp);
}
int main() {
    int choice;

    while(1){
        showMenu();
        printf("Enter your choice (1-7)\n");
        scanf("%d",&choice);
        switch(choice){
            case 1:{
                viewCars();
                break;
            }
            case 2:{
                addCar();
                break;
            }
            case 3:{
                updateCar();
                break;
            }
            case 4:{
                rentCar();
                break;
            }
            case 5:{
                returnCar();
                break;
            }
            case 6:{
                deleteCar();
                break;
            }
            case 7:{
                printf("Exiting program.Thank you for using car rental system....\n");
                exit(0);
            }
            default:
                printf("Invalid choice! Please select between 1 and 7.\n");
        }
    }

    return 0;
} 