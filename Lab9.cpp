#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
using namespace std;


void printMatrix(const vector<vector<int>>& matrix) {
    for (const auto& row : matrix) {
        for (int val : row) {
            cout << setw(4) << val;
        }
        cout << endl;
    }
    cout << endl;
}


void readMatricesFromFile(const string& filename, vector<vector<int>>& A, vector<vector<int>>& B, int& N) {
    ifstream infile(filename);
    if (!infile) {
        cout << "Error: Cannot open file.\n";
        return;
    }

    infile >> N;
    A.assign(N, vector<int>(N));
    B.assign(N, vector<int>(N));

    
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            infile >> A[i][j];

    
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            infile >> B[i][j];

    infile.close();

    cout << "\nMatrix A:\n";
    printMatrix(A);
    cout << "Matrix B:\n";
    printMatrix(B);
}


vector<vector<int>> addMatrices(const vector<vector<int>>& A, const vector<vector<int>>& B) {
    int N = A.size();
    vector<vector<int>> result(N, vector<int>(N));

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            result[i][j] = A[i][j] + B[i][j];

    cout << "Matrix A + B:\n";
    printMatrix(result);
    return result;
}


vector<vector<int>> multiplyMatrices(const vector<vector<int>>& A, const vector<vector<int>>& B) {
    int N = A.size();
    vector<vector<int>> result(N, vector<int>(N, 0));

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            for (int k = 0; k < N; k++)
                result[i][j] += A[i][k] * B[k][j];

    cout << "Matrix A X B:\n";
    printMatrix(result);
    return result;
}


void diagonalSums(const vector<vector<int>>& M) {
    int N = M.size();
    int mainDiag = 0, secDiag = 0;

    for (int i = 0; i < N; i++) {
        mainDiag += M[i][i];
        secDiag += M[i][N - 1 - i];
    }

    cout << "Main diagonal sum: " << mainDiag << endl;
    cout << "Secondary diagonal sum: " << secDiag << endl << endl;
}


void swapRows(vector<vector<int>>& M, int r1, int r2) {
    int N = M.size();
    if (r1 >= 0 && r1 < N && r2 >= 0 && r2 < N) {
        swap(M[r1], M[r2]);
        cout << "Matrix after swapping rows " << r1 << " and " << r2 << ":\n";
        printMatrix(M);
    } else {
        cout << "Invalid row indices.\n\n";
    }
}


void swapColumns(vector<vector<int>>& M, int c1, int c2) {
    int N = M.size();
    if (c1 >= 0 && c1 < N && c2 >= 0 && c2 < N) {
        for (int i = 0; i < N; i++)
            swap(M[i][c1], M[i][c2]);
        cout << "Matrix after swapping columns " << c1 << " and " << c2 << ":\n";
        printMatrix(M);
    } else {
        cout << "Invalid column indices.\n\n";
    }
}


void updateElement(vector<vector<int>>& M, int r, int c, int newValue) {
    int N = M.size();
    if (r >= 0 && r < N && c >= 0 && c < N) {
        M[r][c] = newValue;
        cout << "Matrix after updating element (" << r << "," << c << ") = " << newValue << ":\n";
        printMatrix(M);
    } else {
        cout << "Invalid indices.\n\n";
    }
}


void displayMenu() {
    cout << "\n Operations \n";
    cout << "1. Add two matrices\n";
    cout << "2. Multiply two matrices\n";
    cout << "3. Get diagonal sums of Matrix A\n";
    cout << "4. Swap rows in Matrix A\n";
    cout << "5. Swap columns in Matrix A\n";
    cout << "6. Update an element in Matrix A\n";
    cout << "7. Display Matrix A\n";
    cout << "8. Display Matrix B\n";
    cout << "0. Exit\n";
    cout << "\n";
    cout << "Enter your choice: ";
}


int main() {
    vector<vector<int>> A, B;
    int N;

    string filename;
    cout << "Enter the input filename: ";
    cin >> filename;

    readMatricesFromFile(filename, A, B, N);


    vector<vector<int>> A_original = A;
    vector<vector<int>> B_original = B;

    int choice;
    do {
        displayMenu();
        cin >> choice;
        cout << endl;


        vector<vector<int>> A_copy = A_original;
        vector<vector<int>> B_copy = B_original;

        switch (choice) {
            case 1:
                addMatrices(A_copy, B_copy);
                break;
            case 2:
                multiplyMatrices(A_copy, B_copy);
                break;
            case 3:
                diagonalSums(A_copy);
                break;
            case 4: {
                int r1, r2;
                cout << "Enter two row indices to swap (0 to (# of rows -1)): ";
                cin >> r1 >> r2;
                swapRows(A_copy, r1, r2);
                break;
            }
            case 5: {
                int c1, c2;
                cout << "Enter two column indices to swap ((0 to # of columns -1))): ";
                cin >> c1 >> c2;
                swapColumns(A_copy, c1, c2);
                break;
            }
            case 6: {
                int r, c, val;
                cout << "Enter row index, column index, and new value (Space separated): ";
                cin >> r >> c >> val;
                updateElement(A_copy, r, c, val);
                break;
            }
            case 7:
                cout << "Matrix A:\n";
                printMatrix(A_copy);
                break;
            case 8:
                cout << "Matrix B:\n";
                printMatrix(B_copy);
                break;
            case 0:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
