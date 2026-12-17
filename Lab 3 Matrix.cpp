#include <iostream>
#include <iomanip>
#include <Windows.h>
using namespace std;

struct Node {
    int row, col;
    double value;
    Node* right;
    Node* down;

    Node(int r, int c, double v) {
        row = r;
        col = c;
        value = v;
        right = nullptr;
        down = nullptr;
    }
};

class SparseMatrix {
    int rows, cols;
    Node** rowHeads;
    Node** colHeads;

public:
    SparseMatrix(int n, int m) {
        rows = n;
        cols = m;
        rowHeads = new Node * [rows];
        colHeads = new Node * [cols];
        for (int i = 0; i < rows; i++) rowHeads[i] = nullptr;
        for (int j = 0; j < cols; j++) colHeads[j] = nullptr;
    }

    ~SparseMatrix() {
        for (int i = 0; i < rows; i++) {
            Node* current = rowHeads[i];
            while (current) {
                Node* temp = current;
                current = current->right;
                delete temp;
            }
        }
        delete[] rowHeads;
        delete[] colHeads;
    }

    SparseMatrix(const SparseMatrix& other) {
        rows = other.rows;
        cols = other.cols;
        rowHeads = new Node * [rows];
        colHeads = new Node * [cols];
        for (int i = 0; i < rows; i++) rowHeads[i] = nullptr;
        for (int j = 0; j < cols; j++) colHeads[j] = nullptr;

        for (int i = 0; i < other.rows; i++) {
            Node* curr = other.rowHeads[i];
            while (curr) {
                insert(i, curr->col, curr->value);
                curr = curr->right;
            }
        }
    }

    SparseMatrix& operator=(const SparseMatrix& other) {
        if (this == &other) return *this;

        for (int i = 0; i < rows; i++) {
            Node* current = rowHeads[i];
            while (current) {
                Node* temp = current;
                current = current->right;
                delete temp;
            }
        }
        delete[] rowHeads;
        delete[] colHeads;

        rows = other.rows;
        cols = other.cols;
        rowHeads = new Node * [rows];
        colHeads = new Node * [cols];
        for (int i = 0; i < rows; i++) rowHeads[i] = nullptr;
        for (int j = 0; j < cols; j++) colHeads[j] = nullptr;

        for (int i = 0; i < other.rows; i++) {
            Node* curr = other.rowHeads[i];
            while (curr) {
                insert(i, curr->col, curr->value);
                curr = curr->right;
            }
        }
        return *this;
    }

    int getRows() const { return rows; }
    int getCols() const { return cols; }

    void insert(int r, int c, double v) {
        if (v == 0) return;

        Node* newNode = new Node(r, c, v);

        if (!rowHeads[r] || rowHeads[r]->col > c) {
            newNode->right = rowHeads[r];
            rowHeads[r] = newNode;
        }
        else {
            Node* current = rowHeads[r];
            while (current->right && current->right->col < c)
                current = current->right;
            newNode->right = current->right;
            current->right = newNode;
        }

        if (!colHeads[c] || colHeads[c]->row > r) {
            newNode->down = colHeads[c];
            colHeads[c] = newNode;
        }
        else {
            Node* current = colHeads[c];
            while (current->down && current->down->row < r)
                current = current->down;
            newNode->down = current->down;
            current->down = newNode;
        }
    }

    void display() const {
        cout << "\nМатриця:\n";
        for (int i = 0; i < rows; i++) {
            Node* current = rowHeads[i];
            for (int j = 0; j < cols; j++) {
                if (current && current->col == j) {
                    cout << setw(6) << current->value;
                    current = current->right;
                }
                else {
                    cout << setw(6) << 0;
                }
            }
            cout << endl;
        }
    }

    void multiplyByNumber(double k) {
        for (int i = 0; i < rows; i++) {
            Node* current = rowHeads[i];
            while (current) {
                current->value *= k;
                current = current->right;
            }
        }
    }

