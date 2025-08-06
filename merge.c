#include <stdio.h>
#include <stdlib.h>

/* function declarations */
void merge_sort(int a[], int length);
void merge_sort_recursion(int a[], int l, int r);
void merge_sorted_arrays(int a[], int l, int m, int r);
void print_array(int a[], int length);

/* main function */
int main(void) {
  int array[] = {10, 17, 23, 2, 45, 78, 34, 93, 12, 3, 5,
                 2,  16, 18, 0, 17, 67, 82, 9,  11, 45};
  int length = 21;

  // Print the initial array
  printf("Initial array:\n");
  print_array(array, length);
  printf("\n\n");

  // Sort the array
  merge_sort(array, length);

  // Print the sorted array
  printf("Sorted array:\n");
  print_array(array, length);
  printf("\n");

  return EXIT_SUCCESS;
}

/*
-
-
    function definitions
-
-
*/

void print_array(int a[], int length) {
  printf("[ ");
  for (int i = 0; i < length; ++i) {
    printf("%d ", a[i]);
  }
  printf("]");
}

void merge_sort(int a[], int length) { merge_sort_recursion(a, 0, length - 1); }

void merge_sort_recursion(int a[], int l,
                          int r) {  // l is the left most index of the section
                                    // we want to sort, and similarly for r
  if (l < r) {
    int m =
        l + (r - l) / 2;  // middle (truncated if the array is of an odd length)

    merge_sort_recursion(a, l, m);
    merge_sort_recursion(a, m + 1, r);

    merge_sorted_arrays(a, l, m, r);
  }
}

void merge_sorted_arrays(int a[], int l, int m, int r) {
  int left_length = m - l + 1;
  int right_length = r - m;

  int temp_left[left_length];
  int temp_right[right_length];

  int i, j, k;

  for (int i = 0; i < left_length; ++i) {
    temp_left[i] = a[l + i];
  }

  for (int i = 0; i < right_length; ++i) {
    temp_right[i] = a[m + 1 + i];
  }

  for (i = 0, j = 0, k = l; k <= r; ++k) {
    if ((i < left_length) &&
        (j >= right_length || temp_left[i] <= temp_right[j])) {
      a[k] = temp_left[i];
      i++;
    } else {
      a[k] = temp_right[j]; 
      j++;
    }
  }
}