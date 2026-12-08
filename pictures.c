
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define MAX_FILENAME 512

typedef struct {
    int width;
    int height;
    int channels;

    unsigned char *pixels;

    unsigned char *red;
    unsigned char *green;
    unsigned char *blue;
    unsigned char *gray;

} Image;

// Load image and create matrices
int loadImage(Image *img, const char *filename)
{
    img->pixels = stbi_load(
        filename,
        &img->width,
        &img->height,
        &img->channels,
        3
    );

    if (!img->pixels) {
        printf("Error: Could not open image.\n");
        return 0;
    }

    img->channels = 3;

    int size = img->width * img->height;

    img->red   = malloc(size);
    img->green = malloc(size);
    img->blue  = malloc(size);
    img->gray  = malloc(size);

    if (!img->red || !img->green ||
        !img->blue || !img->gray) {
        printf("Memory allocation failed.\n");
        return 0;
    }

    // Extract pixel matrices
    for (int i = 0; i < size; i++) {

        int r = img->pixels[i * 3];
        int g = img->pixels[i * 3 + 1];
        int b = img->pixels[i * 3 + 2];

        img->red[i] = r;
        img->green[i] = g;
        img->blue[i] = b;

        img->gray[i] = (unsigned char)(
            0.299 * r +
            0.587 * g +
            0.114 * b
        );
    }

    return 1;
}

void saveImage(Image *img, const char *filename)
{
    int result = stbi_write_png(
        filename,
        img->width,
        img->height,
        3,
        img->pixels,
        img->width * 3
    );

    if (result) {
        printf("\nImage successfully saved: %s\n", filename);
    }
    else {
        printf("\nError saving image!\n");
    }
}

void displayPixelMatrix(Image *img)
{
    printf("\n========== PIXEL MATRIX ==========\n");

    for (int y = 0; y < img->height; y++) {

        for (int x = 0; x < img->width; x++) {

            int index = (y * img->width + x) * 3;

            int r = img->pixels[index];
            int g = img->pixels[index + 1];
            int b = img->pixels[index + 2];

            printf("(%3d,%3d,%3d) ", r, g, b);
        }

        printf("\n");
    }

    printf("==================================\n");
}

// Display a matrix
void displayMatrix(
    const char *name,
    unsigned char *matrix,
    int width,
    int height
)
{
    printf("\n====================================\n");
    printf("          %s MATRIX\n", name);
    printf("====================================\n");

    printf("Rows: %d | Columns: %d\n\n", height, width);

    for (int y = 0; y < height; y++) {

        for (int x = 0; x < width; x++) {

            printf("%3d ", matrix[y * width + x]);

        }

        printf("\n");
    }

    printf("\n====================================\n");
}

// Display image information
void imageInfo(Image *img)
{
    printf("\n========== IMAGE INFORMATION ==========\n");

    printf("Width:    %d pixels\n", img->width);
    printf("Height:   %d pixels\n", img->height);
    printf("Channels: %d\n", img->channels);

    printf("Total pixels: %d\n",
        img->width * img->height);

    printf("Matrix dimensions: %d x %d\n",
        img->height, img->width);

    printf("=======================================\n");
}

// Free memory
void freeImage(Image *img)
{
    stbi_image_free(img->pixels);

    free(img->red);
    free(img->green);
    free(img->blue);
    free(img->gray);
}

void increaseBrightness(Image *img){

    int brightness_coef;
    int total_pixels = img->height * img->width;

    printf("This photo contains %d pixels \n", total_pixels);

    printf("How much would you like to increase the brightness by?\n"); scanf("%d", &brightness_coef);

    if(brightness_coef <= 0) return;

    for(int i = 0; i < total_pixels ; ++i){

        int index = i * 3;

       // printf("%d\n", img->pixels[i]);

        int r = img->pixels[index] + brightness_coef;
        int g = img->pixels[index + 1] + brightness_coef;
        int b = img->pixels[index + 2] + brightness_coef;

        // Check RED
        if (r > 255) r = 255;
        if (r < 0) r = 0;

        // Check GREEN
        if (g > 255) g = 255;
        if (g < 0) g = 0;

        // Check BLUE
        if (b > 255) b = 255;
        if (b < 0) b = 0;

        // Assign corrected values
        img->pixels[index] = r;
        img->pixels[index + 1] = g;
        img->pixels[index + 2] = b;

    }




}

// Main
int main(void)
{
    Image img = {0};

    char filename[MAX_FILENAME];

    printf("\n");
    printf("========================================\n");
    printf("       DIGITAL IMAGE MATRIX VIEWER\n");
    printf("========================================\n");

    printf("\nEnter image filename: ");

    if (!fgets(filename, sizeof(filename), stdin))
        return 1;

    filename[strcspn(filename, "\r\n")] = '\0';

    if (!loadImage(&img, filename)) {
        freeImage(&img);
        return 1;
    }

    printf("\nImage loaded successfully!\n");

    imageInfo(&img);

    int choice;

    while (1) {

        printf("\n========== MATRIX VIEWER MENU ==========\n");

        printf("1. View Red Matrix\n");
        printf("2. View Green Matrix\n");
        printf("3. View Blue Matrix\n");
        printf("4. View Grayscale Matrix\n");
        printf("5. View ALL Matrices\n");
        printf("6. View Image Information\n");
        printf("7. Increase Brightness\n");
        printf("8. Save new image\n");
        printf("9. Display Pixel Matrix\n");
        printf("0. Exit\n");

        printf("\nSelect an option: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            break;
        }

        switch (choice) {

            case 1:
                displayMatrix(
                    "RED",
                    img.red,
                    img.width,
                    img.height
                );
                break;

            case 2:
                displayMatrix(
                    "GREEN",
                    img.green,
                    img.width,
                    img.height
                );
                break;

            case 3:
                displayMatrix(
                    "BLUE",
                    img.blue,
                    img.width,
                    img.height
                );
                break;

            case 4:
                displayMatrix(
                    "GRAYSCALE",
                    img.gray,
                    img.width,
                    img.height
                );
                break;

            case 5:
                displayMatrix(
                    "RED",
                    img.red,
                    img.width,
                    img.height
                );

                displayMatrix(
                    "GREEN",
                    img.green,
                    img.width,
                    img.height
                );

                displayMatrix(
                    "BLUE",
                    img.blue,
                    img.width,
                    img.height
                );

                displayMatrix(
                    "GRAYSCALE",
                    img.gray,
                    img.width,
                    img.height
                );
                break;

            case 6:
                imageInfo(&img);
                break;
                
            case 7:
                increaseBrightness(&img);
                break;

            case 8:
                    {
                        char outputName[256];

                        printf("Enter new image filename: ");
                        scanf("%255s", outputName);
                        saveImage(&img, outputName);

                        break;
                    }

            case 9:
                displayPixelMatrix(&img);
                break;

            case 0:
                printf("\nClosing image processor...\n");
                freeImage(&img);
                return 0;

            default:
                printf("\nInvalid selection!\n");
        }
    }

    freeImage(&img);

    return 0;
}
