#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <pthread.h>

// i added  the maximum mumber and length of terms and line in both polynomial and the input file 
#define MAX_TERMS 100
#define MAX_LINE_LENGTH 256




// i first added the structure to store data for a polynomial
typedef struct {
    double *coefficients;
    int *exponents;
    int termsCount;
    double x;
} PolynomialData;


// also the structure thread specific data
typedef struct {
    PolynomialData *data;
    int start;
    int end;
    FILE *outputFile;
    pthread_mutex_t *mutex;
} ThreadData;

//adding the fuction 
void processPolynomial(const char *line, PolynomialData *poly) {
    char *equalsPosition = strchr(line, '=') + 2;
    const char *x_val = strstr(line, "(x=");
    poly->x = atof(x_val + 3);

    poly->coefficients = malloc(MAX_TERMS * sizeof(double));
    poly->exponents = malloc(MAX_TERMS * sizeof(int));
    if (poly->coefficients == NULL || poly->exponents == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    poly->termsCount = 0;

    const char *token = strtok(equalsPosition, " +");
    while (token && token < x_val) {
        double coef;
        int exp;

        if (strchr(token, '^') != NULL) {
            sscanf(token, "%lfx^%d", &coef, &exp);
            poly->coefficients[poly->termsCount] = coef;
            poly->exponents[poly->termsCount] = exp;
        } else if (strchr(token, 'x') != NULL) {
            sscanf(token, "%lfx", &coef);
            poly->coefficients[poly->termsCount] = coef;
            poly->exponents[poly->termsCount] = 1;
        } else if (strchr(token, ' ') == NULL) {
            sscanf(token, "%lf", &coef);
            poly->coefficients[poly->termsCount] = coef;
            poly->exponents[poly->termsCount] = 0;
        } else {
            continue;
        }

        poly->termsCount++;
        token = strtok(NULL, " +");
    }
}
// to calculate thr derivative of the poyinomials
void calculateDerivative(
    const PolynomialData *poly,
    double *derivativeCoefficients,
    int *derivativeExponents,
    double *gradientValue
) {


    *gradientValue = 0;
    int derivativeIndex = 0;



    for (int i = 0; i < poly->termsCount; i++) {
        if (poly->exponents[i] != 0) {
            derivativeCoefficients[derivativeIndex] = poly->coefficients[i] * poly->exponents[i];
            derivativeExponents[derivativeIndex] = poly->exponents[i] - 1;
            *gradientValue += derivativeCoefficients[derivativeIndex] * pow(
                poly->x, derivativeExponents[derivativeIndex]
            );
            derivativeIndex++;
        }
    }
}

void *processChunk(void *arg) {
    const ThreadData *data = (ThreadData *) arg;
    double derivativeCoefficients[MAX_TERMS];
    int derivativeExponents[MAX_TERMS];






    for (int i = data->start; i <= data->end; i++) {
        memset(derivativeCoefficients, 0, sizeof(derivativeCoefficients));
        memset(derivativeExponents, 0, sizeof(derivativeExponents));

        const PolynomialData *poly = &data->data[i];
        double gradientValue;
        calculateDerivative(poly, derivativeCoefficients, derivativeExponents, &gradientValue);

        pthread_mutex_lock(data->mutex);
        fprintf(data->outputFile, "Polynomial number %d: dy/dx = ", i + 1);
        int firstTerm = 1;
        for (int j = 0; j < poly->termsCount; j++) {
            if (derivativeCoefficients[j] != 0) {
                if (!firstTerm) {
                    fprintf(data->outputFile, " + ");
                }
                fprintf(data->outputFile, "%.2lfx^%d", derivativeCoefficients[j], derivativeExponents[j]);
                firstTerm = 0;
            }
        }
        if (firstTerm) {
            fprintf(data->outputFile, "0");
        }
        fprintf(data->outputFile, " Gradient = %.2lf\n", gradientValue);
        pthread_mutex_unlock(data->mutex);
    }
    return NULL;
}

int main(const int argc, char **argv) {
    if (argc != 3) {
        printf("Please provide the number of threads and the input file\n");
        exit(0);
    }

    FILE *file = fopen(argv[2], "r");
    if (file == NULL) {
        printf("Unable to open provided file\n");
        exit(0);
    }

    int numberOfLines = 0;
    char ch;
    while ((ch = fgetc(file)) != EOF) {
        if (ch == '\n') {
            numberOfLines++;
        }
    }
    rewind(file);


    PolynomialData *data = malloc(numberOfLines * sizeof(PolynomialData));
    if (data == NULL) {
        printf("Unable to allocate memory\n");
        fclose(file);
        exit(0);
    }





    char line[MAX_LINE_LENGTH];
    for (int i = 0; i < numberOfLines; i++) {
        fgets(line, sizeof(line), file);
        processPolynomial(line, &data[i]);
    }
    fclose(file);

    FILE *outputFile = fopen("output.txt", "w");
    if (outputFile == NULL) {
        printf("Unable to open output file\n");
        exit(0);
    }





    const int numberOfThreads = atoi(argv[1]);
    pthread_t threads[numberOfThreads];
    ThreadData thread_data[numberOfThreads];
    pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
    const int chunkSize = numberOfLines / numberOfThreads;
    const int remainder = numberOfLines % numberOfThreads;


    int start = 0;
    for (int i = 0; i < numberOfThreads; i++) {
        thread_data[i].data = data;
        thread_data[i].start = start;
        thread_data[i].end = start + chunkSize - 1 + (i < remainder ? 1 : 0);
        thread_data[i].outputFile = outputFile;
        thread_data[i].mutex = &mutex;
        pthread_create(&threads[i], NULL, processChunk, &thread_data[i]);
        start = thread_data[i].end + 1;
    }

    for (int i = 0; i < numberOfThreads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < numberOfLines; i++) {
        free(data[i].coefficients);
        free(data[i].exponents);
    }
    
    
    
    free(data);
    fclose(outputFile);
    pthread_mutex_destroy(&mutex);

    return 0;
}

