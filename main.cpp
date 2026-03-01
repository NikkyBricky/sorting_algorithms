#include <iostream>
#include <ctime>
#include "algs.h"


void print_arr(int* arr, size_t len){
    for (unsigned i = 0; i < len; ++i){
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
}


int* copy_arr(int* arr, size_t len){
    int* arr_copy = new int[len]; 
    for (unsigned i = 0; i < len; ++i){
        arr_copy[i] = arr[i];
    }
    return arr_copy;
}


int main(int argc, char** argv){
    if (argc != 4)
	    return -1;
    
    int max_num = atoi(argv[1]);
    int min_num = atoi(argv[2]);
    size_t len = atoi(argv[3]);

    int* arr = new int[len];

    srand(time(nullptr));

    for (unsigned i = 0; i < len; ++i){
        arr[i] = min_num + rand() % (max_num - min_num + 1);
    }
    
    std::cout << "Arr at the start:" << std::endl;
    print_arr(arr, len);

    std::cout << "Bubble sort:" << std::endl;
    bubble_sort(arr, len);
    print_arr(arr, len);

    std::cout << "Insert sort:" << std::endl;
    int* arr_copy = copy_arr(arr, len);
    insert_sort(arr_copy, len);
    print_arr(arr_copy, len);
    delete[] arr_copy;
    
    std::cout << "Selection sort:" << std::endl;
    arr_copy = copy_arr(arr, len);
    selection_sort(arr_copy, len);
    print_arr(arr_copy, len);
    delete[] arr_copy;
    
    std::cout << "Merge sort:" << std::endl;
    arr_copy = copy_arr(arr, len);
    merge_sort(arr_copy, 0, len - 1);
    print_arr(arr_copy, len);
    delete[] arr_copy;
   
    std::cout << "Quick sort:" << std::endl;
    arr_copy = copy_arr(arr, len);
    quick_sort(arr_copy, 0, len - 1);
    print_arr(arr_copy, len);
    delete[] arr_copy;
   
    std::cout << "Radix sort:" << std::endl;
    arr_copy = copy_arr(arr, len);
    radix_sort(arr_copy, len);
    print_arr(arr_copy, len);
    delete[] arr_copy;

    delete[] arr;
    return 0;
}
