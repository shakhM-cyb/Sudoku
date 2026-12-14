#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

// Boshlang'ich taxta: o'zgarmas (0 = bo'sh)
const int boshlangich[9][9] = {
    {5,3,0, 0,7,0, 0,0,0}, {6,0,0, 1,9,5, 0,0,0}, {0,9,8, 0,0,0, 0,6,0},
    {8,0,0, 0,6,0, 0,0,3}, {4,0,0, 8,0,3, 0,0,1}, {7,0,0, 0,2,0, 0,0,6},
    {0,6,0, 0,0,0, 2,8,0}, {0,0,0, 4,1,9, 0,0,5}, {0,0,0, 0,8,0, 0,7,9}
};

int taxta[9][9];   // o'yin davomida o'zgaradigan taxta

// Taxtani chiqarish (bo'sh katak = nuqta)
void chiz() {
    cout << "    1 2 3   4 5 6   7 8 9" << endl;
    for (int q = 0; q < 9; q++) {
        if (q % 3 == 0) cout << "  -------------------------" << endl;
        cout << q + 1 << " | ";
        for (int u = 0; u < 9; u++) {
            if (taxta[q][u] == 0) cout << ". ";
            else cout << taxta[q][u] << " ";
            if (u % 3 == 2) cout << "| ";
        }
        cout << endl;
    }
    cout << "  -------------------------" << endl;
}

// (q, u) katakka v ni qo'yish qoidaga mosmi?
bool mumkin(int q, int u, int v) {
    for (int k = 0; k < 9; k++) {
        if (taxta[q][k] == v) return false;   // qatorda bor
        if (taxta[k][u] == v) return false;   // ustunda bor
    }
    int q0 = q / 3 * 3, u0 = u / 3 * 3;       // 3x3 blok burchagi
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (taxta[q0 + i][u0 + j] == v) return false;
    return true;
}

// Hamma katak to'lganmi? (har bir yurish tekshirilgani uchun to'lgan = to'g'ri)
bool yechildi() {
    for (int q = 0; q < 9; q++)
        for (int u = 0; u < 9; u++)
            if (taxta[q][u] == 0) return false;
    return true;
}

// Bitta son o'qiydi. Kiritish tugasa false qaytaradi
bool oqi(int &son, int a, int b) {
    string satr;
    if (!getline(cin, satr)) return false;

    size_t oxiri = 0;
    try {
        son = stoi(satr, &oxiri);
    } catch (...) {
        throw runtime_error("Son kiriting!");
    }
    // sondan keyin boshqa belgi bo'lsa (masalan 5abc) ham xato
    for (size_t i = oxiri; i < satr.size(); i++)
        if (satr[i] != ' ' && satr[i] != '\r')
            throw runtime_error("Son kiriting!");

    if (son < a || son > b)
        throw runtime_error("Son " + to_string(a) + " dan " + to_string(b) + " gacha bo'lishi kerak!");
    return true;
}

// Raqam qo'yish yoki o'chirish (q, u: 0..8)
void yurish(int q, int u, int v) {
    if (boshlangich[q][u] != 0)
        throw runtime_error("Bu katak boshlang'ich raqam, o'zgartirib bo'lmaydi!");

    int eski = taxta[q][u];
    taxta[q][u] = 0;            // katakning o'zi tekshiruvga xalaqit bermasin
    if (v != 0 && !mumkin(q, u, v)) {
        taxta[q][u] = eski;     // eski qiymatni qaytaramiz
        throw runtime_error("Bu raqam Sudoku qoidasini buzadi!");
    }
    taxta[q][u] = v;
}

int main() {
    for (int q = 0; q < 9; q++)
        for (int u = 0; u < 9; u++)
            taxta[q][u] = boshlangich[q][u];

    chiz();
    while (true) {
        try {
            int q, u, v;
            cout << "Qator (1-9, 0 = chiqish):" << endl;
            if (!oqi(q, 0, 9)) break;
            if (q == 0) {
                cout << "O'yin to'xtatildi." << endl;
                break;
            }
            cout << "Ustun (1-9):" << endl;
            if (!oqi(u, 1, 9)) break;
            cout << "Qiymat (0-9, 0 = o'chirish):" << endl;
            if (!oqi(v, 0, 9)) break;

            yurish(q - 1, u - 1, v);
            chiz();

            if (yechildi()) {
                cout << "TABRIKLAYMIZ! Sudokuni yechdingiz!" << endl;
                break;
            }
        } catch (const exception &e) {
            cout << "Xato: " << e.what() << endl;
        }
    }
    return 0;
}
