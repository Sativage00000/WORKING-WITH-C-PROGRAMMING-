#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "lodepng.h" // to use the png files downloaded from week 6 lode png.h and loode png.c we include the LodePNG header

// for us to define the structure for passing arguments to threads
typedef struct {
    int start_row, end_row;
    int width, height;
    
    unsigned char *image;
    
    
    unsigned char *output;
} ThreadArgs;







//then we apply box blur on a portion of the image
void *apply_box_blur(void *args) {


    ThreadArgs *data = (ThreadArgs *)args;
    int start = data->start_row, end = data->end_row;
    int width = data->width, height = data->height;
    
    
    unsigned char *image = data->image;
    
    unsigned char *output = data->output;

    for (int y = start; y < end; y++) {
        for (int x = 0; x < width; x++) {
            int sumR = 0, sumG = 0, sumB = 0, count = 0;
            
            
            
            
            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    int nx = x + dx, ny = y + dy;
                    if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                        int idx = 4 * (ny * width + nx); // Pixel index in the 1D array
                        sumR += image[idx + 0];
                        sumG += image[idx + 1];
                        sumB += image[idx + 2];
                        count++;
                    }
                }
            }

            //we computing  the average and set the blurred pixel
            int idx = 4 * (y * width + x);
            output[idx + 0] = sumR / count
            output[idx + 1] = sumG / count;
            output[idx + 2] = sumB / count; 
            output[idx + 3] = image[idx + 3]; 
        }
    }
    return NULL;
}

// addong the Function to load PNG using LodePNG
unsigned char *load_png(const char *filename, unsigned *width, unsigned *height) {
    unsigned char *image = NULL;
    unsigned error = lodepng_decode32_file(&image, width, height, filename);
    if (error) {
        fprintf(stderr, "Error loading PNG: %s\n", lodepng_error_text(error));
        exit(EXIT_FAILURE);
    }
    return image;
}

// and then to save it we add fuction, to save PNG using LodePNG
void save_png(const char *filename, unsigned char *image, unsigned width, unsigned height) {
    unsigned error = lodepng_encode32_file(filename, image, width, height);
    if (error) {
        fprintf(stderr, "Error saving PNG: %s\n", lodepng_error_text(error));
        exit(EXIT_FAILURE);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.png> <output.png>\n", argv[0]);
        exit(EXIT_FAILURE);
        
        
        
        
    }

    const char *input_file = argv[1];
    const char *output_file = argv[2];
    unsigned width, height;

  
 
    unsigned char *image = load_png(input_file, &width, &height);

  
    
    unsigned char *output = (unsigned char *)malloc(4 * width * height * sizeof(unsigned char));
    if (!output) {
        fprintf(stderr, "Failed to allocate memory for output image.\n");
        exit(EXIT_FAILURE);
    }

   
    int num_threads = 4; // i could adjust it if needed
    pthread_t threads[num_threads];
    ThreadArgs args[num_threads];

    int rows_per_thread = height / num_threads;
    for (int i = 0; i < num_threads; i++) {
        args[i].start_row = i * rows_per_thread;
        args[i].end_row = (i == num_threads - 1) ? height : (i + 1) * rows_per_thread;
        args[i].width = width;
        args[i].height = height;
        args[i].image = image;
        args[i].output = output;
        pthread_create(&threads[i], NULL, apply_box_blur, &args[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }



    save_png(output_file, output, width, height);





    free(image);
    free(output);

    printf("Box blur applied successfully and saved to %s\n", output_file);
    return 0;
}

