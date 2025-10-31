/**
 *  @file main.cpp
 *  @brief Главный модуль для тестирования шифрования методом маршрутной перестановки
 *  @details Содержит функцию check для проверки работы шифрования и основную функцию main с тестовыми примерами
 */

#include <iostream>
#include <locale>
#include <codecvt>
#include "myCipher.h"
using namespace std;

/// @brief Функция для проверки работы шифрования
/// @param Text Исходный текст для проверки
/// @param key Ключ шифрования - количество столбцов
void check(const wstring& Text, const int key)
{
    try {
        wstring cipherText;
        wstring decryptedText;
        myCipher cipher(key);
        cipherText = cipher.encrypt(Text);
        decryptedText = cipher.decrypt(cipherText);
        wcout << L"key=" << key << endl;
        wcout << L"text=" << Text << endl;
        wcout << L"cipher Text=" << cipherText << endl;
        wcout << L"decrypted Text=" << decryptedText << endl;
        
        if (Text == decryptedText) {
            wcout << L"Ok\n";
        } else {
            wcout << L"Err\n";
        }
    } catch (const cipher_error& e) {
        wcerr << L"Error: " << e.what() << endl;
    }
    wcout << endl;
}

/// @brief Главная функция программы
int main(int argc, char **argv)
{
    /// @brief Локаль для поддержки русского языка
    setlocale(LC_ALL, "ru_RU.UTF-8");

    /// @brief Тестовые примеры для проверки работы шифрования
    check(L"ТЕКСТ", 3);
    check(L"ТЕСТ С ПРОБЕЛАМИ", 4);
    check(L"ПРИВЕТМИР", 2);
    check(L"ШИФР", 3);
    return 0;
}