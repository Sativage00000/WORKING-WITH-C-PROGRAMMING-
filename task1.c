#include <stdio.h>
#include <stdlib.h>

int main() {
    // alows  the user to provide the file name
    char filename[100];
    printf("Enter the name of the file: ");
    scanf("%s", filename);

    // to open the provided file for reading
    FILE *fptr = fopen(filename, "r");
    if (fptr == NULL) {
        printf("Cannot open provided file\n");
        exit(0);
    }






    // i assigned  the Variables for calculations
    int n = 0;
    float x, y, a, b;
    float sumof_x = 0, sumof_y = 0, sumof_xy = 0, sumof_x2 = 0;

    //  to read Read (x, y) pairs from the file  like accoding to the formation 
    while (fscanf(fptr, "%f,%f", &x, &y) == 2) {
        sumof_x += x;
        sumof_y += y;
        sumof_xy += x * y;
        sumof_x2 += x * x;
        n++;
    }
    fclose(fptr);

    // this Calculate r egression coefficients
    float denominator = n * sumof_x2 - sumof_x * sumof_x;
    if (denominator != 0) {
        a = (sumof_y * sumof_x2 - sumof_x * sumof_xy) / denominator;
        b = (n * sumof_xy - sumof_x * sumof_y) / denominator;
        printf("The linear regression equation is: y = %.2fx + %.2f\n", b, a);
    } else {
        printf("Cannot divide by zero\n");
        return 1;
    }
    
    
    
    // this part of code predict y for a given x
    printf("Enter a value for x: ");
    if (scanf("%f", &x) == 1) {
        y = b * x + a;
        printf("The value of y when x is %.2f is: %.2f\n", x, y);
    } else {
        printf("Invalid input\n");
    }

    return 0;
}

