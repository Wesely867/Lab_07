#include <fstream>
#include <iostream>
#include <string>
#include <array>

using namespace std;

const int SIZE = 4; // Global variable for matrix size




class Matrix {
private:
int data[SIZE][SIZE]; // 2D array for matrix data (using int for simplicity)

public:

Matrix(int arr[SIZE][SIZE]) {
    for (int i=0; i<SIZE; i++){
        for (int j=0; j<SIZE; j++){
            data[i][j] = arr[i][j];
        }
    }
}

Matrix() {
    for (int i=0; i<SIZE; i++){
        for (int j=0; j<SIZE; j++){
            data[i][j] = 0;
        }
    }
}

// 1. Read values from file into a matrix
Matrix(string filename){

    //Opening the file using ifstream
    ifstream file(filename);

    //confirm the file is opening
    if (!file.is_open()){
        //print error message and return
        cerr << "Failed to open file:" << filename << endl;
        return;
    }

    for (int i = 0; i < SIZE; i++) {
        for (int j=0; j<SIZE; j++){
            file >> data[i][j];
        }
    }

    file.close();

    return;
};


// 2. Display a matrix
void display() const {
    for (int i=0; i<SIZE; i++){ //row
        for (int j=0; j<SIZE; j++){ //column in row
            printf("%6d", data[i][j]);
        }
        printf("\n");
    }
    printf("\n");
    return;
};

// 3. Add two matrices (operator overloading for +)
Matrix operator+(const Matrix &other) const {
    int new_mat_data[SIZE][SIZE];
    for (int i=0; i<SIZE; i++){
        for (int j=0; j<SIZE; j++){
            new_mat_data[i][j] = data[i][j] + other.data[i][j];
        }
    }
    Matrix new_mat(new_mat_data);
    return new_mat;
};

// 4. Multiply two matrices (operator overloading for *)
Matrix operator*(const Matrix &other) const{
    int new_mat_data[SIZE][SIZE];
    int sum;
    for (int i=0; i<SIZE; i++){
        for (int j=0; j<SIZE; j++){
            sum = 0;
            for(int n=0; n<SIZE; n++){
                sum += data[i][n] * other.data[n][j];
            }
            new_mat_data[i][j] = sum;
        }
    }
    Matrix new_mat(new_mat_data);
    return new_mat;
};

// 5. Compute the sum of matrix diagonal elements
int sumOfDiagonals() const {
    int sum = 0;
    for (int i=0; i<SIZE; i++){
        sum += data[i][i];
    }
    return sum;
};

// 6. Swap matrix rows
void swapRows(int row1, int row2){
    int row1_data[SIZE];
    for (int j=0; j<SIZE; j++){
        row1_data[j] = data[row1][j];
    }

    int row2_data[SIZE];
    for (int j=0; j<SIZE; j++){
        row2_data[j] = data[row2][j];
    }

    for (int j=0; j<SIZE; j++){
        data[row1][j] = row2_data[j];
        data[row2][j] = row1_data[j];
    }

    return;
};


};





int main() {

string file_name1 = "matrix-data.txt";
string file_name2 = "matrix-data2.txt";


//Matrix 1 Creation
Matrix mat1(file_name1);
//mat1.readFromFile(file_name, 1);

//Display Matrix
cout << "Matrix 1:" << endl;
mat1.display();


//Matrix 2 Creation
Matrix mat2(file_name2);
//mat2.readFromFile(file_name, 2);

//Display Matrix
cout << "Matrix 2:" << endl;
mat2.display();


//Sum
Matrix sum = mat1 + mat2;
cout << "Sum of matrices:" << endl;
sum.display();

//Product
Matrix product = mat1 * mat2;
cout << "Product of matrices:" << endl;
product.display();

//Sum of Diagonals
cout << "Sum of diagonals of Matrix 1: " << mat1.sumOfDiagonals() << endl;
printf("\n");

//Row swap
mat1.swapRows(0, 2);
cout << "Matrix 1 after swapping rows:" << endl;
mat1.display();


return 0;
}