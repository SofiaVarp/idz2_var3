#include <iostream>
#include <fstream>
#include <cmath>
#include <random>
#include <conio.h>
#include <iomanip>
#include <string>
using namespace std;
const int PAGE = 7; //размер страницы

bool readDoub(double&);
bool readInt(int&);

class Matrix {
private:
    int cols;
    int rows;
    double** matrix;
    bool isFilled;
public:
    Matrix(int rows, int cols) :rows(rows), cols(cols), isFilled(false) {
        matrix = new double* [rows];
        for (int i = 0; i < rows; i++) {
            matrix[i] = new double[cols];
        }
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                matrix[i][j] = 0.0;
            }
        }
    }
    ~Matrix() {
        for (int i = 0; i < rows; i++) {
            delete[] matrix[i];
        }
        delete[] matrix;
    }

    bool filled() const {
        return isFilled;
    }

    Matrix(const Matrix& old) {
        rows = old.rows;
        cols = old.cols;
        isFilled = old.isFilled;
        matrix = new double* [rows];
        for (int i = 0; i < rows; i++) {
            matrix[i] = new double[cols];
        }
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                matrix[i][j] = old.matrix[i][j];
            }
        }
    }

    Matrix& operator=(const Matrix& old) {
        if (this == &old) {
            return *this;
        }
        for (int i = 0; i < rows; i++) {
            delete[] matrix[i];
        }
        delete[] matrix;
        rows = old.rows;
        cols = old.cols;
        isFilled = old.isFilled;
        matrix = new double* [rows];
        for (int i = 0; i < rows; i++) {
            matrix[i] = new double[cols];
        }
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                matrix[i][j] = old.matrix[i][j];
            }
        }
        return *this; 
    }

    int getCols() const {
        return cols;
    }
    int getRows() const {
        return rows;
    }

    void checkValue(int i, int j) const {
        if (i < 0 || i >= rows || j < 0 || j >= cols) {
            throw out_of_range("Matrix index out of range");
        }
    }

    double getValue(int i, int j) const {
        checkValue(i, j);
        return matrix[i][j];
    }
    void setValue(int i, int j, double value) {
        checkValue(i, j);
        matrix[i][j] = value;
        isFilled = true;
    }

    void randomFill() {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (j % 2 == 0) {
                    matrix[i][j] = rand() % 1000;
                }
                else {
                    matrix[i][j] = (rand() % 1000) * (-1);
                }
            }
        }
        isFilled = true;
    }

    void fileFill(const string& filename) {
        ifstream fin(filename, ios::binary);
        if (!fin.is_open()) {
            throw runtime_error("Can not opep file for reading");
        }
        int newrows, newcols;
        fin.read((char*)&newrows, sizeof(int)); //указатель на массив символов, в который будут записаны прочитанные данные,количество символов, которые нужно прочитать
        fin.read((char*)&newcols, sizeof(int)); //приведение к чар нужно для побаайтового чтения из бинарного файла
        if (!fin) {
            throw runtime_error("Size read error");
        }

        double** newmatrix = new double* [newrows];
        for (int i = 0; i < newrows; i++) {
            newmatrix[i] = new double[newcols];
        }
        for (int i = 0; i < newrows; i++) {
            for (int j = 0; j < newcols; j++) {
                fin.read((char*)&newmatrix[i][j], sizeof(double));
                if (!fin) {
                    for (int y = 0; y < newrows; y++) {
                        delete[] newmatrix[y];
                    }
                    delete[] newmatrix;
                    throw runtime_error("Data dismatch");
                }
            }
        }
        for (int i = 0; i < rows; i++) {
            delete[] matrix[i];
        }
        delete[] matrix;
        matrix = newmatrix;
        rows = newrows;
        cols = newcols;
        isFilled = true;
    }

    void fileSave(const string& filename) {
        ofstream fin(filename, ios::binary);
        if (!fin.is_open()) {
            throw runtime_error("Can not opep file for writing");
        }
        fin.write((char*)&rows, sizeof(rows));
        fin.write((char*)&cols, sizeof(cols));
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                fin.write((char*)&matrix[i][j], sizeof(double));
            }
        }
        if (!fin) {
            throw runtime_error("Error while writing file");
        }
    }

    double rowSum(int r) const {
        double sum = 0.0;
        for (int j = 0; j < cols; j++) {
            sum += fabs(matrix[r][j]);
        }
        return sum;
    }
   
    void insertionSort() {
        double* keys = new double[rows];
        for (int i = 0; i < rows; i++) { // считаем ключи
            keys[i] = rowSum(i);
        }
        
        for (int i = 1; i < rows; i++) {
            double* keyRow = matrix[i];
            double keyValue = keys[i];
            int j = i - 1;
            while (j >= 0 && keys[j] > keyValue) {
                matrix[j + 1] = matrix[j];
                keys[j + 1] = keys[j];
                j--;
            }
            matrix[j + 1] = keyRow;
            keys[j + 1] = keyValue;
        }
        delete[] keys;
    }

    void saveTxt(const string& filename) {
        ofstream fout(filename);
        if (!fout.is_open()) {
            throw runtime_error("File error");
        }
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                fout << matrix[i][j] << " ";
            }
            fout << endl;
        }
        if (!fout) {
            throw runtime_error("Error while writing file");
        }
            
    }
};

