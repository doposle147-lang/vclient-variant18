/**
 * @file errors.h
 * @author Вдовенков В.В.
 * @version 1.0
 * @date 2026
 * @copyright ИБСТ ПГУ
 * @brief Классы ошибок программы
 */
#pragma once
#include <exception>
#include <string>

/**
 * @brief Базовый класс для всех ошибок программы
 * @details В тексте ошибки указывается ее тип, место возникновения
 * (функция и значения параметров) и причина. Функция main перехватывает
 * все ошибки этого типа, выводит текст в поток ошибок и завершает
 * программу с кодом 1.
 */
class ProgramError : public std::exception {
protected:
    std::string message;   ///< причина ошибки
    std::string context;   ///< функция и значения параметров, при которых возникла ошибка
    std::string fullText;  ///< итоговый текст сообщения
public:
    /**
     * @brief Создать ошибку
     * @param [in] type тип ошибки
     * @param [in] ctx функция и значения параметров
     * @param [in] msg причина ошибки
     */
    ProgramError(const std::string& type, const std::string& ctx, const std::string& msg)
        : message(msg), context(ctx)
    {
        fullText = "Тип ошибки: " + type + "\n"
                   "Где произошла: " + context + "\n"
                   "Причина: " + message;
    }
    /**
     * @brief Текст сообщения об ошибке
     * @return строка вида "Тип ошибки: ... Где произошла: ... Причина: ..."
     */
    const char* what() const noexcept override { return fullText.c_str(); }
};

/// Ошибка параметров командной строки
class InterfaceError : public ProgramError {
public:
    /**
     * @param [in] ctx функция и значения параметров
     * @param [in] msg причина ошибки
     */
    InterfaceError(const std::string& ctx, const std::string& msg)
        : ProgramError("InterfaceError (ошибка интерфейса)", ctx, msg) {}
};

/// Ошибка работы с файлом (открытие, чтение, запись)
class FileError : public ProgramError {
public:
    /**
     * @param [in] ctx функция и значения параметров
     * @param [in] msg причина ошибки
     */
    FileError(const std::string& ctx, const std::string& msg)
        : ProgramError("FileError (ошибка работы с файлом)", ctx, msg) {}
};

/// Ошибка формата данных в файле
class DataFormatError : public ProgramError {
public:
    /**
     * @param [in] ctx функция и значения параметров
     * @param [in] msg причина ошибки
     */
    DataFormatError(const std::string& ctx, const std::string& msg)
        : ProgramError("DataFormatError (неверный формат данных)", ctx, msg) {}
};

/// Ошибка сетевого взаимодействия
class NetworkError : public ProgramError {
public:
    /**
     * @param [in] ctx функция и значения параметров
     * @param [in] msg причина ошибки
     */
    NetworkError(const std::string& ctx, const std::string& msg)
        : ProgramError("NetworkError (сетевая ошибка)", ctx, msg) {}
};

/// Ошибка аутентификации на сервере
class AuthError : public ProgramError {
public:
    /**
     * @param [in] ctx функция и значения параметров
     * @param [in] msg причина ошибки
     */
    AuthError(const std::string& ctx, const std::string& msg)
        : ProgramError("AuthError (ошибка аутентификации)", ctx, msg) {}
};
