#include <iostream>
using namespace std;

//dlina str
int myStrlen(const char* str) {
    int length = 0;
    while (str[length] != '\0') {
        length++;
    }
    return length;
}

//copy str
void myStrcpy(char* dest, const char* src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

//porivnana
int myStrcmp(const char* str1, const char* str2) {
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] != str2[i]) {
            return str1[i] - str2[i];
        }
        i++;
    }
    return str1[i] - str2[i];
}

//+stolbik
void addColumn(int**& matrix, int rows, int& cols, int position) {
    //novaa matrica
    int** newMatrix = new int* [rows];
    for (int i = 0; i < rows; i++) {
        newMatrix[i] = new int[cols + 1];
    }

    //informacia dla matrica
    for (int i = 0; i < rows; i++) {
        for (int j = 0, k = 0; j < cols + 1; j++) {
            if (j == position) {
                newMatrix[i][j] = 0; //novi stolvik
            }
            else {
                newMatrix[i][j] = matrix[i][k];
                k++;
            }
        }
    }

    //dezentegracia matrici
    for (int i = 0; i < rows; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;

    //nova matrica
    matrix = newMatrix;
    cols++;
}

// dezantegracia stolbika
void removeColumn(int**& matrix, int rows, int& cols, int position) {
    if (cols <= 1) {
        cout << "you cant delet column" << endl;
        return;
    }

    //novoa matrica
    int** newMatrix = new int* [rows];
    for (int i = 0; i < rows; i++) {
        newMatrix[i] = new int[cols - 1];
    }

    //informacia dla matrici
    for (int i = 0; i < rows; i++) {
        for (int j = 0, k = 0; j < cols; j++) {
            if (j != position) {
                newMatrix[i][k] = matrix[i][j];
                k++;
            }
        }
    }

    //dezentegracia matrici
    for (int i = 0; i < rows; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;

    //nova matrica
    matrix = newMatrix;
    cols--;
}


// cikl peremeshenia
void shiftRows(int** matrix, int rows, int cols, int shifts, char direction) {
    shifts = shifts % rows;

    if (direction == 'u' || direction == 'U') {
        // podnemaem verh
        for (int s = 0; s < shifts; s++) {
            int* temp = matrix[0];
            for (int i = 0; i < rows - 1; i++) {
                matrix[i] = matrix[i + 1];
            }
            matrix[rows - 1] = temp;
        }
    }
    else {
        //opyskaem
        for (int s = 0; s < shifts; s++) {
            int* temp = matrix[rows - 1];
            for (int i = rows - 1; i > 0; i--) {
                matrix[i] = matrix[i - 1];
            }
            matrix[0] = temp;
        }
    }
}

// peremeshenie stolbicav
void shiftColumns(int** matrix, int rows, int cols, int shifts, char direction) {
    shifts = shifts % cols;

    if (direction == 'l' || direction == 'L') {
        //pravo
        for (int s = 0; s < shifts; s++) {
            for (int i = 0; i < rows; i++) {
                int temp = matrix[i][0];
                for (int j = 0; j < cols - 1; j++) {
                    matrix[i][j] = matrix[i][j + 1];
                }
                matrix[i][cols - 1] = temp;
            }
        }
    }
    else {
        //levo
        for (int s = 0; s < shifts; s++) {
            for (int i = 0; i < rows; i++) {
                int temp = matrix[i][cols - 1];
                for (int j = cols - 1; j > 0; j--) {
                    matrix[i][j] = matrix[i][j - 1];
                }
                matrix[i][0] = temp;
            }
        }
    }
}


//Транспонування
void transposeMatrix(int**& matrix, int& rows, int& cols) {
    //novoa Транспонування
    int** transposed = new int* [cols];
    for (int i = 0; i < cols; i++) {
        transposed[i] = new int[rows];
    }

    //informacia Транспонування
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            transposed[j][i] = matrix[i][j];
        }
    }

    //delet matrica
    for (int i = 0; i < rows; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;

    //prisvaevaem matricy
    matrix = transposed;
    int temp = rows;
    rows = cols;
    cols = temp;
}



//kniga telefona
void createPhoneBook(char**& phoneBook, int size) {
    phoneBook = new char* [2];
    phoneBook[0] = new char[size * 50]; //name
    phoneBook[1] = new char[size * 15]; //phone

    //inicializasion de 0
    for (int i = 0; i < size * 50; i++) phoneBook[0][i] = '\0';
    for (int i = 0; i < size * 15; i++) phoneBook[1][i] = '\0';
}

void addContact(char** phoneBook, int index) {
    char name[50];
    char phone[15];

    cout << "Введіть ім'я: ";
    cin.ignore();
    cin.getline(name, 50);

    cout << "Введіть телефон: ";
    cin.getline(phone, 15);

    //copy for book-phone
    myStrcpy(&phoneBook[0][index * 50], name);
    myStrcpy(&phoneBook[1][index * 15], phone);
}

void searchByName(char** phoneBook, int size, const char* name) {
    cout << "Пошук за ім'ям '" << name << "':" << endl;
    bool found = false;

    for (int i = 0; i < size; i++) {
        if (myStrcmp(&phoneBook[0][i * 50], name) == 0) {
            cout << "Знайдено: " << &phoneBook[0][i * 50]
                << " - " << &phoneBook[1][i * 15] << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "Не знайдено!" << endl;
    }
}

void searchByPhone(char** phoneBook, int size, const char* phone) {
    cout << "Пошук за телефоном '" << phone << "':" << endl;
    bool found = false;

    for (int i = 0; i < size; i++) {
        if (myStrcmp(&phoneBook[1][i * 15], phone) == 0) {
            cout << "Знайдено: " << &phoneBook[0][i * 50]
                << " - " << &phoneBook[1][i * 15] << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "Не знайдено!" << endl;
    }
}

void deletePhoneBook(char**& phoneBook) {
    if (phoneBook != nullptr) {
        delete[] phoneBook[0];
        delete[] phoneBook[1];
        delete[] phoneBook;
        phoneBook = nullptr;
    }
}


//surname
void sortSurnames(char surnames[][50], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (myStrcmp(surnames[j], surnames[j + 1]) > 0) {
                //menaem surname
                char temp[50];
                myStrcpy(temp, surnames[j]);
                myStrcpy(surnames[j], surnames[j + 1]);
                myStrcpy(surnames[j + 1], temp);
            }
        }
    }
}
//---------------------------------------------------------------
//print matrica
void printMatrix(int** matrix, int rows, int cols) {
    cout << "Матриця " << rows << "x" << cols << ":" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
    cout << endl;
}

//stvorena matreci
void createMatrix(int**& matrix, int rows, int cols) {
    matrix = new int* [rows];
    for (int i = 0; i < rows; i++) {
        matrix[i] = new int[cols];
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = i * cols + j + 1;
        }
    }
}