void printMatrix(Matrix& matrix, int nowRow, int nowCol, int viewRow, int viewCol) {
    int rows = matrix.getRows();
    int cols = matrix.getCols();
    const int w = 10;
    int endRow = min(rows, viewRow + PAGE); //сколько реально выводим
    int endCol = min(cols, viewCol + PAGE);

    cout << "| " << setw(w) << " " << " "; //шапка
    for (int j = viewCol; j < endCol; j++) {
        cout << "| " << setw(w) << ("C" + to_string(j + 1)) << " ";
    }
    cout << "|" << endl;
    
    cout << "+"<< string(w + 2, '-'); //линия
    for (int j = viewCol; j < endCol; j++) {
        cout << "+" << string(w + 2, '-');
    }
    cout << "+" << endl;

    for (int i = viewRow; i < endRow; i++) { //тело
        cout << "| " << setw(w) << ("R" + to_string(i + 1)) << " ";
        for (int j = viewCol; j < endCol; j++) {
            cout << "| ";
            if (i == nowRow && j == nowCol) {
                cout << "[" << setw(w - 2) << matrix.getValue(i, j) << "]";
            }
            else {
                cout << setw(w) << matrix.getValue(i, j);
            }
            cout << " ";
        }
        cout << "|" << endl;
        cout << "+" << string(w + 2, '-');
        for (int j = viewCol; j < endCol; j++) {
            cout << "+" << string(w + 2, '-');
        }
        cout << "+" << endl;
    }
}

