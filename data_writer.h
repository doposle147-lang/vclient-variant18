/**
 * @file data_writer.h
 * @author Вдовенков В.В.
 * @version 1.0
 * @date 2026
 * @copyright ИБСТ ПГУ
 * @brief Модуль записи результатов в двоичный файл
 */
#pragma once
#include <cstdint>
#include <string>
#include <vector>

/**
 * @brief Запись результатов вычислений в двоичный файл
 * @details Формат файла: первое поле 4 байта - количество результатов
 * (uint32_t), далее по 8 байт - результаты (uint64_t).
 * Существующий файл перезаписывается.
 */
class DataWriter {
public:
    /**
     * @brief Записать результаты в файл
     * @param [in] path имя файла результатов
     * @param [in] results результаты вычислений по каждому вектору
     * @throw FileError если файл не удалось открыть или при записи произошла ошибка
     */
    void write(const std::string& path, const std::vector<uint64_t>& results);
};
