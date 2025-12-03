#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    int calories;
} Meal;

Meal meals[MAX_ITEMS];
int count = 0;

void addMeal() {
    if (count >= MAX_ITEMS) {
        printf("\nYou’ve reached the meal limit.\n");
        return;
    }

    printf("\nMeal name: ");
    scanf("%s", meals[count].name);

    printf("Calories: ");
    scanf("%d", &meals[count].calories);

    count++;
    printf("Meal added!\n");
}

void viewMeals() {
    if (count == 0) {
        printf("\nYou haven't added any meals yet.\n");
        return;
    }

    printf("\n--- Today’s Meals ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s — %d calories\n", i + 1, meals[i].name, meals[i].calories);
    }
}

void totalCalories() {
    int total = 0;
    for (int i = 0; i < count; i++) {
        total += meals[i].calories;
    }
    printf("\nTotal calories so far: %d\n", total);
}

void saveToFile() {
    FILE *file = fopen("calories.txt", "w");

    if (file == NULL) {
        printf("Couldn't save your data.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %d\n", meals[i].name, meals[i].calories);
    }

    fclose(file);
    printf("Saved to calories.txt\n");
}

int main() {
    int choice;

    do {
        printf("\n========= CALORIE TRACKER =========\n");
        printf("1. Add a meal\n");
        printf("2. See all meals\n");
        printf("3. See total calories\n");
        printf("4. Save to file\n");
        printf("5. Exit\n");
        printf("===================================\n");
        printf("Your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addMeal(); break;
            case 2: viewMeals(); break;
            case 3: totalCalories(); break;
            case 4: saveToFile(); break;
            case 5: printf("\nGoodbye!\n"); break;
            default: printf("\nThat’s not a valid option.\n");
        }

    } while (choice != 5);

    return 0;
}