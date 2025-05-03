#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graph.h"  

int main() {
    Graph g;
    init_graph(&g); 

    int arr[MAX_VERTICES][MAX_VERTICES];
    int size;
    char filename[100];
    FILE *file;

    // Ask user for matrix size
    printf("Enter the size of the matrix: ");
    scanf("%d", &size);

    // Ask user for file name
    printf("Input your graph's file: ");
    scanf("%s", filename);

    file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    // Read the matrix from the file
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (fscanf(file, "%d", &arr[i][j]) != 1) {
                fprintf(stderr, "Error reading matrix at [%d][%d]\n", i, j);
                fclose(file);
                return 1;
            }
        }
    }
    fclose(file);

    // Create graph: add vertices
    for (int i = 0; i < size; i++) {
        char name[20];
        sprintf(name, "V%d", i);
        add_vertex(&g, name);
    }

    // Create graph: add edges based on matrix
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (arr[i][j] > 0) {
                add_edge(&g, i, j, (float)arr[i][j], FUNCTIONAL, 10);
            }
        }
    }

 
    return 0;
}
