#include <utility>
#include <cstring>
#include "algs.h"


void bubble_sort(int* arr, size_t len){
    bool swapped = false;

    for (unsigned i = 0; i < len - 1; ++i){
        for (unsigned j = 0; j < len - i - 1; ++j){
	    if (arr[j] > arr[j + 1]){
		swapped = true;
                std::swap(arr[j], arr[j + 1]);  
	    }
	}
	if (!swapped)
	    break;
    }
}


void insert_sort(int* arr, size_t len){
    for (unsigned i = 1; i < len; ++i){
        unsigned k = i;
	while ((k > i - 1) && (arr[k] <= arr[k - 1])){
	    std::swap(arr[k], arr[k - 1]);
	    --k;
	}
    }
}


void selection_sort(int* arr, size_t len){
    for (unsigned i = 0; i < len - 1; ++i){
        for (unsigned j = i; j < len; ++j){
	    int min_el = arr[i];
	    unsigned ind_min = i;
            if (arr[j] < min_el){
	        min_el = arr[j];
		ind_min = j;
	    }
	    std::swap(arr[ind_min], arr[i]);
	}

    }
}


void merge(int* arr, int left, int right, int mid){
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int* L = new int[n1];
    int* R = new int[n2];

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
	else
            arr[k++] = R[j++];

    }

    while (i < n1)
        arr[k++] = L[i++];

    while (j < n2)
        arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}


void merge_sort(int* arr, int left, int right){
    if (left >= right) return;
    
    int mid = (left + right)/2;
    merge_sort(arr, left, mid);
    merge_sort(arr, mid + 1, right);
    
    merge(arr, left, right, mid);

}


int partition(int* arr, int left, int right) {
    int pivot = arr[right];        
    int i = left - 1;              

    for (int j = left; j < right; ++j) {
        if (arr[j] <= pivot) {
            ++i;
            std::swap(arr[i], arr[j]);
        }
    }

    std::swap(arr[i + 1], arr[right]);
    return i + 1;                  
    }


void quick_sort(int* arr, int left, int right) {
    if (left >= right) return;

    int pivotIndex = partition(arr, left, right);

    quick_sort(arr, left, pivotIndex - 1);
    quick_sort(arr, pivotIndex + 1, right);
}


void radix_sort(int* arr, size_t len) {
    int* output = new int[len];
    const int base = 256;

    for (int pass = 0; pass < 4; ++pass) {
        int count[base] = {0};

        for (int i = 0; i < len; ++i) {
            unsigned byte = (arr[i] >> (pass * 8)) & 0xFF;
            count[byte]++;
        }

        if (pass == 3) {
            int sum = 0;

            for (int i = 128; i < 256; ++i) {
                int tmp = count[i];
                count[i] = sum + tmp;
                sum += tmp;
            }

            for (int i = 0; i < 128; ++i) {
                int tmp = count[i];
                count[i] = sum + tmp;
                sum += tmp;
            }
        }
        else {
            for (int i = 1; i < base; ++i)
                count[i] += count[i - 1];
        }

        for (int i = len - 1; i >= 0; --i) {
            unsigned byte = (arr[i] >> (pass * 8)) & 0xFF;
            output[--count[byte]] = arr[i];
        }

        std::memcpy(arr, output, len * sizeof(int));
    }

    delete[] output;
}
