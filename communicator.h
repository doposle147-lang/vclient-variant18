/**
 * @file communicator.h
 * @author Вдовенков В.В.
 * @version 1.0
 * @date 2026
 * @copyright ИБСТ ПГУ
 * @brief Модуль сетевого взаимодействия с сервером
 */
#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "config_reader.h"
#include "data_reader.h"

/**
 * @brief Сеанс обмена данными с сервером по протоколу TCP
 * @details Порядок работы: connect(), authenticate(), exchange(), close().
 * Аутентификация выполняется в текстовом виде, обмен данными - в двоичном.
 * Если соединение не закрыто методом close(), сокет закрывается в деструкторе.
 */
class Communicator {
private:
    std::string address;        ///< IPv4-адрес сервера
    uint16_t port;              ///< порт сервера
    Credentials credentials;    ///< логин и пароль клиента
    const VectorData& vectors;  ///< векторы для передачи на сервер
    int sock;                   ///< идентификатор сокета (-1 если соединения нет)
    std::string stage;          ///< текущий этап работы, используется в сообщениях об ошибках

    /**
     * @brief Место ошибки для сообщений
     * @return текущий этап работы и параметры соединения (пароль не выводится)
     */
    std::string where() const;

    /**
     * @brief Проверить, что соединение установлено
     * @throw NetworkError если соединения нет
     */
    void checkConnected();

    /**
     * @brief Передать все данные
     * @details Функция send может передать меньше данных, чем требуется,
     * поэтому передача повторяется, пока не будут переданы все байты.
     * @param [in] data указатель на данные
     * @param [in] size размер данных в байтах
     * @throw NetworkError при ошибке передачи
     */
    void sendAll(const void* data, size_t size);

    /**
     * @brief Принять ровно size байт
     * @param [out] data буфер для принятых данных
     * @param [in] size количество байт
     * @throw NetworkError при ошибке приема, истечении таймаута
     * или если сервер закрыл соединение
     */
    void recvAll(void* data, size_t size);

    /**
     * @brief Принять короткое текстовое сообщение (SALT16, OK, ERR)
     * @param [in] maxSize максимальный размер сообщения в байтах
     * @return принятая строка
     * @throw NetworkError при ошибке приема или если сервер закрыл соединение
     */
    std::string recvText(size_t maxSize);
public:
    Communicator() = delete;

    /**
     * @brief Создать объект сеанса (соединение не устанавливается)
     * @param [in] serverAddress IPv4-адрес сервера
     * @param [in] serverPort порт сервера
     * @param [in] cred логин и пароль клиента
     * @param [in] data векторы для передачи (объект должен существовать, пока жив Communicator)
     */
    Communicator(const std::string& serverAddress, uint16_t serverPort,
                 const Credentials& cred, const VectorData& data);

    /// Закрыть сокет, если соединение не было закрыто методом close()
    ~Communicator();

    Communicator(const Communicator&) = delete;
    Communicator& operator=(const Communicator&) = delete;

    /**
     * @brief Установить соединение с сервером
     * @throw NetworkError при ошибках создания сокета, подготовки адресов и соединения
     */
    void connect();

    /**
     * @brief Выполнить аутентификацию на сервере
     * @details Клиент отправляет LOGIN, получает SALT16, отправляет
     * HASH = SHA-1(SALT16 || PASSWORD) и ждет ответа OK.
     * @throw AuthError если сервер ответил ERR или прислал неверный ответ
     * @throw NetworkError при сетевых ошибках
     */
    void authenticate();

    /**
     * @brief Передать векторы на сервер и получить результаты вычислений
     * @details Передается количество векторов (uint32_t), затем для каждого
     * вектора его размер (uint32_t) и значения одним блоком (uint64_t),
     * после чего принимается результат (uint64_t).
     * @return результаты по каждому вектору
     * @throw NetworkError при сетевых ошибках
     */
    std::vector<uint64_t> exchange();

    /**
     * @brief Завершить соединение
     * @details Повторный вызов и вызов без соединения ничего не делают.
     * @throw NetworkError если сокет не удалось закрыть
     */
    void close();
};
