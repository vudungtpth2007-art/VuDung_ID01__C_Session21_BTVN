#include <stdio.h>

struct Car {
    char model[50];
    int year;
    float price;
};

int main() {
    struct Car myCar = {"Toyota Camry", 2020, 850000000};

    printf("Model: %s\n", myCar.model);
    printf("Year: %d\n", myCar.year);
    printf("Price: %.0f VND\n", myCar.price);

    return 0;
}

