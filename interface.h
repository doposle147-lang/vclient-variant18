/**
 * @file interface.h
 * @author Вдовенков В.В.
 * @version 1.0
 * @date 2026
 * @copyright ИБСТ ПГУ
 * @brief Модуль пользовательского интерфейса (командная строка)
 */
#pragma once
#include <boost/program_options.hpp>
#include <cstdint>
#include <string>

namespace po = boost::program_options;

/// Параметры, полученные из командной строки
struct ProgramOptions {
    bool help = false;        ///< нужно ли выдать справку
    std::string address;      ///< адрес сервера
    uint16_t port = 33333;    ///< порт сервера
    std::string inputFile;    ///< файл с исходными данными
    std::string outputFile;   ///< файл для результатов
    std::string configFile;   ///< файл с логином и паролем
};

/**
 * @brief Пользовательский интерфейс программы
 * @details Разбирает командную строку и управляет работой остальных классов:
 * ConfigReader, DataReader, Communicator, DataWriter.
 */
class UserInterface {
private:
    po::options_description desc;  ///< описание параметров командной строки
    ProgramOptions options;        ///< полученные параметры

    /// Вывести справку в стандартный поток вывода
    void printHelp();
public:
    /// Создать интерфейс и описать параметры командной строки
    UserInterface();

    /**
     * @brief Разобрать параметры командной строки
     * @details Если параметров нет или указан -h, в результате help = true.
     * Метод публичный, чтобы его можно было проверить модульными тестами.
     * @param [in] argc количество параметров командной строки
     * @param [in] argv параметры командной строки
     * @return полученные параметры
     * @throw InterfaceError при неверных параметрах
     */
    ProgramOptions parseCommandLine(int argc, const char** argv);

    /**
     * @brief Текст справки
     * @details Используется в printHelp и в модульных тестах.
     * @return строка использования и описание параметров
     */
    std::string getHelpText() const;

    /**
     * @brief Выполнить программу
     * @details Разбирает параметры, читает логин и пароль, читает векторы,
     * выполняет сеанс обмена с сервером и записывает результаты в файл.
     * @param [in] argc количество параметров командной строки
     * @param [in] argv параметры командной строки
     * @return код возврата (0 - успешно)
     * @throw ProgramError (и производные классы) при ошибках
     */
    int run(int argc, const char** argv);
};
