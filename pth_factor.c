#include <stdio.h>
#include <math.h>

long  pthFactor(long n, long p) {
    if(n <= 0 || p <= 0) {
        return 0;
    }
    long factors[1000];
    long count = 0;
    for( long i =1; i * i <=n; i++){
        if (n % i == 0) {
            factors[count++]= i;
            if(i != n / i) {
                factors[count++] = n / i;
            }
        }
    }
    //bubble sort in ascending order
    for(long i = 0; i < count - 1; i++){
        for (long j = 0; j < count -i - 1; j++) {
            if (factors[j] > factors[j + 1]) {
                long temp = factors[j];
                factors[j] = factors[j + 1];
                factors[j + 1] = temp;
            }
        }
    }
    if (p<= count) {
        return factors[p - 1];
    }
    return 0;
}

int main() {
    long n, p;
    printf("Enter n and p: ");
    scanf("%ld %ld", &n, &p);
    long result = pthFactor(n, p);
    printf("The %ld-th factor of %ld is %ld\n", p, n, result);
    return 0;
}