void editMatrix(Matrix& matrix) {
    
    int row = 0; //курсор
    int col = 0;
    int viewRow = 0; // верхний угол
    int viewCol = 0;

    while (true) {
        system("cls");
        printMatrix(matrix, row, col, viewRow, viewCol); 

        cout << endl << "[ Arrows - movement | E - change | Q - exit | T - Select element manually ]" << endl;
        cout << "[Element: (R" << row + 1 << ", C" << col + 1 << ") | Value: ";
        cout << scientific << matrix.getValue(row, col) << endl;
        cout << defaultfloat;
        cout << " ]";
        char ch = _getch();
        if (ch == 224 || ch == 0) {
            char command = _getch();
            if (command == 72 && row > 0) { //вверх
                row--;
                if (row < viewRow) viewRow--;          
            }
            if (command == 80 && row < matrix.getRows() - 1) { //вниз
                row++;
                if (row >= viewRow + PAGE) viewRow++; 
            }
            if (command == 75 && col > 0) { //влево
                col--;
                if (col < viewCol) viewCol--;
            }
            if (command == 77 && col < matrix.getCols() - 1) { //вправо
                col++;
                if (col >= viewCol + PAGE) viewCol++;
            }
        }
        else {
            if (ch == 'q') break;
            if (ch == 'e') {
                double value;
                cout << endl << "Enter the value: ";
                if (readDoub(value)) {
                    matrix.setValue(row, col, value);
                }
                else {
                    cout << endl << "Input error";
                    cin.clear();
                    cin.ignore(10000, '\n');
                }
            }
            if (ch == 't') {
                int targetRow, targetCol;
                cout << endl << "Row (1-" << matrix.getRows() << "): ";
                if (!readInt(targetRow) || targetRow < 1 || targetRow > matrix.getRows()) {
                    cout << "Invalid row!" << endl;
                    _getch();
                    continue;
                }
                cout << "Col (1-" << matrix.getCols() << "): ";
                if (!readInt(targetCol) || targetCol < 1 || targetCol > matrix.getCols()) {
                    cout << "Invalid col!" << endl;
                    _getch();
                    continue;
                }
                targetRow--;
                targetCol--;
                row = targetRow;
                col = targetCol;

                if (targetRow >= viewRow + PAGE) {
                    viewRow = targetRow - PAGE + 1;
                }
                else if (targetRow < viewRow) {
                    viewRow = targetRow;
                }      
                if (targetCol >= viewCol + PAGE) {
                    viewCol = targetCol - PAGE + 1;
                }
                else if (targetCol < viewCol) {
                    viewCol = targetCol;
                } 
            }
        }
    }
}

bool endSave(Matrix* matrix) {
    if (matrix == nullptr) {
        return true;
    }
    cout << "If you want to save current matrix - write 'y'" << endl;
    char choice;
    cin >> choice;
    if (choice == 'y') {
        string filename;
        cout << "Enter filename: ";
        cin >> filename;

        try {
            matrix->fileSave(filename);
            cout << "Saved" << endl;
        }
        catch (exception& e) { //exception& класс всех ошибок
            cout << e.what() << endl;
            return false;
        }
    }
    return true;
}

void saveToHistory(Matrix**& history, int& histCount, Matrix* current) {
    Matrix** temp = new Matrix*[histCount + 1];
    for (int i = 0; i < histCount; i++) {
        temp[i] = history[i];
    }
    temp[histCount] = new Matrix(*current);
    delete[] history;
    history = temp;
    histCount++;
}

void maybeSave(Matrix**& history, int& histCount, Matrix* current) {
    if (!current) return; 
    char choice;
    cout << "Save current matrix to history? Write 'y' if yes : ";
    cin >> choice;
    if (choice == 'y') {
        saveToHistory(history, histCount, current);
        cout << "Saved" << endl;
    }
}

void printMenu() {
    cout << "|----------MENU----------|" << endl;
    cout << "|" << "1. Create a matrix      " << "|" << endl;
    cout << "|" << "2. Fill from binary file" << "|" << endl;
    cout << "|" << "3. Fill random          " << "|" << endl;
    cout << "|" << "4. Sorting              " << "|" << endl;
    cout << "|" << "5. Editor               " << "|" << endl;
    cout << "|" << "6. Save as a binary file" << "|" << endl;
    cout << "|" << "7. Save as a txt file   " << "|" << endl;
    cout << "|" << "8. Work with history    " << "|" << endl;
    cout << "|" << "9. Exit                 " << "|" << endl;
    cout << "|------------------------|" << endl;
}

