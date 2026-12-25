// qt specific lib
#include <qthread.h>
#include <QMutex>
#include <QList>
#include <QDataStream>
#include <QUuid>
#include <QObject>
#include <QHash>
#include <QPair>
#include <QSet>
// qt server's header
#include <QTcpServer>
#include <QTcpSocket>

// c_plus lib
#include <atomic>
// my header
#include <exceptions.hpp>
#include <database.hpp>
#include <out.hpp>

namespace network {
    namespace transmitted_objects {
        const QString STATUS_READED_MSG = "read";
        const QString STATUS_UNREADED_MSG = "nonread";
        const qsizetype MAX_SIZE_TEXT_STRING = 1000;
        const qsizetype MAX_SIZE_TEXT_FILE_NAME = 255;
        constexpr size_t MAX_SIZE_BYTE_FILE = 1024 * 1024 * 64;
        constexpr size_t SIZE_BYTE_FILE_CHUNK = 1024 * 64;
        const qint64 NUM_OPERATION_GET_ALL_CHAT_ID = 1;
        const qint64 NUM_OPERATION_GET_CHAT_INFO = 2;
        const qint64 NUM_OPERATION_GET_MSG_CHAT = 3;
        const qint64 NUM_OPERATION_GET_CHAT_FILE = 4;
        const qint64 NUM_OPERATION_GET_CHAT_FILE_CHUNK = 5;
        const qint64 NUM_OPERATION_END_TRANSACTION = 6;
        const qint64 NUM_OPERATION_LOG_OUT = 7;
        const qint64 NUM_OPERATION_LOG_IN = 8;
        const qint64 NUM_OPERATION_GET_COUNT_MSG = 9;
        const qint64 NUM_OPERATION_POST_MSG = 10;
        const qint64 NUM_OPERATION_POST_FILE_INFO = 11;
        const qint64 NUM_OPERATION_POST_FILE_CHUNKS = 12;
        const QString STATUS_ONLINE_COPYIST = "online";
        const QString STATUS_OFFLINE_COPYIST = "offline";

        class ServerRequestInitTransactionClient {
        private:
            QString requestsCode;
        public:
            ServerRequestInitTransactionClient(const QString & requestsCode);
            QString getCode() noexcept;
            friend QDataStream& operator<<(QDataStream& out,
                                           const ServerRequestInitTransactionClient& request) noexcept;
            friend QDataStream& operator>>(QDataStream& in,
                                           ServerRequestInitTransactionClient& request) noexcept;
        };
        class ServerResponseError{
        private:
            QString errorMsg;
            int status;
        public:
            ServerResponseError(const QString & errMsg,
                                const int status);
            QString getErrMsg() noexcept;
            int getStatus() noexcept;
            friend QDataStream &operator<< (QDataStream & out,
                                            const network::transmitted_objects::ServerResponseError & request) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                            network::transmitted_objects::ServerResponseError &request) noexcept;
        };