//print matrici
void deleteMatrix(int**& matrix, int rows) {
    if (matrix != nullptr) {
        for (int i = 0; i < rows; i++) {
            delete[] matrix[i];
        }
        delete[] matrix;
        matrix = nullptr;
    }
}
//---------------------------------------------------------------------------

int main() {
    cout << "=== ДЕМОНСТРАЦІЯ РОБОТИ З МАТРИЦЯМИ ===" << endl;

    // Тестування завдань 1-4
    int rows = 3, cols = 4;
    int** matrix = nullptr;

    createMatrix(matrix, rows, cols);
    cout << "Початкова матриця:" << endl;
    printMatrix(matrix, rows, cols);

    // Додавання стовпчика
    addColumn(matrix, rows, cols, 2);
    cout << "Після додавання стовпчика:" << endl;
    printMatrix(matrix, rows, cols);

    // Видалення стовпчика
    removeColumn(matrix, rows, cols, 1);
    cout << "Після видалення стовпчика:" << endl;
    printMatrix(matrix, rows, cols);

    // Зсув
    shiftRows(matrix, rows, cols, 1, 'd');
    cout << "Після зсуву рядків:" << endl;
    printMatrix(matrix, rows, cols);

    shiftColumns(matrix, rows, cols, 1, 'r');
    cout << "Після зсуву стовпчиків:" << endl;
    printMatrix(matrix, rows, cols);

    // Транспонування
    transposeMatrix(matrix, rows, cols);
    cout << "Транспонована матриця:" << endl;
    printMatrix(matrix, rows, cols);

    // Телефонна книга
    cout << "\n=== ТЕЛЕФОННА КНИГА ===" << endl;
    int bookSize = 2;
    char** phoneBook = nullptr;

    createPhoneBook(phoneBook, bookSize);

    // Додавання контактів
    for (int i = 0; i < bookSize; i++) {
        cout << "Контакт " << i + 1 << ":" << endl;
        addContact(phoneBook, i);
    }

    // Пошук
    searchByName(phoneBook, bookSize, "Test");
    searchByPhone(phoneBook, bookSize, "123");

    // Сортування прізвищ
    cout << "\n=== СОРТУВАННЯ ПРІЗВИЩ ===" << endl;
    char surnames[5][50];

    cout << "Введіть 5 прізвищ:" << endl;
    for (int i = 0; i < 5; i++) {
        cout << "Прізвище " << i + 1 << ": ";
        cin >> surnames[i];
    }

    sortSurnames(surnames, 5);

    cout << "\nВідсортовані прізвища:" << endl;
    for (int i = 0; i < 5; i++) {
        cout << i + 1 << ". " << surnames[i] << endl;
    }

    // Очищення пам'яті
    deleteMatrix(matrix, rows);
    deletePhoneBook(phoneBook);

    return 0;
}