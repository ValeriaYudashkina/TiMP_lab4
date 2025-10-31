/** @file modAlphaCipher.cpp
 *  @brief Реализация методов класса modAlphaCipher для шифрования методом Гронсвельда
 */

#include "modAlphaCipher.h"
#include <iostream>
#include <locale>
#include <codecvt>
#include <algorithm>

/// @brief Конструктор класса modAlphaCipher
/// @param skey Ключ шифрования в виде строки
modAlphaCipher::modAlphaCipher(const std::wstring& skey)
{
    std::locale::global(std::locale("ru_RU.UTF-8"));
    for (unsigned i=0; i < numAlpha.size(); i++) {
        alphaNum[numAlpha[i]]=i;
    }
    key = convert(getValidKey(skey));
}

/// @brief Метод зашифрования текста
/// @param open_text Открытый текст для зашифрования
/// @return Зашифрованная строка
std::wstring modAlphaCipher::encrypt(const std::wstring& open_text)
{
    std::vector<int> work = convert(getValidOpenText(open_text));
    for (unsigned i=0; i < work.size(); i++) {
        work[i] = (work[i] + key[i % key.size()]) % alphaNum.size();
    }
    return convert(work);
}

/// @brief Метод расшифрования текста
/// @param cipher_text Зашифрованный текст для расшифрования
/// @return Расшифрованная строка
std::wstring modAlphaCipher::decrypt(const std::wstring& cipher_text)
{
    std::vector<int> work = convert(getValidCipherText(cipher_text));
    for (unsigned i=0; i < work.size(); i++) {
        work[i] = (work[i] + alphaNum.size() - key[i % key.size()]) % alphaNum.size();
    }
    return convert(work);
}

/// @brief Преобразует строку в вектор чисел
/// @param s Входная строка для преобразования
/// @return Вектор целых чисел
inline std::vector<int> modAlphaCipher::convert(const std::wstring& s)
{
    std::vector<int> result;
    for(auto c : s) {
        result.push_back(alphaNum[c]);
    }
    return result;
}

/// @brief Преобразует вектор чисел в строку
/// @param v Вектор целых чисел для преобразования
/// @return Строка-результат
inline std::wstring modAlphaCipher::convert(const std::vector<int>& v)
{
    std::wstring result;
    for(auto i:v) {
        result.push_back(numAlpha[i]);
    }
    return result;
}

/// @brief Проверяет и форматирует ключ
/// @param s Ключ для проверки
/// @return Валидный ключ в верхнем регистре
inline std::wstring modAlphaCipher::getValidKey(const std::wstring& s)
{
    if (s.empty()) {
        throw cipher_error("Empty key");
    }
    std::wstring tmp(s);
    for (auto& c : tmp) {
        if (!iswalpha(c)) {
            throw cipher_error("Invalid key ");
        }
        if (iswlower(c)) {
            c = towupper(c);
        }
    }
    return tmp;
}

/// @brief Проверяет и форматирует открытый текст
/// @param s Открытый текст для проверки
/// @return Отформатированный текст
inline std::wstring modAlphaCipher::getValidOpenText(const std::wstring& s)
{
    std::wstring tmp;
    for (auto c : s) {
        if (iswalpha(c)) {
            if (iswlower(c)) {
                tmp.push_back(towupper(c));
            } else {
                tmp.push_back(c);
            }
        }
    }
    if (tmp.empty()) {
        throw cipher_error("Empty open text");
    }
    return tmp;
}

/// @brief Проверяет зашифрованный текст
/// @param s Зашифрованный текст для проверки
/// @return Валидный зашифрованный текст
inline std::wstring modAlphaCipher::getValidCipherText(const std::wstring& s)
{
    if (s.empty()) {
        throw cipher_error("Empty cipher text");
    }
    for (auto c : s) {
        if (!iswupper(c)) {
            throw cipher_error("Invalid cipher text ");
        }
    }
    return s;
}

/// @brief Публичный метод для проверки открытого текста
/// @param s Текст для проверки
/// @return Отформатированный текст
std::wstring modAlphaCipher::validOpenText(const std::wstring& s)
{
    return getValidOpenText(s);
}

/// @brief Публичный метод для проверки зашифрованного текста
/// @param s Зашифрованный текст для проверки
/// @return Валидный зашифрованный текст
std::wstring modAlphaCipher::validCipherText(const std::wstring& s)
{
    return getValidCipherText(s);
}