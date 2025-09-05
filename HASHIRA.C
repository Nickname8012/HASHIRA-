#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAXDIGITS 5000

// ---------- Big Integer Helpers ----------

void stripLeadingZeros(char *num) {
    int i = 0;
    while (num[i] == '0' && num[i+1] != '\0') i++;
    if (i > 0) memmove(num, num+i, strlen(num)-i+1);
}

void bigAdd(const char *a, const char *b, char *result) {
    int i = strlen(a)-1, j = strlen(b)-1, carry = 0, k = 0;
    char temp[MAXDIGITS];
    while (i >= 0 || j >= 0 || carry) {
        int d1 = (i>=0 ? a[i--]-'0' : 0);
        int d2 = (j>=0 ? b[j--]-'0' : 0);
        int sum = d1 + d2 + carry;
        temp[k++] = (sum % 10) + '0';
        carry = sum / 10;
    }
    temp[k] = '\0';
    for (int x=0; x<k; x++) result[x] = temp[k-1-x];
    result[k] = '\0';
    stripLeadingZeros(result);
}

void bigMulSmall(const char *a, int m, char *result) {
    int i = strlen(a)-1, carry = 0, k = 0;
    char temp[MAXDIGITS];
    while (i >= 0 || carry) {
        int d = (i>=0 ? a[i--]-'0' : 0);
        long long prod = 1LL*d*m + carry;
        temp[k++] = (prod % 10) + '0';
        carry = prod / 10;
    }
    temp[k] = '\0';
    for (int x=0; x<k; x++) result[x] = temp[k-1-x];
    result[k] = '\0';
    stripLeadingZeros(result);
}

// Convert base -> decimal big integer
void baseToDecimal(int base, const char *value, char *result) {
    strcpy(result, "0");
    for (int i=0; i<strlen(value); i++) {
        char temp[MAXDIGITS];
        bigMulSmall(result, base, temp);
        strcpy(result, temp);

        int digit;
        if (value[i]>='0' && value[i]<='9') digit = value[i]-'0';
        else if (value[i]>='a' && value[i]<='z') digit = value[i]-'a'+10;
        else digit = value[i]-'A'+10;

        char digStr[5];
        sprintf(digStr, "%d", digit);
        char temp2[MAXDIGITS];
        bigAdd(result, digStr, temp2);
        strcpy(result, temp2);
    }
    stripLeadingZeros(result);
}

// ---------- Main ----------
int main() {
    // ---- Test Case 1 ----
    int n1 = 4;
    int bases1[] = {10, 2, 10, 4};
    char values1[][MAXDIGITS] = {"4","111","12","213"};

    char roots1[10][MAXDIGITS];
    for (int i=0; i<n1; i++) baseToDecimal(bases1[i], values1[i], roots1[i]);

    // Print outputs
    printf("%s\n", roots1[0]);   // first root
    printf("%s\n", roots1[1]);   // second root
    for (int i=2; i<n1; i++) printf("%s ", roots1[i]);
    printf("\n");

    // ---- Test Case 2 ----
    int n2 = 10;
    int bases2[] = {6,15,15,16,8,3,3,6,12,7};
    char values2[][MAXDIGITS] = {
        "13444211440455345511",
        "aed7015a346d635",
        "6aeeb69631c227c",
        "e1b5e05623d881f",
        "316034514573652620673",
        "2122212201122002221120200210011020220200",
        "20120221122211000100210021102001201112121",
        "20220554335330240002224253",
        "45153788322a1255483",
        "1101613130313526312514143"
    };

    char roots2[20][MAXDIGITS];
    for (int i=0; i<n2; i++) baseToDecimal(bases2[i], values2[i], roots2[i]);

    // Print outputs
    printf("%s\n", roots2[0]);
    printf("%s\n", roots2[1]);
    for (int i=2; i<n2; i++) printf("%s ", roots2[i]);
    printf("\n");

    return 0;
}