int main()
{
    Matrix** history = nullptr;
    int histCount = 0;
    Matrix* matrix = nullptr;
    int choice;
    bool work = true;
    bool pause = false;
    while (work) {
        if (pause) {
            cout <<endl<< "Press any key to continue" << endl;
            _getch();
            pause = false;
        }
        system("cls");
        printMenu();
        while (!readInt(choice)) {
            cout << "Incorrect input.Enter a number: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }
        switch (choice) {
        case 1: { // создать матрицу
            if (!endSave(matrix)) {
                pause = true;
                break;
            }
            delete matrix;
            int r, c;
            cout << "Rows: ";
            if (!readInt(r) || r <= 0||r>150) {
                cout << "Invalid size!" << endl;
                pause = true;
                break;
            }
            cout << "Cols: ";
            if (!readInt(c) || c <= 0||c>150) {
                cout << "Invalid size!" << endl;
                pause = true;
                break;
            }
            matrix = new Matrix(r, c);
            cout << "Matrix created!" << endl;
            pause = true;
            break;
        }

        case 2: { // загрузить из файла
            if (!endSave(matrix)) break;
            delete matrix;
            matrix = new Matrix(1, 1); //костыль чтобы можно было вызвать функцию
            string filename;
            cout << "Filename: ";
            cin >> filename;
            try {
                matrix->fileFill(filename);
            }
            catch (exception& e) {
                cout << e.what() << endl;
                pause = true;
                delete matrix;
                matrix = nullptr;
            }
            cout << "Matrix filled" << endl;
            pause = true;
            break;
        }

        case 3: { // рандомное заполнение
            if (!matrix) {
                cout << "Create matrix first!"<<endl;
                pause = true;
                break;
            }
            matrix->randomFill();
            cout << "Matrix filled" << endl;
            pause = true;
            break;
        }

        case 4: { //сортировка
            if(!matrix) {
                cout << "Create matrix first!"<<endl;
                pause = true;
                break;
            }
            if (!matrix->filled()) {
                cout << "Matrix is empty!" << endl;
                pause = true;
                break;
            }
            maybeSave(history, histCount, matrix);
            matrix->insertionSort();
            cout << "Sorted!"<<endl;
            pause = true;
            break;
        }

        case 5: { // редактор
            if (!matrix) {
                cout << "Create matrix first!" << endl;
                pause = true;
                break;
            }
            editMatrix(*matrix);
            break;
        }

        case 6: { //сохранить как бинарный файл
            if (!matrix) {
                cout << "Nothing to save!"<<endl;
                pause = true;
                break;
            }
            maybeSave(history, histCount, matrix);
            string filename;
            cout << "Filename: ";
            cin >> filename;
            try {
                matrix->fileSave(filename);
            }
            catch (exception& e) {
                cout << e.what() << endl;
            }
            cout << "Saved";
            pause = true;
            break;
        }

        case 7: { //сохранить как текстовый файл
            if (!matrix) {
                cout << "Nothing to save!"<<endl;
                pause = true;
                break;
            }
            maybeSave(history, histCount, matrix);
            string filename;
            cout << "Filename: ";
            cin >> filename;
            try {
                matrix->saveTxt(filename);
            }
            catch (exception& e) {
                cout << e.what() << endl;
            }
            cout << "Saved";
            pause = true;
            break;
        }
        case 8: {
            maybeSave(history, histCount, matrix);
            if (histCount == 0) {
                cout << "History is empty!" << endl;
                pause = true;
                break;
            }
            
            cout << "Saved matrices:";
            for (int i = 0; i < histCount; i++) {
                cout << i + 1 << endl;
            }
            cout << "If you want to exchange you matrix - write 'y':";
            char c;
            cin >> c;
            if (c == 'y') {
                int choice;
                cout << "Choose number: ";
                if (!readInt(choice) || choice < 1 || choice > histCount) {
                    cout << "Wrong choice" << endl;
                    pause = true;
                    break;
                }
                delete matrix;
                matrix = new Matrix(*history[choice - 1]);
                cout << "Loaded!" << endl;
            }
            pause = true;
            break;
        }

        case 9: { //выход 
            maybeSave(history, histCount, matrix);
            if (!endSave(matrix)) break;
            delete matrix;
            return 0;
        }
        default: {
            cout << "There is no such item" << endl;
            pause = true;
            break;
        }
        }
    }
}

bool readDoub(double& value) {
    cin >> value;
    if (!cin || cin.peek() != '\n') {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }
    cin.ignore();
    return true;
}

bool readInt(int& value) {
    cin >> value;
    if (!cin || cin.peek() != '\n') {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }
    cin.ignore();
    return true;
}
