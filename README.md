# Sudoku

9x9 Sudoku o'yini: C++ konsol dasturi va brauzer uchun yangi yil varianti.

## Fayllar
- `sudoku.cpp` — konsol varianti
- `index.html` — veb-sayt varianti (klassik, 4x4, 6x6, diagonal)

## Ishga tushirish
    g++ -std=c++17 sudoku.cpp -o sudoku
    ./sudoku

Sayt uchun `index.html` faylini brauzerda oching.

## Namuna natija
    1 | 5 3 4 | . 7 . | . . . |

Qator, ustun va qiymat kiritiladi. Qatorga 0 yozilsa, o'yin to'xtaydi.

## Qoidalar
Har bir qator, ustun va 3x3 blokda 1 dan 9 gacha raqamlar takrorlanmaydi.

## Nimani o'rgandim
- 2D massivlar va ichma-ich sikllar
- Funksiyalarga ajratish
- try / catch bilan xatolarni ushlash

## Keyingi reja
C++ variantiga backtracking bilan avtomatik yechuvchi qo'shish.
