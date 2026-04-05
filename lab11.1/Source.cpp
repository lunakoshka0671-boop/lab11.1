#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Перевіряє, чи є символ латинською буквою
bool isLatinLetter(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

// Формує початковий файл
void createFile(const string& filename, int count) {
    ofstream fout(filename, ios::binary);
    if (!fout) {
        cout << "Помилка відкриття файлу для запису.\n";
        return;
    }

    char ch;
    cout << "Введіть " << count << " символів:\n";
    for (int i = 0; i < count; i++) {
        cin >> ch;
        fout.write(&ch, sizeof(ch));
    }

    fout.close();
}

// Переписує з одного файлу в інший лише латинські букви
void copyLatinLetters(const string& sourceFile, const string& resultFile) {
    ifstream fin(sourceFile, ios::binary);
    ofstream fout(resultFile, ios::binary);

    if (!fin) {
        cout << "Помилка відкриття початкового файлу.\n";
        return;
    }

    if (!fout) {
        cout << "Помилка відкриття результуючого файлу.\n";
        fin.close();
        return;
    }

    char ch;
    while (fin.read(&ch, sizeof(ch))) {
        if (isLatinLetter(ch)) {
            fout.write(&ch, sizeof(ch));
        }
    }

    fin.close();
    fout.close();
}

// Виводить вміст файлу на екран
void printFile(const string& filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cout << "Помилка відкриття файлу для читання.\n";
        return;
    }

    char ch;
    cout << "Вміст файлу \"" << filename << "\": ";
    while (fin.read(&ch, sizeof(ch))) {
        cout << ch << ' ';
    }
    cout << endl;

    fin.close();
}

int main() {
    setlocale(LC_ALL, "ukr");
    string sourceFile, resultFile;
    int count;

    cout << "Введіть ім'я початкового файлу: ";
    cin >> sourceFile;

    cout << "Введіть ім'я результуючого файлу: ";
    cin >> resultFile;

    cout << "Введіть кількість символів: ";
    cin >> count;

    createFile(sourceFile, count);
    copyLatinLetters(sourceFile, resultFile);
    printFile(resultFile);

    return 0;
}