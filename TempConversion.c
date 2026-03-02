#include <stdio.h>
#include <stdlib.h>

// Conversion functions
float celsius_to_fahrenheit(float c) { return (c * 9.0 / 5.0) + 32; }
float fahrenheit_to_celsius(float f) { return (f - 32) * 5.0 / 9.0; }
float celsius_to_kelvin(float c) { return c + 273.15; }
float kelvin_to_celsius(float k) { return k - 273.15; }
float fahrenheit_to_kelvin(float f) { return celsius_to_kelvin(fahrenheit_to_celsius(f)); }
float kelvin_to_fahrenheit(float k) { return celsius_to_fahrenheit(kelvin_to_celsius(k)); }

// Categorization & advisory
void categorize_temperature(float celsius) {
    if (celsius < 0) {
        printf("Category: Freezing. Advisory: Wear a heavy coat!\n");
    } else if (celsius <= 10) {
        printf("Category: Cold. Advisory: Wear a jacket.\n");
    } else if (celsius <= 25) {
        printf("Category: Comfortable. Advisory: Enjoy the weather.\n");
    } else if (celsius <= 35) {
        printf("Category: Hot. Advisory: Stay hydrated.\n");
    } else {
        printf("Category: Extreme Heat. Advisory: Stay indoors.\n");
    }
}

// Menu helper
int get_scale_input(const char* prompt) {
    int choice;
    printf("%s\n1. Celsius\n2. Fahrenheit\n3. Kelvin\nChoice: ", prompt);
    fflush(stdout);
    if (scanf("%d", &choice) != 1) {
        while(getchar() != '\n'); // clear invalid input
        return -1;
    }
    if (choice < 1 || choice > 3) return -1;
    return choice;
}

// Main program
int main() {
    while (1) {
        float temp;
        printf("\nEnter the temperature value (or a non-number to quit): ");
        fflush(stdout);
        if (scanf("%f", &temp) != 1) break; // exit on invalid input
        while(getchar() != '\n'); // clear buffer

        int from_scale = get_scale_input("Select input scale:");
        if (from_scale == -1) {
            printf("Invalid choice. Try again.\n");
            continue;
        }

        int to_scale = get_scale_input("Select target scale:");
        if (to_scale == -1 || to_scale == from_scale) {
            printf("Invalid conversion choice. Try again.\n");
            continue;
        }

        // Check for invalid Kelvin input
        if ((from_scale == 3 && temp < 0)) {
            printf("Invalid input: Kelvin cannot be negative.\n");
            continue;
        }

        float result_celsius = 0.0;
        // Convert input to Celsius first
        switch (from_scale) {
            case 1: result_celsius = temp; break;           // Celsius
            case 2: result_celsius = fahrenheit_to_celsius(temp); break;
            case 3: result_celsius = kelvin_to_celsius(temp); break;
        }

        // Convert Celsius to target scale
        float converted = 0.0;
        switch (to_scale) {
            case 1: converted = result_celsius; break;
            case 2: converted = celsius_to_fahrenheit(result_celsius); break;
            case 3: converted = celsius_to_kelvin(result_celsius); break;
        }

        printf("Converted temperature: %.2f\n", converted);
        categorize_temperature(result_celsius);
    }

    printf("Program terminated.\n");
    return 0;
}