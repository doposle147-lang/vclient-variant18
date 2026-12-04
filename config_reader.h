/**
 * @file config_reader.h
 * @author Вдовенков В.В.
 * @version 1.0
 * @date 2026
 * @copyright ИБСТ ПГУ
 * @brief Модуль чтения логина и пароля из файла конфигурации
 */
#pragma once
#include <string>

/// Учетные данные клиента
struct Credentials {
    std::string login;     ///< идентификатор клиента (LOGIN)
    std::string password;  ///< пароль клиента (PASSWORD)
};

/**
 * @brief Чтение логина и пароля из файла
 * @details В файле должна быть строка вида LOGIN:PASSWORD. Пустые строки
 * перед ней пропускаются, символ \\r в конце строки (файлы Windows) удаляется.
 * Строка делится по первому символу ':', поэтому пароль может содержать ':'.
 */
class ConfigReader {
public:
    /**
     * @brief Прочитать учетные данные
     * @param [in] path имя файла конфигурации
     * @return логин и пароль
     * @throw FileError если файл не удалось открыть
     * @throw DataFormatError если файл пустой, в строке нет символа ':',
     * логин или пароль пустой
     */
    Credentials read(const std::string& path);
};