    SparseMatrix transpose() const {
        SparseMatrix t(cols, rows);
        for (int i = 0; i < rows; i++) {
            Node* current = rowHeads[i];
            while (current) {
                t.insert(current->col, current->row, current->value);
                current = current->right;
            }
        }
        return t;
    }

    SparseMatrix add(const SparseMatrix& other) const {
        int resultRows = max(rows, other.rows);  
        int resultCols = max(cols, other.cols);   
        SparseMatrix result(resultRows, resultCols);

        for (int i = 0; i < resultRows; i++) {
            Node* a = (i < rows) ? rowHeads[i] : nullptr;
            Node* b = (i < other.rows) ? other.rowHeads[i] : nullptr;

            while (a || b) {
                if (b == nullptr || (a && a->col < b->col)) {
                    result.insert(i, a->col, a->value);
                    a = a->right;
                }
                else if (a == nullptr || (b && b->col < a->col)) {
                    result.insert(i, b->col, b->value);
                    b = b->right;
                }
                else {
                    double sum = a->value + b->value;
                    if (sum != 0) result.insert(i, a->col, sum);
                    a = a->right;
                    b = b->right;
                }
            }
        }
        return result;
    }
};

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    int n, m;
    cout << "Введіть кількість рядків: ";
    cin >> n;
    cout << "Введіть кількість стовпців: ";
    cin >> m;

    SparseMatrix matrix(n, m);

    int choice;
    do {
        cout << "\n====== МЕНЮ ======\n";
        cout << "1. Додати елемент у матрицю\n";
        cout << "2. Вивести матрицю\n";
        cout << "3. Помножити матрицю на число\n";
        cout << "4. Транспонувати матрицю\n";
        cout << "5. Додати іншу матрицю\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            int r, c;
            double v;
            cout << "Введіть рядок, стовпець та значення: ";
            cin >> r >> c >> v;
            if (r >= 0 && r < matrix.getRows() && c >= 0 && c < matrix.getCols())
                matrix.insert(r, c, v);
            else
                cout << "Невірні індекси!\n";
            break;
        }
        case 2:
            matrix.display();
            break;
        case 3: {
            double k;
            cout << "Введіть число: ";
            cin >> k;
            matrix.multiplyByNumber(k);
            cout << "Матрицю успішно помножено на " << k << endl;
            break;
        }
        case 4: {
            matrix = matrix.transpose();
            cout << "Матриця транспонована!\n";
            matrix.display();
            break;
        }
        case 5: {
            cout << "\n=== Перша матриця ===\n";
            cout << "Розмір: " << matrix.getRows() << "x" << matrix.getCols() << "\n";
            matrix.display();

            int n2, m2;
            cout << "\n=== Друга матриця ===\n";
            cout << "Введіть кількість рядків: ";
            cin >> n2;
            cout << "Введіть кількість стовпців: ";
            cin >> m2;

            SparseMatrix matrix2(n2, m2);

            int elements2;
            cout << "Скільки ненульових елементів додати до другої матриці? ";
            cin >> elements2;

            cout << "\nВведіть " << elements2 << " елементів для другої матриці:\n";
            for (int i = 0; i < elements2; i++) {
                int r, c; double v;
                while (true) {
                    cout << "Елемент " << i + 1 << " (рядок, стовпець, значення): ";
                    cin >> r >> c >> v;
                    if (r >= 0 && r < n2 && c >= 0 && c < m2) {
                        matrix2.insert(r, c, v);
                        break;
                    }
                    cout << "Індекси поза межами другої матриці (" << n2 << "x" << m2 << ")! Спробуйте ще раз.\n";
                }
            }

            matrix = matrix.add(matrix2);

            cout << "\n=== Результат додавання ===\n";
            matrix.display();
            break;
        }
        case 0:
            cout << "Вихід з програми.\n";
            break;
        default:
            cout << "Невірний вибір!\n";
        }
    } while (choice != 0);

    return 0;
}