#include <iostream>
using namespace std;

void add(int **A, int **B, int **C, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
}

void subtract(int **A, int **B, int **C, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[i][j] = A[i][j] - B[i][j];
        }
    }
}

void strassen(int **A, int **B, int **C, int n) {

    // Base case
    if (n == 1) {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }

    int k = n / 2;

    // Allocate submatrices
    int **A11 = new int*[k];
    int **A12 = new int*[k];
    int **A21 = new int*[k];
    int **A22 = new int*[k];

    int **B11 = new int*[k];
    int **B12 = new int*[k];
    int **B21 = new int*[k];
    int **B22 = new int*[k];

    int **M1 = new int*[k];
    int **M2 = new int*[k];
    int **M3 = new int*[k];
    int **M4 = new int*[k];
    int **M5 = new int*[k];
    int **M6 = new int*[k];
    int **M7 = new int*[k];

    int **AResult = new int*[k];
    int **BResult = new int*[k];

    int **C11 = new int*[k];
    int **C12 = new int*[k];
    int **C21 = new int*[k];
    int **C22 = new int*[k];

    for (int i = 0; i < k; i++) {

        A11[i] = new int[k];
        A12[i] = new int[k];
        A21[i] = new int[k];
        A22[i] = new int[k];

        B11[i] = new int[k];
        B12[i] = new int[k];
        B21[i] = new int[k];
        B22[i] = new int[k];

        M1[i] = new int[k];
        M2[i] = new int[k];
        M3[i] = new int[k];
        M4[i] = new int[k];
        M5[i] = new int[k];
        M6[i] = new int[k];
        M7[i] = new int[k];

        AResult[i] = new int[k];
        BResult[i] = new int[k];

        C11[i] = new int[k];
        C12[i] = new int[k];
        C21[i] = new int[k];
        C22[i] = new int[k];
    }

    // Divide matrices into 4 parts
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {

            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + k];
            A21[i][j] = A[i + k][j];
            A22[i][j] = A[i + k][j + k];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + k];
            B21[i][j] = B[i + k][j];
            B22[i][j] = B[i + k][j + k];
        }
    }

    // M1 = (A11 + A22)(B11 + B22)
    add(A11, A22, AResult, k);
    add(B11, B22, BResult, k);
    strassen(AResult, BResult, M1, k);

    // M2 = (A21 + A22)B11
    add(A21, A22, AResult, k);
    strassen(AResult, B11, M2, k);

    // M3 = A11(B12 - B22)
    subtract(B12, B22, BResult, k);
    strassen(A11, BResult, M3, k);

    // M4 = A22(B21 - B11)
    subtract(B21, B11, BResult, k);
    strassen(A22, BResult, M4, k);

    // M5 = (A11 + A12)B22
    add(A11, A12, AResult, k);
    strassen(AResult, B22, M5, k);

    // M6 = (A21 - A11)(B11 + B12)
    subtract(A21, A11, AResult, k);
    add(B11, B12, BResult, k);
    strassen(AResult, BResult, M6, k);

    // M7 = (A12 - A22)(B21 + B22)
    subtract(A12, A22, AResult, k);
    add(B21, B22, BResult, k);
    strassen(AResult, BResult, M7, k);

    // C11 = M1 + M4 - M5 + M7
    add(M1, M4, AResult, k);
    subtract(AResult, M5, BResult, k);
    add(BResult, M7, C11, k);

    // C12 = M3 + M5
    add(M3, M5, C12, k);

    // C21 = M2 + M4
    add(M2, M4, C21, k);

    // C22 = M1 - M2 + M3 + M6
    subtract(M1, M2, AResult, k);
    add(AResult, M3, BResult, k);
    add(BResult, M6, C22, k);

    // Combine results into C
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {

            C[i][j] = C11[i][j];
            C[i][j + k] = C12[i][j];
            C[i + k][j] = C21[i][j];
            C[i + k][j + k] = C22[i][j];
        }
    }
}

int main() {

    int n;

    cout << "Enter size of matrix (power of 2): ";
    cin >> n;

    int **A = new int*[n];
    int **B = new int*[n];
    int **C = new int*[n];

    for (int i = 0; i < n; i++) {
        A[i] = new int[n];
        B[i] = new int[n];
        C[i] = new int[n];
    }

    cout << "Enter first matrix:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> A[i][j];
        }
    }

    cout << "Enter second matrix:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> B[i][j];
        }
    }

    strassen(A, B, C, n);

    cout << "\nResult Matrix:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << C[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}