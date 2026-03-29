#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>

// Multi threaded program for reversing the bits
/*
Reverse a 32 bit integer with multiple threads
I think of using 4 threads, each will reverse one byte and swap it
Use proper synchronization primitives
*/

// Threads can be increased based on the size of the data
#define NUM_THREAD 4

uint32_t n = 52056;
uint32_t res = 0;
pthread_mutex_t lock;

// Each thread will be created with this function as callback
// Each thread will reverse the bits in the byte; swap and store in res.
void* reverse_bits(void* arg) {

    // arg tells the thread which byte to operate on
    // 0 -> byte1 ; 1 -> byte2 ; 2 -> byte3 ; 3 -> byte4 
    int i = *(int *)arg;

    // Finding the first byte of n
    uint8_t* byte = (uint8_t *)&n;

    // Identifying which byte the current thread should operate on
    byte = byte + i;

    // Reversing the bits of the byte
    int rev = 0;
    for (int i = 0; i < 8; i++) {
        rev = rev << 1;
        rev = rev | (*byte & 1);
        *byte = *byte >> 1;
    }

    // Storing the result in res in swapped manner
    int j = 3 - i;
    uint8_t* res_byte = (uint8_t *)&res;
    res_byte = res_byte + j;
    *res_byte = rev;

    return NULL;
}

// printing bits of unsigned 32 bit integer
void print_dec_in_bin(uint32_t n) {
    for (int i = 31; i >= 0; i--) {
        printf("%d", (n >> i) & 1);
    }
    printf("\n");
    printf("\n");
}

int main() {
    printf("Multithreaded Reverse Bits\n");
    printf("--------------------------\n");

    pthread_t thread[NUM_THREAD];
    int tid[NUM_THREAD];

    printf("Printing the bits before reversing:\n");
    print_dec_in_bin(n);

    // Lock not needed in current implementation
    pthread_mutex_init(&lock, NULL);

    for (int i = 0; i < NUM_THREAD; i++) {
        tid[i] = i;
        pthread_create(&thread[i], NULL, reverse_bits, &tid[i]);
    }

    for (int i = 0; i < NUM_THREAD; i++) {
        pthread_join(thread[i], NULL);
    }

    printf("Printing the bits after reversing:\n");
    print_dec_in_bin(res);

    pthread_mutex_destroy(&lock);

    return 0;
}