#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

const int LINES = 2004;

// Prototypes
int* sort_list(int *arr, int length);
int minimum(int *arr, int length);
int indexOf(int target, int *original, int length);

int main()
{
    FILE *input_ptr = fopen("input.txt", "r");
    
    // Allocate list
    int *unique_numbers = malloc(LINES*sizeof(int));

    for (int i = 0; i < LINES; i++)
    {
        fscanf(input_ptr, "%d", &unique_numbers[i]); 
    }
    
    // Sort said list
    int *sorted_numbers = sort_list(unique_numbers, LINES);
    
    // Check array (DEBUG)
    // for (int i = 0; i < LINES; i++)
    // {
    //     printf("%d\n", sorted_numbers[i]);
    // }
    
    // Counting
    int top3[] = {-1,-1,-1};
    int top3_ct[4] = {0};
    int top3_length = 3;

    for (int i = 0; i < LINES; i++)
    {
        int top3index = indexOf(sorted_numbers[i], top3, top3_length);
        if (top3index >= 0)
        {
            top3_ct[top3index]++;
        }
        else
        {
            // find proper index to plug in new number
            // compare new num with min ct of stored
            if(minimum)
            {
                
                // does the placeholder get cemented or does it get replaced with a new placeholder?
            }
            top3_ct[3]++;
            
            
            top3index = indexOf(minimum(top3_ct, top3_length), top3_ct, top3_length);
            top3[top3index] = sorted_numbers[i];
            top3_ct[top3index] = 1;
        }
    }
    
    for (int i = 0; i < top3_length; i++)
    {
        printf("Number %d appeared %d times.\n", top3[i], top3_ct[i]);
    }


    fclose(input_ptr);
    return 0;
}

int* copy_list(int *arr, int length)
{
    int *output = malloc(length * sizeof(int));
    
    for (int i = 0; i < length; i++)
    {
        output[i] = arr[i];
    }
    
    return output;
}

int* sort_list(int *arr, int length)
{
    int *output = copy_list(arr, length);
    
    for (int i = 0; i < length; i++)
    {
        for (int j = 0; j < length - i; j++)
        {
            int temp = output[j];
            if (temp > output[j+1])
            {
                output[j] = output[j+1];
                output[j+1] = temp;
            }
        }
    }
    
    return output;
}

int leastOf(int a, int b)
{
    if (a < b) {return a;} else {return b;}
}

int minimum(int *arr, int length)
{
    if (length == 2)
    {
        return leastOf(arr[0], arr[1]);
    }
    else if (length == 1)
    {
        return arr[0];
    }
    // else
    // {
    //     length--;
    // }
    
    int half_length = (int) (length/2.0 + 0.5);
    int *L_half = copy_list(arr, length);
    int *R_half = copy_list(&arr[half_length], half_length);
    
    int L_least = minimum(L_half, half_length);
    int R_least = minimum(R_half, length - half_length);

    return leastOf(L_least, R_least);
}

int indexOf(int target, int *original, int length)
{
    for (int i = 0; i < length; i++)
    {
        if (original[i] == target)
        {
            return i;
        }
    }
    return -1;
}=