        class ServerResponseChatInfo {
        private:
            QString nameCopyist;
            QString statusCopyist;
            quint64 countMsg;
        public:
            ServerResponseChatInfo(const QString & copyist,
                                   const QString & status,
                                   const size_t countMsg);
            QString getNameCopyist() noexcept;
            QString getStatusCopyist() noexcept;
            quint64 getCountMsg() noexcept;
            friend QDataStream &operator<< (QDataStream & out,
                                    const ServerResponseChatInfo & response) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                    ServerResponseChatInfo &response) noexcept;
        };

        class ServerResponseMsgChat {
        private:
            QString msg;
            QString statusRead;
            QString owner;
            QString time;
            QString id;
            bool flagFile;
        public:
            ServerResponseMsgChat(const QString & message,
                                     const QString & status,
                                     const QString & messageOwner,
                                     const QString & time,
                                     const QString & id,
                                     const bool fileFlag);
            QString getMsg() noexcept;
            QString getStatus() noexcept;
            QString getOwner() noexcept;
            QString getTime() noexcept;
            QString getId() noexcept;
            bool getFlagFile() noexcept;
            friend QDataStream &operator<< (QDataStream & out,
                                            const ServerResponseMsgChat & response) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                            ServerResponseMsgChat &response) noexcept;
        };

        class ServerResponseGetFileInfo {
        private:
            bool flagGood;
            qsizetype countChunk;
        public:
            ServerResponseGetFileInfo(const bool flagGood,
                                      const qsizetype countChunk);
            bool getFlagGood() noexcept;
            qsizetype getCountChunk() noexcept;
            friend QDataStream &operator<< (QDataStream & out,
                                            const ServerResponseGetFileInfo & response) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                            ServerResponseGetFileInfo &response) noexcept;
        };

        class ServerResponseFileChunk{
        private:
            QByteArray chunk;
        public:
            ServerResponseFileChunk(const QByteArray & chunk) noexcept;
            QByteArray getQByteArray() noexcept;
            friend QDataStream &operator<< (QDataStream & out,
                                           const ServerResponseFileChunk & response) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                           network::transmitted_objects::ServerResponseFileChunk &response) noexcept;
        };

        class ServerResponseCount {
        private:
            quint64 count;
        public:
            ServerResponseCount(const quint64 count);
            quint64 getCount() noexcept;
            friend QDataStream &operator<< (QDataStream & out,
                                           const ServerResponseCount & response) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                            ServerResponseCount &response) noexcept;
        };

        class ServerResponseLogIN{
        private:
            QString idUser;
            QString username;
            QString password;
            QString dateRegistration;
        public:
            ServerResponseLogIN(const QString & idUser,
                                const QString & userName,
                                const QString & password,
                                const QString & dateRegistration);
            QString getIdUser() noexcept;
            QString getUsername() noexcept;
            QString getPassword() noexcept;
            QString getRegistration() noexcept;
            friend QDataStream &operator<< (QDataStream & out,
                                            const ServerResponseLogIN & response) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                            ServerResponseLogIN &response) noexcept;
        };

        class ServerResponseStatusOperation {
            private:
            bool flagErr;
            QString msgErr;
            public:
            ServerResponseStatusOperation(const QString & msgErr,
                                              bool flagErr);
            bool getFlagErr() noexcept;
            QString getMsgErr() noexcept;
            friend QDataStream &operator<< (QDataStream & out,
                                           const ServerResponseStatusOperation & response) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                           ServerResponseStatusOperation &response) noexcept;
        };

        class BaseClientRequest {
        protected:
            QString requestsCode;
            qint64 numOperation;
        public:
            BaseClientRequest(const QString & code,
                              qint64 numOperation);
            qint64 getNumOperation() noexcept;
            QString getRequestCode() noexcept;
        };

        class ClientRequestGetAllChatId : public transmitted_objects::BaseClientRequest{
        private:
        public:
            ClientRequestGetAllChatId(const QString& code);
            friend QDataStream &operator<< (QDataStream & out,
                                            const network::transmitted_objects::ClientRequestGetAllChatId & request) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                            network::transmitted_objects::ClientRequestGetAllChatId &request) noexcept;
        };

        class ClientRequestGetChatInformation : public transmitted_objects::BaseClientRequest{
        private:
            QString id;
        public:
            ClientRequestGetChatInformation(const QString & code,
                                            const QString & idChat);
            QString getIdChat() noexcept;
            friend QDataStream &operator<< (QDataStream & out,
                                    const network::transmitted_objects::ClientRequestGetChatInformation & request) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                    network::transmitted_objects::ClientRequestGetChatInformation &request) noexcept;
        };

        class ClientRequestGetMsgChat : public transmitted_objects::BaseClientRequest{
        private:
            qint64 numMsg;
        public:
            ClientRequestGetMsgChat(const QString & code,
                                    const int numberMsg);
            qint64 getNumMsg() noexcept;
            friend QDataStream &operator<< (QDataStream & out,
                                            const ClientRequestGetMsgChat & request) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                            ClientRequestGetMsgChat &request) noexcept;
        };

        class ClientRequestGetFile : public transmitted_objects::BaseClientRequest{
        private:
            QString idParentMsg;
        public:
            ClientRequestGetFile(const QString &code,
                                 const QString &idMsg);
            QString getIdParentMsg() noexcept;
            friend QDataStream &operator<< (QDataStream & out,
                                            const ClientRequestGetFile & request) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                            ClientRequestGetFile &request) noexcept;
        };

        class ClientRequestEndTransactionClient : public transmitted_objects::BaseClientRequest{
        private:
        public:
            ClientRequestEndTransactionClient(const QString & code);
            friend QDataStream &operator<< (QDataStream & out,
                                            const ClientRequestEndTransactionClient & request) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                            ClientRequestEndTransactionClient &request) noexcept;
        };

        class ClientRequestLogIn : public transmitted_objects::BaseClientRequest {
        private:
            QString username;
            QString password;
            bool flagRegistration;
        public:
            ClientRequestLogIn(const QString & code,
                               const QString & username,
                               const QString & password,
                               const bool flagReg);
            QString getUsername() noexcept;
            QString getPassword() noexcept;
            bool getFlagReg() noexcept;
            friend QDataStream &operator<< (QDataStream & out,
                                            const ClientRequestLogIn & request) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                            ClientRequestLogIn &request) noexcept;
        };

        class ClientRequestLogOut : public transmitted_objects::BaseClientRequest {
        private:
        public:
            ClientRequestLogOut(const QString & code);
            friend QDataStream &operator<< (QDataStream & out,
                                            const ClientRequestLogOut & request) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                            ClientRequestLogOut &request) noexcept;
        };

        class CLientRequestCount : public transmitted_objects::BaseClientRequest {
        private:
            quint64 countMsg;
        public:
            CLientRequestCount(const QString & code,
                                  const quint64 countMsgForRecv);
            quint64 getCountMsg() noexcept;
            friend QDataStream &operator<< (QDataStream & out,
                                           const CLientRequestCount & request) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                           CLientRequestCount &request) noexcept;
        };

        class ClientRequestPostMsg : public transmitted_objects::BaseClientRequest {
        private:
            QString textMsg;
        public:
            QString getTextMsg() noexcept;
            ClientRequestPostMsg(const QString & code, const QString & text);
            friend QDataStream &operator<< (QDataStream & out,
                                           const ClientRequestPostMsg & request) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                           ClientRequestPostMsg &request) noexcept;
        };

        class ClientRequestPostFileInfo : public transmitted_objects::BaseClientRequest {
        private:
            QString fileName;
            quint64 countChunk;
        public:
            ClientRequestPostFileInfo(const QString & code,
                                      const QString & fileName,
                                      const quint64 countChunk);
            QString getFileName() noexcept;
            quint64 getCountChunk() noexcept;
            friend QDataStream &operator<< (QDataStream & out,
                                           const ClientRequestPostFileInfo & request) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                           ClientRequestPostFileInfo &request) noexcept;
        };
        class ClientRequestPostFileChunk : public transmitted_objects::BaseClientRequest {
        private:
            QByteArray chunk;
        public:
            ClientRequestPostFileChunk(const QString & code,
                                       QByteArray & chunk);
            QByteArray getChunk() noexcept;
            friend QDataStream &operator<< (QDataStream & out,
                                           const ClientRequestPostFileChunk & request) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                           ClientRequestPostFileChunk &request) noexcept;
        };

        class ClientRequestPostNewChat : public transmitted_objects::BaseClientRequest  {
        private:
            QString username;
        public:
            ClientRequestPostNewChat(const QString & code,
                                     const QString & username);
            QString getUsername() noexcept;
            friend QDataStream &operator<< (QDataStream & out,
                                           const ClientRequestPostNewChat & request) noexcept;
            friend QDataStream &operator>> (QDataStream & in,
                                           ClientRequestPostNewChat &request) noexcept;
        };


        class NetworkSerializerAndDeleter {
        private:
        public:
            static constexpr quint32 MAX_FRAME_SIZE = 128 * 1024 * 1024;
            static const QDataStream::Version VERSION_QDATASTREAM = QDataStream::Qt_6_0;

            static inline QDataStream::Version streamVersion() noexcept;
            template <typename TypeSerializeObj>
            static QByteArray serialize(const TypeSerializeObj &obj);

            template <typename TypeDeserializeObj>
            static bool deserialize(const QByteArray &payload,
                                    TypeDeserializeObj &obj);

            template<typename TypeTrasmitedObj>
            static inline void deleteTransmitedObj(TypeTrasmitedObj*& p);
        };
    }

    namespace units {
        const qint64 TIMEOUT_RESPONSE = 500; // ms
        const quint64 TIMEOUT_DISCONNECT = 1000; //ms
        const QString MSG_ERR_CREATE_CHAT_NOT_EXIST_USER = "пользователь с таким именем пользователя не найден";
        const QString MSG_ERR_CREATE_CHAT_SELF = "не возможно создать чат с самим собой";
        const QString MSG_ERR_REGISTRATION_UNVALID_DATA = "не возможно создать пользователя с такими данными";
        const QString MSG_ERR_LOG_IN_UNVALID_DATA = "неправильное имя пользователя или пароль";
        const QString MSG_ERR_AUTH_UNVALID_DATA = "неверный формат пароля и логина, поля не должны быть пусты";
        const QString MSG_ERR_INTERNAL_LOGIC = "внутренняя ошибка";
        const QString MSG_ERR_NETWORK_LOGIC = "ошибка при работе с сетью";
        const unsigned long TIME_SLEEP_MS_CLIENT_WORKER = 1000;
        const unsigned long TIME_WAITING_CLOSE_ALL_CONNECTION = 3;

        struct UserAuthData {
            QString username;
            QString password;
            bool flagRegestration;
        };

        class UniqueNameGenerator {
        public:
            UniqueNameGenerator() = delete;
            static QString generateId() noexcept;
            static QString generateFileName(const QString &extension) noexcept;
            static QString getExtensionFromFileName(const QString & filename) noexcept;
        };

        class IChat{
        private:
        public:
            QMutex mutexChat;
            virtual QString getIdChat() noexcept = 0;
            virtual QString getIdUser1() noexcept = 0;
            virtual QString getIdUser2() noexcept = 0;
            virtual qint64 getCountMsg() noexcept = 0;
            virtual QString getAnotherUserId(const QString & idUser) noexcept = 0;
            virtual QString getUsername(const QString &idUser) = 0;
            virtual bool isOwner(const QString & idUser) noexcept = 0;
            virtual bool getStatusUser(const QString & idUser) = 0;
            virtual void setStatusUser(const QString & idUser,
                                       bool statusOnline) = 0;
            virtual QList<models::Message *> getAllMsgChat() = 0;
            virtual QList<models::Message *> getMsgsIndexFrom(const quint64 beginIndex) = 0;
            virtual models::Message * addMsg(const QString & idUser,
                                             const QString & textMsg,
                                             bool isFile) = 0;
            virtual models::Message * addFile(const QString & idUser,
                                              const QString & textMsg,
                                              QList<models::FileChunk *> chunks,
                                              quint64 fileSize) = 0;
            virtual QList<models::FileChunk*> getFile (const QString &idUser,
                                                       const QString &idMsg) = 0;
            virtual ~IChat() = default;
        };

        class RChat : public IChat{
        private:
            QString filesDir;
            database::DatabaseManager * dbManager;
            models::Chat * infoChat;
            std::atomic<bool> user1FlagOnline;
            std::atomic<bool> user2FlagOnline;
            QString user1Name;
            QString user2Name;
        public:
            RChat(models::Chat * chat,
                  database::DatabaseManager * dbManager,
                  const QString & filesDir,
                  const QString userName1,
                  const QString userName2) noexcept;
            ~RChat();
            QString getAnotherUserId(const QString & idUser) noexcept;
            QString getUsername(const QString &idUser);
            QString getIdChat() noexcept;
            QString getIdUser1() noexcept;
            QString getIdUser2() noexcept;
            qint64 getCountMsg() noexcept;
            bool isOwner(const QString & idUser) noexcept;
            bool getStatusUser(const QString & idUser);
            void setStatusUser(const QString & idUser,
                               bool statusOnline);
            QList<models::Message *> getAllMsgChat();
            QList<models::Message *> getMsgsIndexFrom(const quint64 beginIndex);
            models::Message * addMsg(const QString & idUser,
                                     const QString & textMsg,
                                     bool isFile);
            models::Message * addFile(const QString & idUser,
                                      const QString & textMsg,
                                      QList<models::FileChunk *> chunks,
                                      quint64 fileSize);
            QList<models::FileChunk*> getFile (const QString &idUser,
                                               const QString &idMsg);
        };

        class IChatsController {
        private:
        public:
            QMutex mutexChats;
            IChatsController();
            virtual ~IChatsController() = default;
            virtual void init() = 0;
            virtual network::units::IChat * addChat(const QString & idCreator,
                                                    const QString & userNameAnotherUser) = 0;
            virtual QList<network::units::IChat *> getAllChatsByUserId(const QString & idUser) = 0;
        };

        class RChatsController : public IChatsController{
        private:
            QString filesPathDir;
            QHash<QString, QList<network::units::RChat *>> chatsByIdUser;
            database::DatabaseManager * dbManager;
            void addUnitInChatsByIdUser(const QString & userId,
                                        network::units::RChat * unit) noexcept;
        public:
            RChatsController(database::DatabaseManager * dbManager,
                             const QString & filesPathDir) noexcept;
            ~RChatsController();
            void init();
            network::units::IChat * addChat(const QString & idCreator,
                                            const QString & userNameAnotherUser);
            QList<network::units::IChat *> getAllChatsByUserId(const QString & idUser);
        };

        class IClientAuthController {
        private:
        public:
            IClientAuthController() = default;
            virtual ~IClientAuthController() = default;
            virtual models::User * getInfoByUsername(const QString & username) = 0;
            virtual models::User * createUser(const QString &username,
                                              const QString &password) = 0;
        };

        class RClientAuthController : public IClientAuthController {
        private:
            database::DatabaseManager * dbManager;
        public:
            RClientAuthController(database::DatabaseManager * dbManager);
            models::User * getInfoByUsername(const QString & username);
            models::User * createUser(const QString &username,
                                      const QString &password);
        };

        class IClientWorker : public QThread {
            Q_OBJECT
        signals:
            virtual void finished(IClientWorker * self) = 0;
        private:
            virtual void sendFrame(const QByteArray &payload) = 0;
            virtual QByteArray recvFrame() = 0;
            virtual QString createSessionCode() noexcept;
            virtual void sendInitTransactionsSession() = 0;
            virtual void sendCountChats() = 0;
            virtual void sendInfoChat() = 0;
            virtual void sendMsg(models::Message * modelMsg) = 0;
            virtual void sendFileChunk(models::FileChunk * chunk) = 0;
            virtual void sendCountChunksInFile(quint64 countChunk) = 0;
            virtual void sendStatusOperation(const QString & msg,
                                             const bool flagErr) =0;
            virtual void sendInfoNewChat(const QString &nameCopyist,
                                         const QString &statusCopyist,
                                         const quint64 countMsg) = 0;
            virtual void sendInfoLogIn (const QString &idUser,
                                        const QString &username,
                                        const QString &password,
                                        const QString &dateReg) = 0;

            virtual quint64 recvCountMsgForSend() = 0;
            virtual quint64 recvNumberMsgForSend() = 0;
            virtual quint64 recvCountFilesForSend() = 0;
            virtual QString recvIdFileForSend() = 0;
            virtual quint64 recvCountMsgForRecv() = 0;
            virtual QString recvMsg() = 0;
            virtual quint64 recvCountFilesForRecv() = 0;
            virtual QPair<QString, quint64> recvFileInfo() = 0;
            virtual QByteArray recvFileChunk() = 0;
            virtual quint64 recvCountNewChats() = 0;
            virtual QString recvInfoNewChat() = 0;
            virtual network::units::UserAuthData recvAuthData() = 0;

            virtual void loadChats() = 0;
            virtual void getNewChats() = 0;
            virtual void sessionCreateNewChats() = 0;
            virtual void oneSessionChat()= 0;
            virtual void interactionSession() = 0;
            virtual void authenticationSession() = 0;
        public:
            IClientWorker();
            virtual ~IClientWorker() = default;
            virtual QString getIdUser() = 0;
            virtual QString getUserame() = 0;
            virtual QString getPassword() = 0;
            virtual bool isActive() = 0;
            virtual void run() = 0;
            virtual void stop() = 0;
            virtual bool isLogIn() = 0;
        };

        class RClientWorker : public IClientWorker{
            Q_OBJECT
        signals:
            void finished(IClientWorker * self);
        private:
            network::units::IClientAuthController * authController;
            network::units::IChatsController * chatsController;

            QTcpSocket * clientSocket;
            models::User * infoUser;
            QString currentAccessCode;
            network::units::IChat * currentUpdateChat;
            QHash<QString, network::units::IChat *> chatsById;

            std::atomic<bool> flagRun;
            std::atomic<bool> flagLogIn;

            QList<models::Message *> msgsForSend;  // хранит сообщения, передаваемые клиенту
            QList<models::FileChunk *> fileChunks; // хранит чанки файла
            models::Message * msg = nullptr;

            QByteArray recvBytesBuffer;

            void sendFrame(const QByteArray &payload);
            QByteArray recvFrame();

            template <typename TypeTransactionObj>
            void sendObj(TypeTransactionObj *& obj);
            template <typename TypeTransactionObj>
            void recvObj(TypeTransactionObj *& obj);
            QString createSessionCode() noexcept;
            void sendInitTransactionsSession();
            void sendCountChats();
            void sendInfoChat();
            void sendMsg(models::Message * modelMsg);
            void sendFileChunk(models::FileChunk * chunk);
            void sendCountChunksInFile(quint64 countChunk);
            void sendStatusOperation(const QString & msg,
                                     const bool flagErr);
            void sendInfoNewChat(const QString &nameCopyist,
                                 const QString &statusCopyist,
                                 const quint64 countMsg);
            void sendInfoLogIn (const QString &idUser,
                                const QString &username,
                                const QString &password,
                                const QString &dateReg);

            quint64 recvCountMsgForSend();
            quint64 recvNumberMsgForSend();
            quint64 recvCountFilesForSend();
            QString recvIdFileForSend();
            quint64 recvCountMsgForRecv();
            QString recvMsg();
            quint64 recvCountFilesForRecv();
            QPair<QString, quint64> recvFileInfo() ;
            QByteArray recvFileChunk();
            quint64 recvCountNewChats();
            QString recvInfoNewChat();
            network::units::UserAuthData recvAuthData();

            void oneSessionChat();
            void sessionCreateNewChats();
            void interactionSession();
            void getNewChats();
            void authenticationSession();
            void loadChats();

            bool isValidAccessCode(const QString & code) noexcept;
            void deleteMsg(QList<models::Message *> msgs) noexcept;
            void deleteFileChunk(QList<models::FileChunk *> chunks) noexcept;
            void printMsgErr(const QString msgErr) noexcept;
        public:
            RClientWorker(QTcpSocket * socket,
                          network::units::IClientAuthController * authController,
                          network::units::IChatsController *chatsController);
            ~RClientWorker();
            QString getIdUser();
            QString getUserame();
            QString getPassword();
            bool isActive();
            void run() noexcept;
            void stop();

            bool isLogIn();
        };

        class IClientsController{
            Q_OBJECT
        private:
            virtual void clearAllClosedConnections();
        public slots:
            virtual void slotWorkerFinished(IClientWorker * worker) = 0;
        public:
            QMutex mutexClients;
            IClientsController() = default;
            virtual ~IClientsController() = default;
            virtual void connectUser(QTcpSocket & socket) = 0;
        };

        class RClientsController : public IClientsController {
            Q_OBJECT
        private:
            network::units::IClientAuthController * authController;
            network::units::IChatsController * chatsController;
            QSet<network::units::IClientWorker *> сonnections;

        public slots:
            void slotWorkerFinished(IClientWorker * worker);
        public:
            RClientsController(network::units::IClientAuthController * authController,
                               network::units::IChatsController * chatsController);
            ~RClientsController();
            void clearAllConnections();
            void connectUser(QTcpSocket & socket);
        };
    }
    namespace server {
        const quint64 MIN_AVAIBLE_NUMBER_PORT = 1024;
        const quint64 MAX_AVAIBLE_NUMBER_PORT = 49152;

        class IServerMessager{
        private:
            quint64 numberPort;
            quint64 maxCountClients;
        public:
            quint64 getPort() noexcept;
            quint64 getMaxCountClient() noexcept;

            IServerMessager(const quint64 port,
                            const quint64 maxCountClients);
            virtual void startServer();
            virtual void stopServer();
            virtual ~IServerMessager() = default;
        };

        class RTcpLocalServerMessager : public IServerMessager {
            private:
            QObject obj;
            QTcpServer * tcpServer;
            database::DatabaseManager * dataBaseManager;
            public slots:
            void slotNewConnection();
            void slotClientDisconnected();
            void slotReadyRead();
            void slotErrorOccurred(QAbstractSocket::SocketError);

            public:
            RTcpLocalServerMessager(const quint64 numberPort,
                                    const quint64 maxCountClients,
                                    network::units::IChatsController * chatsController,
                                    network::units::IClientAuthController * authController);

            ~RTcpLocalServerMessager() override;
        };
    };
}
#define FOREACH_TRANSMITTED_TYPE(X)                                                         \
    X(network::transmitted_objects::ServerRequestInitTransactionClient)                     \
        X(network::transmitted_objects::ServerResponseError)                                \
        X(network::transmitted_objects::ServerResponseChatInfo)                             \
        X(network::transmitted_objects::ServerResponseMsgChat)                              \
        X(network::transmitted_objects::ServerResponseGetFileInfo)                          \
        X(network::transmitted_objects::ServerResponseLogIN)                                \
        X(network::transmitted_objects::ClientRequestGetAllChatId)                          \
        X(network::transmitted_objects::ClientRequestGetChatInformation)                    \
        X(network::transmitted_objects::ClientRequestGetMsgChat)                            \
        X(network::transmitted_objects::ClientRequestGetFile)                               \
        X(network::transmitted_objects::ClientRequestEndTransactionClient)                  \
        X(network::transmitted_objects::ClientRequestLogIn)                                 \
        X(network::transmitted_objects::ClientRequestLogOut)                                \
        X(network::transmitted_objects::ServerResponseCount)                                \
        X(network::transmitted_objects::ServerResponseFileChunk)                            \
        X(network::transmitted_objects::CLientRequestCount)                                 \
        X(network::transmitted_objects::ClientRequestPostMsg)                               \
        X(network::transmitted_objects::ClientRequestPostFileChunk)                         \
        X(network::transmitted_objects::ClientRequestPostNewChat)                           \
        X(network::transmitted_objects::ServerResponseStatusOperation)
