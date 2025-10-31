/** @file modAlphaCipher.h
 *  @brief Заголовочный файл для модуля шифрования методом Гронсвельда
 *  @author Юдашкина В.О.
 *  @version 1.0
 *  @date 30.10.2025
 *  @warning Реализация для русского языка.
 */

#pragma once
#include <vector>
#include <string>
#include <map>
#include <stdexcept>

/// @brief Класс-исключение для ошибок шифратора
class cipher_error: public std::invalid_argument {
public:
    /// @brief Конструктор
    /// @param what_arg Сообщение об ошибке
    explicit cipher_error (const std::string& what_arg): std::invalid_argument(what_arg) {}
    
    /// @brief Конструктор
    /// @param what_arg Сообщение об ошибке
    explicit cipher_error (const char* what_arg): std::invalid_argument(what_arg) {}
};

/// @brief Класс, реализующий шифрование и расшифрование методом Гронсвельда
class modAlphaCipher
{
private:
    std::wstring numAlpha = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"; ///< Алфавит по порядку
    std::map <wchar_t, int> alphaNum; ///< Ассоциативный массив "символ-номер"
    std::vector <int> key; ///< Ключ

    /// @brief Преобразует строку в вектор чисел
    /// @param s Входная строка для преобразования
    /// @return Вектор целых чисел, соответствующих символам строки
    std::vector<int> convert(const std::wstring& s);

    /// @brief Преобразует вектор чисел в строку
    /// @param v Вектор целых чисел для преобразования
    /// @return Строка, составленная из символов алфавита
    std::wstring convert(const std::vector<int>& v);

    /// @brief Проверяет ключ на валидность и приводит к верхнему регистру
    /// @param s Ключ для проверки
    /// @return Валидный ключ в верхнем регистре
    /// @throw cipher_error Если ключ пуст или содержит недопустимые символы
    std::wstring getValidKey(const std::wstring& s);

    /// @brief Проверяет открытый текст на валидность и форматирует его
    /// @param s Открытый текст для проверки
    /// @return Отформатированный текст (только буквы в верхнем регистре)
    /// @throw cipher_error Если после форматирования текст пуст
    std::wstring getValidOpenText(const std::wstring& s);

    /// @brief Проверяет зашифрованный текст на валидность
    /// @param s Зашифрованный текст для проверки
    /// @return Валидный зашифрованный текст
    /// @throw cipher_error Если текст пуст или содержит недопустимые символы
    std::wstring getValidCipherText(const std::wstring& s);

public:
    modAlphaCipher()=delete; ///< Запрет конструктора без параметров

    /// @brief Конструктор с установкой ключа
    /// @param skey Ключ в виде строки. Должен содержать буквы русского алфавита
    /// @throw cipher_error Если ключ пуст или содержит недопустимые символы
    modAlphaCipher(const std::wstring& skey);

    /// @brief Зашифровывает открытый текст
    /// @param open_text Текст для зашифрования. Строчные буквы преобразуются в прописные, остальные символы удаляются
    /// @return Зашифрованная строка
    /// @throw cipher_error Если после форматирования текст пуст
    std::wstring encrypt(const std::wstring& open_text);

    /// @brief Расшифровывает текст
    /// @param cipher_text Текст для расшифрования. Содержит только прописные русские буквы
    /// @return Расшифрованная строка
    /// @throw cipher_error Если текст пуст или содержит недопустимые символы
    std::wstring decrypt(const std::wstring& cipher_text);

    /// @brief Проверяет и форматирует открытый текст
    /// @param s Текст для проверки
    /// @return Отформатированный текст
    /// @throw cipher_error Если после форматирования текст пуст
    std::wstring validOpenText(const std::wstring& s);

    /// @brief Проверяет зашифрованный текст
    /// @param s Зашифрованный текст для проверки
    /// @return Валидный зашифрованный текст
    /// @throw cipher_error Если текст пуст или содержит недопустимые символы
    std::wstring validCipherText(const std::wstring& s);
};