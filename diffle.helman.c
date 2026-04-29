#include <stdio.h>
#include <math.h>

// Function for (base^exp) % mod
long long power(long long base, long long exp, long long mod) {
    long long res = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp = exp / 2;
    }
    return res;
}

int main() {
    long long p, g, a, b;

    printf("Public Parameters (Prime p, Base g): ");
    scanf("%lld %lld", &p, &g);

    printf("Alice's Private Key (a): "); scanf("%lld", &a);
    long long A = power(g, a, p);
    printf("Alice sends Public Value (A = g^a mod p): %lld\n\n", A);

    printf("Bob's Private Key (b): "); scanf("%lld", &b);
    long long B = power(g, b, p);
    printf("Bob sends Public Value (B = g^b mod p): %lld\n\n", B);

    long long secretAlice = power(B, a, p);
    long long secretBob = power(A, b, p);

    printf("--- Shared Secret Calculation ---\n");
    printf("Alice computes (B^a mod p): %lld\n", secretAlice);
    printf("Bob computes (A^b mod p):   %lld\n", secretBob);

    return 0;
}