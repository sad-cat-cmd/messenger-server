#ifndef MODELS_HPP
#define MODELS_HPP

#include <QString>
#include <QDateTime>

namespace models {

    /**
     * @brief Удаляет объект по указателю и обнуляет указатель.
     *
     * @details Проверяет указатель на nullptr, удаляет объект через delete,
     *          затем присваивает указателю nullptr для защиты от повторного
     *          удаления (double delete) и использования висячего указателя
     *          (dangling pointer).
     *
     * @tparam TypeModel Тип объекта (выводится автоматически).
     * @param[in,out] p Ссылка на указатель. После вызова p == nullptr.
     *
     * @note Использует ссылку на указатель (TypeModel*&), чтобы обнулить
     *       исходный указатель вызывающего кода.
     *
     * @example
     * @code
     * models::User* user = new models::User();
     * utils::deleteModel(user);
     * // user == nullptr
     * @endcode
     */
    template<typename TypeModel>
    static inline void deleteModel(TypeModel*& p) {
        if (p != nullptr) {
            delete p;
            p = nullptr;
        }
    }
    /**
     * @struct User
     * @brief Модель пользователя.
     */
    struct User {
        QString id;             ///< Уникальный идентификатор
        QString username;       ///< Логин
        QString password;       ///< Хеш пароля
        QDateTime registration; ///< Дата регистрации
        QDateTime lastLogIn;    ///< Дата последнего входа
    };

    /**
     * @struct Chat
     * @brief Модель чата.
     */
    struct Chat {
        QString id;         ///< Уникальный идентификатор
        QString idUser1;    ///< ID первого участника
        QString idUser2;    ///< ID второго участника
        qint64 countMsg;    ///< Количество сообщений
    };

    /**
     * @struct Message
     * @brief Модель сообщения.
     */
    struct Message {
        QString id;             ///< Уникальный идентификатор
        QString idParentChat;   ///< ID чата
        QDateTime createdAt;    ///< Дата создания
        QString owner;          ///< ID отправителя
        QString receiver;       ///< ID получателя
        QString text_msg;       ///< текст сообщения
        qint64 numberMsg;       ///< Порядковый номер
        bool isReaded;          ///< Прочитано?
        bool isFile;            ///< Это файл?
        qint64 sizeFile;       ///< Размер файла
    };

    /**
     * @struct File
     * @brief Модель файла.
     */
    struct File {
        QString id;             ///< Уникальный идентификатор
        QString idParentMsg;    ///< ID сообщения
        QString localPathFile;  ///< Локальный путь
    };

    /**
     * @struct FileChunk
     * @brief Модель чанка файла
     */
    struct FileChunk {
        quint64 numberChunk;    ///< порядковый номер чанка
        QByteArray data;        ///< данные чанка
    };
} // namespace models

#endif // MODELS_HPP
