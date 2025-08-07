#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/* function declarations */
void merge_sort(int a[], int length);
void merge_sort_recursion(int a[], int l, int r);
void merge_sorted_arrays(int a[], int l, int m, int r);
void print_array(int a[], int length);
bool test_sorted(int a[], int length);

/* main function */
int main(void) {
  int test_arr[4][10] = {{1, 2, 3, 7, 5, 6, 3, 3, 9, 3},
                         {3, 5, 6, 3, 8, 8, 2, 4, 5, 6},
                         {6, 7, 8, 2, 6, 7, 1, 4, 0, 3},
                         {3, 5, 8, 1, 0, 0, 0, 4, 8, 3}};
  int arr_length = 10;
  int arr_count = 4;

  for (int i = 0; i < arr_count; ++i) {
    printf("\033[1mArray %d\033[0m\n", i + 1);
    printf("\tSorting array: ");
    print_array(test_arr[i], arr_length);

    printf("\n\tReturned array: ");
    merge_sort(test_arr[i], arr_length);
    print_array(test_arr[i], arr_length);
    printf("\n");

    if (test_sorted(test_arr[i], arr_length)) {
      printf("\t\033[1;4;32m✓ Test passed\033[0m\n");
    } else {
      printf("\t\033[1;4;31m✕ Test failed\033[0m\n");
    }

    printf("\n");
  }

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

bool test_sorted(int a[], int length) {
  for (int i = 1; i < length - 1; ++i) {
    if (a[i] >= a[i - 1]) {
      continue;
    } else {
      return false;
    }
  }

  return true;
}