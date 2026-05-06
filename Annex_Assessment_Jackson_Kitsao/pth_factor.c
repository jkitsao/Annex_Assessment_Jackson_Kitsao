/******************************************************************************

 Tested on the online C Compiler (https://www.onlinegdb.com/)

*******************************************************************************/

#include <stdio.h>
#include <math.h>

long pthFactor(long n, long p) {

    printf("INPUT => n: %ld  p: %ld\n", n, p);

    long small[100000];
    long large[100000];
    int small_count = 0;
    int large_count = 0;

    int limit = (int)sqrt((double)n);

    for (int i = 1; i <= limit; i++) {
        printf("\nChecking i = %d\n", i);

        if (n % i == 0) {
            long pair = n / i;
            printf("  Factor found: %d and %ld\n", i, pair);

            small[small_count] = i;
            small_count++;

            // skip if perfect square (e.g. sqrt(9) = 3, don't add 3 twice)
            if (i != pair) {
                large[large_count] = pair;
                large_count++;
            } else {
                printf("  Perfect square, skipping duplicate: %d\n", i);
            }
        } else {
            printf("  Not a factor\n");
        }
    }

    // reverse large[] so it goes smallest-first before we join
    int left = 0;
    int right = large_count - 1;
    while (left < right) {
        long temp = large[left];
        large[left] = large[right];
        large[right] = temp;
        left++;
        right--;
    }

    long factors[200000];
    int total = 0;

    for (int i = 0; i < small_count; i++) factors[total++] = small[i];
    for (int i = 0; i < large_count; i++) factors[total++] = large[i];

    printf("\nAll factors sorted: ");
    for (int i = 0; i < total; i++) printf("%ld ", factors[i]);
    printf("\n");

    if (p <= total) {
        printf("\nReturning %ld-th factor: %ld\n", p, factors[p - 1]);
        return factors[p - 1];
    } else {
        printf("\nNot enough factors, returning 0\n");
        return 0;
    }
}

int main() {
    long result = pthFactor(10, 3);
    printf("\nAnswer: %ld\n", result);  // should print 5
    return 0;
}