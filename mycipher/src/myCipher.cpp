/** @file myCipher.cpp
 *  @brief Реализация методов класса myCipher для шифрования методом маршрутной перестановки
 */

#include "myCipher.h"
#include <vector>
#include <iostream>
#include <locale>
#include <codecvt>

/// @brief Конструктор класса myCipher
/// @param k - количество столбцов
myCipher::myCipher(const int k) {
    if (k <= 0) {
        throw cipher_error("Invalid key");
    }
    std::locale::global(std::locale("ru_RU.UTF-8"));
    key = k;
}

/// @brief Проверяет валидность ключа
/// @param k Ключ для проверки
/// @return true Если ключ валиден
bool myCipher::isValidKey(int k) {
    return k > 0;
}

/// @brief Проверяет валидность открытого текста
/// @param s Текст для проверки
/// @return true Если текст валиден
bool myCipher::isValidText(const std::wstring& s) {
    if (s.empty()) {
        throw cipher_error("Empty text");
    }
    for (auto c : s) {
        if (!iswalpha(c) && c != L' ') {
            throw cipher_error("Invalid text");
        }
    }
    return true;
}

/// @brief Проверяет валидность зашифрованного текста
/// @param s Зашифрованный текст для проверки
/// @return true Если текст валиден
bool myCipher::isValidCipherText(const std::wstring& s) {
    if (s.empty()) {
        throw cipher_error("Empty text");
    }
    for (auto c : s) {
        if (!iswalpha(c) && c != L' ') {
            throw cipher_error("Invalid text");
        }
        if (iswlower(c)) {
            throw cipher_error("Invalid Text");
        }
    }
    return true;
}

/// @brief Проверяет валидный открытый текст
/// @param s Текст для проверки
/// @return Валидный открытый текст
std::wstring myCipher::validOpenText(const std::wstring& s) {
    isValidText(s);
    return s;
}

/// @brief Проверяет валидный зашифрованный текст
/// @param s Зашифрованный текст для проверки
/// @return Валидный зашифрованный текст
std::wstring myCipher::validCipherText(const std::wstring& s) {
    isValidCipherText(s);
    return s;
}

/// @brief Зашифровывает открытый текст методом маршрутной перестановки
/// @param open_text Текст для зашифрования
/// @return Зашифрованная строка
std::wstring myCipher::encrypt(const std::wstring& open_text) {
    isValidText(open_text);
    std::wstring upper_text = open_text;
    for (auto& c : upper_text) {
        if (iswlower(c))
            c = towupper(c);
    }
    int len = open_text.length();
    int rows = (len + key - 1) / key;
    std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(key, L' '));
    int count = 0;
    for (int i = 0;i < rows; i++) {
        for (int j = 0; j < key; j++) {
            if (count < len) {
                table[i][j] = open_text[count++];
            }
        }
    }
    std::wstring cipher_text;
    for (int j = key - 1; j >= 0; j--) {
        for (int i = 0; i < rows; i++) {
            cipher_text += table[i][j];
        }
    }
    return cipher_text;
}

/// @brief Расшифровывает текст методом маршрутной перестановки
/// @param cipher_text Зашифрованный текст для расшифрования
/// @return Расшифрованная строка
std::wstring myCipher::decrypt(const std::wstring& cipher_text) {
    isValidCipherText(cipher_text);
    int len = cipher_text.length();
    int rows = len / key;
    std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(key, L' '));
    int count = 0;
    for (int j = key - 1; j >= 0; j--) {
        for (int i = 0; i < rows; i++) {
            table[i][j] = cipher_text[count++];
        }
    }
    std::wstring open_text;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < key; j++) {
                open_text += table[i][j];
        }
    }

    // Удаление добавленных символов-заполнителей
    open_text = open_text.substr(0, open_text.find_last_not_of(L' ') + 1);
    return open_text;
}