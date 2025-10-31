/** @file myCipher.h
 *  @brief Заголовочный файл для модуля шифрования методом маршрутной перестановки
 *  @author Юдашкина В.О.
 *  @version 1.0
 *  @date 30.10.2025
 *  @warning Реализация для русского языка.
 */

#pragma once
#include <vector>
#include <string>
#include <locale>
#include <codecvt>
#include <stdexcept>

/// @brief Класс-исключение для ошибок шифратора
class cipher_error : public std::invalid_argument {
public:
    /// @brief Конструктор
    /// @param what_arg Сообщение об ошибке
    explicit cipher_error(const std::string& what_arg) : std::invalid_argument(what_arg) {}

    /// @brief Конструктор
    /// @param what_arg Сообщение об ошибке
    explicit cipher_error(const char* what_arg) : std::invalid_argument(what_arg) {}
};

/// @brief Класс, реализующий шифрование методом маршрутной перестановки
class myCipher
{
private:
    int key; ///< Ключ - количество столбцов таблицы

    /// @brief Проверяет валидность ключа
    /// @param k Ключ для проверки
    /// @return true Если ключ валиден
    bool isValidKey(int k);

    /// @brief Проверяет валидность открытого текста
    /// @param s Текст для проверки
    /// @return true Если текст валиден
    /// @throw cipher_error Если текст пустой или содержит недопустимые символы
    bool isValidText(const std::wstring& s);

    /// @brief Проверяет валидность зашифрованного текста
    /// @param s Зашифрованный текст для проверки
    /// @return true Если текст валиден
    /// @throw cipher_error Если текст пустой или содержит недопустимые символы
    bool isValidCipherText(const std::wstring& s);

public:
    myCipher() = delete; ///< Запрет конструктора без параметров

    /// @brief Конструктор с установкой ключа
    /// @param k Ключ - количество столбцов. Должен быть больше нуля
    /// @throw cipher_error Если ключ не валиден
    myCipher(const int key);

    /// @brief Зашифровывает открытый текст
    /// @param open_text Текст для зашифрования
    /// @return Зашифрованная строка
    /// @throw cipher_error Если текст пуст или содержит недопустимые символы
    std::wstring encrypt(const std::wstring& open_text);

    /// @brief Расшифровывает текст
    /// @param cipher_text Текст для расшифрования
    /// @return Расшифрованная строка
    /// @throw cipher_error Если текст пуст или содержит недопустимые символы
    std::wstring decrypt(const std::wstring& cipher_text);

    /// @brief Проверяет и возвращает валидный открытый текст
    /// @param s Текст для проверки
    /// @return Валидный открытый текст
    std::wstring validOpenText(const std::wstring& s);

    /// @brief Проверяет и возвращает валидный зашифрованный текст
    /// @param s Зашифрованный текст для проверки
    /// @return Валидный зашифрованный текст
    std::wstring validCipherText(const std::wstring& s);
};