/**
 * @file authenticator.h
 * @author Вдовенков В.В.
 * @version 1.0
 * @date 2026
 * @copyright ИБСТ ПГУ
 * @brief Модуль формирования хеша для аутентификации
 */
#pragma once
#include <string>
#include <cryptopp/sha.h>

/**
 * @brief Формирование хеша SHA-1 от соли и пароля (библиотека Crypto++)
 * @details Используется классом Communicator на этапе аутентификации.
 * Хеш вычисляется по формуле HASH = SHA-1(SALT16 || PASSWORD) и
 * представляется строкой шестнадцатеричных цифр 0-9, A-F.
 */
class Authenticator {
private:
    CryptoPP::SHA1 hashFunction;  ///< хеш-функция SHA-1
public:
    /**
     * @brief Вычислить HASH = SHA-1(SALT16 || PASSWORD)
     * @param [in] salt16 соль в виде строки из 16 шестнадцатеричных цифр
     * @param [in] password пароль клиента
     * @return хеш в виде строки из 40 шестнадцатеричных цифр (0-9, A-F)
     */
    std::string makeHash(const std::string& salt16, const std::string& password);
};
