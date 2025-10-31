/**
 *  @file main.cpp
 *  @brief Главный модуль для тестирования шифрования методом Гронсвельда
 *  @details Содержит функцию check для проверки работы шифрования и основную функцию main с тестовыми примерами
 */

#include <iostream>
#include <locale>
#include <codecvt>
#include "modAlphaCipher.h"
using namespace std;

/// @brief Функция для проверки работы шифрования
/// @param Text Исходный текст для проверки
/// @param key Ключ шифрования
void check(const wstring& Text, const wstring& key)
{
    try {
        wstring cipherText;
        wstring decryptedText;
        modAlphaCipher cipher(key);
        cipherText = cipher.encrypt(Text);
        decryptedText = cipher.decrypt(cipherText);
        wstring validText = cipher.validOpenText(Text);
        wcout << L"key=" << key << endl;
        wcout << L"text=" << Text << endl;
        wcout << L"valid Text=" << validText << endl;
        wcout << L"cipher Text=" << cipherText << endl;
        wcout << L"decrypted Text=" << decryptedText << endl;
        if (validText == decryptedText) {
            wcout << L"Ok\n";
        } else {
            wcout << L"Err\n";
        }
    } catch (const cipher_error& e) {
        wcerr << L"Error: " << e.what() << endl;
    }
}

/// @brief Главная функция программы
int main(int argc, char **argv)
{
    /// @brief Локаль для поддержки русского языка
    setlocale(LC_ALL, "ru_RU.UTF-8");

    /// @brief Тестовые примеры для проверки работы шифрования
    check(L"ТЕКСТДЛЯПРОВЕРКИ", L"КОД");
    check(L"ШИФРОВАНИЕ", L"СЕКРЕТ");
    check(L"ПРИВЕТ", L"КЛЮЧ");
    check(L"Текст с пробелами", L"КЛЮЧ");

    return 0;
}