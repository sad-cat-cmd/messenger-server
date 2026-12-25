#include "network.hpp"

#define INSTANTIATE(Type)                                                          \
template QByteArray network::transmitted_objects::NetworkSerializerAndDeleter::serialize<Type>(const Type&); \
    template bool network::transmitted_objects::NetworkSerializerAndDeleter::deserialize<Type>(const QByteArray&, Type&); \
    template void network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj<Type>(Type*&); \
    template void network::units::RClientWorker::sendObj<Type>(Type*&); \
    template void network::units::RClientWorker::recvObj<Type>(Type*&); \

FOREACH_TRANSMITTED_TYPE(INSTANTIATE)

#undef INSTANTIATE

namespace network::transmitted_objects
{
    QDataStream::Version NetworkSerializerAndDeleter::streamVersion() noexcept
    {
        return VERSION_QDATASTREAM;
    }

    template <typename TypeSerializeObj>
    QByteArray NetworkSerializerAndDeleter::serialize(const TypeSerializeObj &obj)
    {
        QByteArray payload;
        QDataStream out(&payload,
                        QIODevice::WriteOnly);
        out.setVersion(streamVersion());
        out.setByteOrder(QDataStream::BigEndian);
        out << obj;
        return payload;
    }
    template <typename TypeDeserializeObj>
    bool NetworkSerializerAndDeleter::deserialize(const QByteArray &payload,
                                                  TypeDeserializeObj &obj)
    {
        QDataStream in(payload);
        in.setVersion(streamVersion());
        in.setByteOrder(QDataStream::BigEndian);
        in >> obj;
        if (in.status() == QDataStream::Ok) {
            return true;
        }
        return false;
    }

    template<typename TypeTrasmitedObj>
    void NetworkSerializerAndDeleter::deleteTransmitedObj(TypeTrasmitedObj*& p) {
        if (p != nullptr) {
            delete p;
            p = nullptr;
        }
    }
    ServerRequestInitTransactionClient::ServerRequestInitTransactionClient(const QString &requestsCode)
                                                                          : requestsCode(requestsCode)
    {
        if (this->requestsCode.isEmpty()){
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: value requestsCode in constructor ServerRequestInitTransactionClient is empty"),
                                                               1);
        }
    }
    QString ServerRequestInitTransactionClient::getCode() noexcept
    {
        return this->requestsCode;
    }
    QDataStream & operator<<(QDataStream & out,
                             const ServerRequestInitTransactionClient & request) noexcept
    {
        out << request.requestsCode;
        return out;
    }
    QDataStream & operator>> (QDataStream & in,
                              ServerRequestInitTransactionClient &request) noexcept
    {
        in >> request.requestsCode;
        return in;
    }

    ServerResponseError::ServerResponseError(const QString & errMsg,
                                             const int status)
        :errorMsg(errMsg),
        status(status)
    {
        if (this->errorMsg.isEmpty()) {
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: value errMsg in constructor ServerResponseError is empty"),
                                                               1);
        }
    }

    QString ServerResponseError::getErrMsg() noexcept {
        return this->errorMsg;
    }
    int ServerResponseError::getStatus() noexcept {
        return this->status;
    }
    QDataStream & operator<< (QDataStream & out,
                              const ServerResponseError & request) noexcept
    {
        out << request.errorMsg << request.status;
        return out;
    }
    QDataStream & operator>> (QDataStream & in,
                              ServerResponseError &request) noexcept
    {
        in >> request.errorMsg >> request.status;
        return in;
    }
    ServerResponseChatInfo::ServerResponseChatInfo(const QString & copyist,
                                                                       const QString & status,
                                                                       const size_t countMsg)
        : nameCopyist(copyist),
        statusCopyist(status),
        countMsg(countMsg)
    {
        if (this->nameCopyist.isEmpty()) {
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: value copyist in constructor ServerResponseChatInfo is empty"),
                                                               1);
        }
        if (this->statusCopyist.isEmpty()) {
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: value status in constructor ServerResponseChatInfo is empty"),
                                                               1);
        }
        if (this->statusCopyist != STATUS_ONLINE_COPYIST && this->statusCopyist != STATUS_OFFLINE_COPYIST) {
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: value status in constructor ServerResponseChatInfo is unvalid. Valid statuses: STATUS_ONLINE_COPYIST, STATUS_OFFLINE_COPYIST"),
                                                               1);
        }
        if (countMsg < 0) {
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: value status in constructor ServerResponseChatInfo is less 0."),
                                                               1);
        }
    }
    QString ServerResponseChatInfo::getNameCopyist() noexcept
    {
        return this->nameCopyist;
    }
    QString ServerResponseChatInfo::getStatusCopyist() noexcept
    {
        return this->statusCopyist;
    }
    quint64 ServerResponseChatInfo::getCountMsg() noexcept
    {
        return this->countMsg;
    }
    QDataStream & operator<< (QDataStream & out,
                              const ServerResponseChatInfo & response) noexcept
    {
        out << response.nameCopyist << response.statusCopyist << response.countMsg;
        return out;
    }
    QDataStream & operator>> (QDataStream & in,
                              ServerResponseChatInfo &response) noexcept
    {
        in >> response.nameCopyist >> response.statusCopyist >> response.countMsg;
        return in;
    }

    ServerResponseMsgChat::ServerResponseMsgChat(const QString & message,
                                                 const QString & status,
                                                 const QString & messageOwner,
                                                 const QString &time,
                                                 const QString &id,
                                                 const bool flagFile)
        : msg(message),
        statusRead(status),
        owner(messageOwner),
        time(time),
        flagFile(flagFile),
        id(id)
    {
        if (this->msg.isEmpty()) {
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: value message in constructor ServerResponseMsgChat is empty"),
                                                               1);
        }
        if (this->msg.size() >MAX_SIZE_TEXT_STRING && this->flagFile == false) {
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: value message in constructor ServerResponseMsgChat is more MAX_SIZE_TEXT_STRING"),
                                                               2);
        }
        if (this->msg.size() >MAX_SIZE_TEXT_FILE_NAME && this->flagFile == true) {
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: value message in constructor ServerResponseMsgChat is more MAX_SIZE_TEXT_FILE_NAME"),
                                                               3);
        }
        if (this->statusRead.isEmpty()) {
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: value statusRead in constructor ServerResponseMsgChat is empty"),
                                                               4);
        }
        if (this->statusRead != STATUS_READED_MSG && this->statusRead != STATUS_UNREADED_MSG) {
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: value status in constructor ServerResponseMsgChat is unvalid. Valid statuses: read, notread"),
                                                               5);
        }
        if (this->owner.isEmpty()) {
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: value messageOwner in constructor ServerResponseMsgChat is empty"),
                                                               6);
        }
        if (this->time.isEmpty()) {
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: value time in constructor ServerResponseMsgChat is empty"),
                                                               7);
        }
        if (this->id.isEmpty()) {
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: value id in constructor ServerResponseMsgChat is empty"),
                                                               8);
        }
    }
    QString ServerResponseMsgChat::getMsg() noexcept
    {
        return this->msg;
    }
    QString ServerResponseMsgChat::getStatus() noexcept
    {
        return this->statusRead;
    }
    QString ServerResponseMsgChat::getOwner() noexcept
    {
        return this->owner;
    }
    QString ServerResponseMsgChat::getTime() noexcept
    {
        return this->time;
    }
    QString ServerResponseMsgChat::getId() noexcept
    {
        return this->id;
    }
    bool ServerResponseMsgChat::getFlagFile() noexcept
    {
        return this->flagFile;
    }
    QDataStream & operator<< (QDataStream & out,
                              const ServerResponseMsgChat & response) noexcept
    {
        out << response.msg << response.statusRead << response.owner << response.flagFile << response.id << response.time;
        return out;
    }
    QDataStream & operator>> (QDataStream & in,
                              ServerResponseMsgChat &response) noexcept{
        in >> response.msg >> response.statusRead >> response.owner >> response.flagFile >> response.id >> response.time;
        return in;
    }

    ServerResponseGetFileInfo::ServerResponseGetFileInfo(const bool flagGood,
                                                         const qsizetype countChunk)
        : flagGood(flagGood),
        countChunk(countChunk)
    {
        if (flagGood == true && countChunk < 0) {
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: value countChunk in constructor ServerResponseGetFileInfo is less 0, but flagGood = true"),
                                                               1);
        }
        if (flagGood == false && countChunk != -1) {
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: value countChunk in constructor ServerResponseGetFileInfo does not equels -1, but flagGood = false"),
                                                               1);
        }
    }

    bool ServerResponseGetFileInfo::getFlagGood() noexcept
    {
        return this->flagGood;
    }
    qsizetype ServerResponseGetFileInfo::getCountChunk() noexcept
    {
        return this->countChunk;
    }
    QDataStream & operator<< (QDataStream & out,
                              const ServerResponseGetFileInfo & response) noexcept
    {
        out << response.flagGood << response.countChunk;
        return out;
    }
    QDataStream & operator>> (QDataStream & in,
                              ServerResponseGetFileInfo &response) noexcept
    {
        in >> response.flagGood >> response.countChunk;
        return in;
    }

    ServerResponseLogIN::ServerResponseLogIN(const QString & idUser,
                                             const QString & userName,
                                             const QString & password,
                                             const QString & dateRegistration)
        : idUser(idUser),
          username(userName),
          password(password),
          dateRegistration(dateRegistration)
    {
        if (this->idUser.isEmpty()) {
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: param idUser in constructor ServerResponseLogIN is empty"),
                                                               1);
        }
        if (this->username.isEmpty()){
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: param userName in constructor ServerResponseLogIN is empty"),
                                                               2);
        }
        if (this->password.isEmpty()) {
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: param password in constructor ServerResponseLogIN is empty"),
                                                               3);
        }
        if (this->dateRegistration.isEmpty()){
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: param registration in constructor ServerResponseLogIN is empty"),
                                                               3);
        }
    }
    QString ServerResponseLogIN::getIdUser() noexcept
    {
        return this->idUser;
    }
    QString ServerResponseLogIN::getUsername() noexcept{
        return this->username;
    }
    QString ServerResponseLogIN::getPassword() noexcept{
        return this->password;
    }
    QString ServerResponseLogIN::getRegistration() noexcept{
        return this->dateRegistration;
    }
    QDataStream &operator<< (QDataStream & out,
                             const ServerResponseLogIN & response) noexcept
    {
        out << response.idUser << response.username << response.password << response.dateRegistration;
        return out;
    }
    QDataStream &operator>> (QDataStream & in,
                             ServerResponseLogIN &response) noexcept
    {
        in >> response.idUser << response.username << response.password << response.dateRegistration;
        return in;
    }

    ServerResponseFileChunk::ServerResponseFileChunk(const QByteArray &chunk) noexcept
                                                           : chunk(chunk)
    {}
    QByteArray ServerResponseFileChunk::getQByteArray() noexcept
    {
        return this->chunk;
    }
    QDataStream &operator<< (QDataStream & out,
                             const ServerResponseFileChunk & response) noexcept
    {
        out <<response.chunk;
        return out;
    }
    QDataStream &operator>> (QDataStream & in,
                             ServerResponseFileChunk &response) noexcept
    {
        in >> response.chunk;
        return in;
    }

    ServerResponseCount::ServerResponseCount(const quint64 count)
                                             : count(count)
    {
        if (this->count < 0) {
            throw custom_exc::network::ExceptionCreateResponse("Error: value count in constructor ServerResponseCount is less 0",
                                                               1);
        }
    }
    quint64 ServerResponseCount::getCount() noexcept
    {
        return this->count;
    }
    QDataStream &operator<< (QDataStream & out,
                             const ServerResponseCount & response) noexcept
    {
        out << response.count;
        return out;
    }
    QDataStream &operator>> (QDataStream & in,
                            network::transmitted_objects::ServerResponseCount &response) noexcept
    {
        in >> response.count;
        return in;
    }

    ServerResponseStatusOperation::ServerResponseStatusOperation(const QString & msgErr,
                                                                         bool flagErr)
        : msgErr(msgErr),
          flagErr(flagErr)
    {
        if (this->msgErr.isEmpty() && this->flagErr) {
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: param msgErr in constructor ServerResponseStatusCreateNewChat is empty with flagErr = true"),
                                                               1);
        }
        if (!this->msgErr.isEmpty() && !this->flagErr) {
            throw custom_exc::network::ExceptionCreateResponse(QString("Error: param msgErr in constructor ServerResponseStatusCreateNewChat is non empty with flagErr = false"),
                                                               1);
        }
    }
    bool ServerResponseStatusOperation::getFlagErr() noexcept
    {
        return this->flagErr;
    }
    QString ServerResponseStatusOperation::getMsgErr() noexcept{
        return this->msgErr;
    }
    QDataStream &operator<< (QDataStream & out,
                             const ServerResponseStatusOperation & response) noexcept
    {
        out << response.flagErr << response.msgErr;
        return out;
    }
    QDataStream &operator>> (QDataStream & in,
                             ServerResponseStatusOperation &response) noexcept
    {
        in >> response.flagErr >>  response.msgErr;
        return in;
    }

    BaseClientRequest::BaseClientRequest(const QString &code,
                                        qint64 numOperation)
                                        : requestsCode(code),
                                          numOperation(numOperation)
    {
        if (this->requestsCode.isEmpty()) {
            throw custom_exc::network::ExceptionCreateRequest(QString("Error: value code in constructor BaseRequest is empty"),
                                                              1);
        }
        if (this->numOperation <= 0) {
            throw custom_exc::network::ExceptionCreateRequest(QString("Error: value code in constructor BaseRequest is less or equeul 0"),
                                                              2);
        }
    }
    qint64 BaseClientRequest::getNumOperation() noexcept
    {
        return this->numOperation;
    }
    QString BaseClientRequest::getRequestCode() noexcept
    {
        return this->requestsCode;
    }

    ClientRequestGetAllChatId::ClientRequestGetAllChatId(const QString& code)
    try : BaseClientRequest(code,NUM_OPERATION_GET_ALL_CHAT_ID)
    {}
    catch(custom_exc::network::ExceptionCreateResponse & exc)
    {
        throw custom_exc::network::ExceptionCreateRequest(QString("Error: value code in constructor ClientRequestGetAllChatId is empty"),
                                                          1);
    }
    QDataStream & operator<< (QDataStream & out,
                              const ClientRequestGetAllChatId & request) noexcept
    {
        out << request.requestsCode << request.numOperation;
        return out;
    }
    QDataStream & operator>> (QDataStream & in,
                              ClientRequestGetAllChatId &request) noexcept
    {
        in >> request.requestsCode >> request.numOperation;
        return in;
    }

    ClientRequestGetChatInformation::ClientRequestGetChatInformation(const QString & code,
                                                                     const QString & idChat)
    try : BaseClientRequest(code, NUM_OPERATION_GET_CHAT_INFO),
            id(idChat)
        {
            if (this->id.isEmpty()) {
                throw custom_exc::network::ExceptionCreateRequest(QString("Error: value idChat in constructor ClientRequestGetChatInformation is empty"),
                                                                  1);
            }
        }
    catch (custom_exc::network::ExceptionCreateRequest & exc) {
        throw custom_exc::network::ExceptionCreateRequest(QString("Error: value code in constructor ClientRequestGetChatInformation is empty"),
                                                          1);
    }
    QString ClientRequestGetChatInformation::getIdChat() noexcept
    {
        return this->id;
    }
    QDataStream & operator<< (QDataStream & out,
                              const ClientRequestGetChatInformation & request) noexcept
    {
        out << request.requestsCode << request.numOperation << request.id;
        return out;
    }
    QDataStream & operator>> (QDataStream & in,
                              ClientRequestGetChatInformation &request) noexcept
    {
        in >> request.requestsCode >> request.numOperation >> request.id;
        return in;
    }

    ClientRequestGetMsgChat::ClientRequestGetMsgChat(const QString & code,
                                                     const int numberMsg)
    try : BaseClientRequest(code, NUM_OPERATION_GET_MSG_CHAT),
            numMsg(numberMsg)
        {
            if (this->numMsg <= 0) {
                throw custom_exc::network::ExceptionCreateRequest(QString("Error: value numberMsg in constructor ClientRequestGetMsgChat is less or equil 0"),
                                                                  1);
            }
        }
    catch (custom_exc::network::ExceptionCreateRequest & exc) {
        throw custom_exc::network::ExceptionCreateRequest(QString("Error: value code in constructor ClientRequestGetMsgChat is empty"),
                                                          1);
    }
    qint64 ClientRequestGetMsgChat::getNumMsg() noexcept
    {
        return this->numMsg;
    }
    QDataStream & operator<< (QDataStream & out,
                              const ClientRequestGetMsgChat & request) noexcept
    {
        out << request.requestsCode << request.numOperation << request.numMsg;
        return out;
    }
    QDataStream & operator>> (QDataStream & in,
                              ClientRequestGetMsgChat &request) noexcept
    {
        in >> request.requestsCode >> request.numOperation >> request.numMsg;
        return in;
    }

    ClientRequestGetFile::ClientRequestGetFile(const QString &code,
                                               const QString &idMsg)
    try : BaseClientRequest(code, NUM_OPERATION_GET_CHAT_FILE),
            idParentMsg(idMsg)
    {
        if (this->idParentMsg.isEmpty()) {
            throw custom_exc::network::ExceptionCreateRequest(QString("Error: value idMsg in constructor ClientRequestGetFile is empty"),
                                                              1);
        }
    }
    catch (custom_exc::network::ExceptionCreateRequest & exc) {
        throw custom_exc::network::ExceptionCreateRequest(QString("Error: value code in constructor ClientRequestGetFile is empty"),
                                                          1);
    }
    QString ClientRequestGetFile::getIdParentMsg() noexcept
    {
        return this->idParentMsg;
    }
    QDataStream & operator<< (QDataStream & out,
                              const ClientRequestGetFile & request) noexcept
    {
        out << request.requestsCode << request.numOperation << request.idParentMsg;
        return out;
    }
    QDataStream & operator>> (QDataStream & in,
                              ClientRequestGetFile &request) noexcept
    {
        in >> request.requestsCode >> request.numOperation >> request.idParentMsg;
        return in;
    }

    ClientRequestEndTransactionClient::ClientRequestEndTransactionClient(const QString& code)
    try : BaseClientRequest(code,NUM_OPERATION_END_TRANSACTION)
        {}
    catch(custom_exc::network::ExceptionCreateRequest & exc)
    {
        throw custom_exc::network::ExceptionCreateRequest(QString("Error: value code in constructor ClientRequestEndTransactionClient is empty"),
                                                          1);
    }
    QDataStream & operator<< (QDataStream & out,
                              const ClientRequestEndTransactionClient & request) noexcept
    {
        out << request.requestsCode << request.numOperation;
        return out;
    }
    QDataStream & operator>> (QDataStream & in,
                              ClientRequestEndTransactionClient &request) noexcept
    {
        in >> request.requestsCode >> request.numOperation;
        return in;
    }

    ClientRequestLogIn::ClientRequestLogIn(const QString & code,
                                           const QString & username,
                                           const QString & password,
                                           const bool flagReg)
    try : BaseClientRequest(code,NUM_OPERATION_LOG_IN),
            username(username),
            password(password),
            flagRegistration(flagReg)
    {
        if (this->username.isEmpty()){
            throw custom_exc::network::ExceptionCreateRequest(QString("Error: value username in constructor ClientRequestLogIn is empty"),
                                                              1);
        }
        if (this->password.isEmpty()) {
            throw custom_exc::network::ExceptionCreateRequest(QString("Error: value password in constructor ClientRequestLogIn is empty"),
                                                              1);
        }
    }
    catch(custom_exc::network::ExceptionCreateResponse & exc)
    {
        throw custom_exc::network::ExceptionCreateRequest(QString("Error: value code in constructor ClientRequestLogIn is empty"),
                                                          1);
    }
    QString ClientRequestLogIn::getUsername() noexcept
    {
        return this->username;
    }
    QString ClientRequestLogIn::getPassword() noexcept
    {
        return this->password;
    }
    bool ClientRequestLogIn::getFlagReg() noexcept
    {
        return this->flagRegistration;
    }

    QDataStream & operator<< (QDataStream & out,
                              const ClientRequestLogIn & request) noexcept
    {
        out << request.requestsCode <<request.numOperation << request.username << request.password << request.flagRegistration;
        return out;
    }
    QDataStream & operator>> (QDataStream & in,
                              ClientRequestLogIn &request) noexcept
    {
        in >> request.requestsCode >> request.numOperation >> request.username >> request.password >> request.flagRegistration;
        return in;
    }

    ClientRequestLogOut::ClientRequestLogOut(const QString& code)
    try : BaseClientRequest(code, NUM_OPERATION_LOG_OUT)
    {}
    catch(custom_exc::network::ExceptionCreateRequest & exc)
    {
        throw custom_exc::network::ExceptionCreateRequest(QString("Error: value code in constructor ClientRequestLogOut is empty"),
                                                          1);
    }
    QDataStream & operator<< (QDataStream & out,
                              const ClientRequestLogOut & request) noexcept
    {
        out << request.requestsCode << request.numOperation;
        return out;
    }
    QDataStream & operator>> (QDataStream & in,
                              ClientRequestLogOut &request) noexcept
    {
        in >> request.requestsCode >> request.numOperation;
        return in;
    }

    CLientRequestCount::CLientRequestCount(const QString & code,
                                                 const quint64 countMsgForRecv)
                                                 try : BaseClientRequest(code, NUM_OPERATION_GET_COUNT_MSG),
                                                 countMsg(countMsgForRecv)
    {
        if (this->countMsg < 0){
            throw custom_exc::network::ExceptionCreateRequest(QString("Error: value countMsgForRecv in constructor CLientRequestCount is less 0"),
                                                              1);
        }
    }
    catch (custom_exc::network::ExceptionCreateRequest & exc){
        throw custom_exc::network::ExceptionCreateRequest(QString("Error: value code in constructor CLientRequestCount is empty"),
                                                          1);
    }
    quint64 CLientRequestCount::getCountMsg() noexcept
    {
        return this->countMsg;
    }
    QDataStream &operator<< (QDataStream & out,
                            const CLientRequestCount & request) noexcept
    {
        out << request.requestsCode << request.numOperation << request.countMsg;
        return out;
    }
    QDataStream &operator>> (QDataStream & in,
                            CLientRequestCount &request) noexcept
    {
        in >> request.requestsCode >> request.numOperation >> request.countMsg;
        return in;
    }

    ClientRequestPostMsg::ClientRequestPostMsg(const QString & code, const QString & text)
    try : BaseClientRequest(code, NUM_OPERATION_POST_MSG),
                            textMsg(text)
    {
        if (this->textMsg.isEmpty()) {
            throw custom_exc::network::ExceptionCreateRequest(QString("Error: value text in constructor ClientRequestPostMsg is empty"),
                                                              1);
        }
    }
    catch (custom_exc::network::ExceptionCreateRequest & exc){
        throw custom_exc::network::ExceptionCreateRequest(QString("Error: value code in constructor ClientRequestPostMsg is empty"),
                                                          1);
    }
    QString ClientRequestPostMsg::getTextMsg() noexcept
    {
        return this->textMsg;
    }
    QDataStream &operator<< (QDataStream & out,
                            const ClientRequestPostMsg & request) noexcept
    {
        out << request.requestsCode << request.numOperation << request.textMsg;
        return out;
    }
    QDataStream &operator>> (QDataStream & in,
                            ClientRequestPostMsg &request) noexcept
    {
        in >> request.requestsCode >> request.numOperation >> request.textMsg;
        return in;
    }

    ClientRequestPostFileInfo::ClientRequestPostFileInfo(const QString & code,
                                                         const QString & fileName,
                                                         const quint64 countChunk)
    try : BaseClientRequest(code, NUM_OPERATION_POST_FILE_INFO),
          fileName(fileName),
          countChunk(countChunk)
    {
        if (this->fileName.isEmpty()) {
            throw custom_exc::network::ExceptionCreateRequest(QString("Error: value fileName in constructor ClientRequestPostFileInfo is empty"),
                                                              1);
        }
        if (this->countChunk <= 0) {
            throw custom_exc::network::ExceptionCreateRequest(QString("Error: value countChunk in constructor ClientRequestPostFileInfo is less or equils 0"),
                                                              2);
        }
    }
    catch (custom_exc::network::ExceptionCreateRequest & exc){
        throw custom_exc::network::ExceptionCreateRequest(QString("Error: value code in constructor ClientRequestPostFileInfo is empty"),
                                                          3);
    }
    QString ClientRequestPostFileInfo::getFileName() noexcept
    {
        return this->fileName;
    }
    quint64 ClientRequestPostFileInfo::getCountChunk() noexcept
    {
        return this->countChunk;
    }
    QDataStream &operator<< (QDataStream & out,
                            const ClientRequestPostFileInfo & request) noexcept
    {
        out << request.requestsCode << request.numOperation << request.fileName << request.countChunk;
        return out;
    }
    QDataStream &operator>> (QDataStream & in,
                            ClientRequestPostFileInfo &request) noexcept
    {
        in >> request.requestsCode >> request.numOperation >> request.fileName >> request.countChunk;
        return in;
    }

    ClientRequestPostFileChunk::ClientRequestPostFileChunk(const QString & code,
                                                           QByteArray & chunk)
    try : BaseClientRequest(code, NUM_OPERATION_POST_FILE_CHUNKS),
        chunk(chunk)
    {
        if (this->chunk.size() == 0) {
            throw custom_exc::network::ExceptionCreateRequest(QString("Error: value fileName in constructor ClientRequestPostFileChunk equils zero"),
                                                              1);
        }
    }
    catch (custom_exc::network::ExceptionCreateRequest & exc){
        throw custom_exc::network::ExceptionCreateRequest(QString("Error: value code in constructor ClientRequestPostFileChunk is empty"),
                                                          2);
    }
    QByteArray ClientRequestPostFileChunk::getChunk() noexcept
    {
        return this->chunk;
    }
    QDataStream &operator<< (QDataStream & out,
                            const ClientRequestPostFileChunk & request) noexcept
    {
        out << request.requestsCode << request.numOperation << request.chunk;
        return out;
    }
    QDataStream &operator>> (QDataStream & in,
                            ClientRequestPostFileChunk &request) noexcept
    {
        in >> request.requestsCode >> request.numOperation >> request.chunk;
        return in;
    }

    ClientRequestPostNewChat::ClientRequestPostNewChat(const QString & code,
                                                       const QString & username)
    try : BaseClientRequest(code, NUM_OPERATION_POST_FILE_CHUNKS),
        username(username)
    {
        if (this->username.isEmpty()) {
            throw custom_exc::network::ExceptionCreateRequest(QString("Error: value username in constructor ClientRequestPostNewChat equils zero"),
                                                              1);
        }
    }
    catch (custom_exc::network::ExceptionCreateRequest & exc){
        throw custom_exc::network::ExceptionCreateRequest(QString("Error: value code in constructor ClientRequestPostNewChat is empty"),
                                                          2);
    }

    QString ClientRequestPostNewChat::getUsername() noexcept
    {
        return this->username;
    }
    QDataStream &operator<< (QDataStream & out,
                            const ClientRequestPostNewChat & request) noexcept
    {
        out << request.requestsCode << request.numOperation << request.username;
        return out;
    }
    QDataStream &operator>> (QDataStream & in,
                            ClientRequestPostNewChat &request) noexcept
    {
        in >> request.requestsCode >> request.numOperation >> request.username;
        return in;
    }
}

QString network::units::UniqueNameGenerator::generateId() noexcept
{
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}
QString network::units::UniqueNameGenerator::generateFileName(const QString & extension) noexcept {
    QString id = generateId();

    // Если расширение пустое — возвращаем только UUID
    if (extension.isEmpty()) {
        return id;
    }
    // Убираем точку в начале, если пользователь передал ".png"
    QString ext = extension;
    if (ext.startsWith('.')) {
        ext = ext.mid(1);
    }
    // Формат: <uuid>.<extension>
    return id + "." + ext;
}
QString network::units::UniqueNameGenerator::getExtensionFromFileName(const QString& filename) noexcept {
    // 1. Пустое имя — нет расширения
    if (filename.isEmpty()) {
        return QString();
    }

    // 2. Находим последнюю точку
    int lastDot = filename.lastIndexOf('.');

    // 3. Нет точки — нет расширения
    if (lastDot == -1) {
        return QString();
    }

    // 4. Точка в начале (скрытый файл, например ".gitignore")
    //    или точка в конце ("file.") — нет расширения
    if (lastDot == 0 || lastDot == filename.length() - 1) {
        return QString();
    }

    // 5. Извлекаем часть после точки
    return filename.mid(lastDot + 1);
}

network::units::RChat::RChat(models::Chat * chat,
                             database::DatabaseManager * dbManager,
                             const QString & filesDir,
                             const QString userName1,
                             const QString userName2) noexcept
                            : IChat(),
                              infoChat(chat),
                              dbManager(dbManager),
                              user1FlagOnline(false),
                              user2FlagOnline(false),
                              filesDir(filesDir),
                              user1Name(userName1),
                              user2Name(userName2)
{}
QString network::units::RChat::getAnotherUserId(const QString & idUser) noexcept
{
    QString idAnotherUser;
    if (idUser == this->infoChat->idUser1) {
        idAnotherUser = this->infoChat->idUser2;
    }
    else {
        idAnotherUser = this->infoChat->idUser1;
    }
    return idAnotherUser;
}
QString network::units::RChat::getIdChat() noexcept
{
    return this->infoChat->id;
}
QString network::units::RChat::getIdUser1() noexcept
{
    return this->infoChat->idUser1;
}
QString network::units::RChat::getIdUser2() noexcept
{
    return this->infoChat->idUser2;
}
qint64 network::units::RChat::getCountMsg() noexcept
{
    return this->infoChat->countMsg;
}
bool network::units::RChat::isOwner(const QString & idUser) noexcept
{
    if (idUser == this->infoChat->idUser1 || idUser == this->infoChat->idUser2) {
        return true;
    }
    else {
        return false;
    }
}
QString network::units::RChat::getUsername(const QString &idUser) {
    if (idUser == this->infoChat->idUser1) {
        return this->user1Name;
    }
    if (idUser == this->infoChat->idUser2) {
        return this->user2Name;
    }
    throw custom_exc::network::ExceptionChat(QString("RChat::getUsername(). Param idUser does not owner"), 1);
}
bool network::units::RChat::getStatusUser(const QString & idUser)
{
    if (idUser == this->infoChat->idUser1)
    {
        return this->user1FlagOnline.load(std::memory_order_acquire);
    }
    if (idUser == this->infoChat->idUser2){
        return this->user2FlagOnline.load(std::memory_order_acquire);
    }
    throw custom_exc::network::ExceptionChat(QString("RChat::getStatusUser(). Param idUser does not owner"), 1);
}

void network::units::RChat::setStatusUser(const QString & idUser,
                                          bool statusOnline)
{
    if (idUser == this->infoChat->idUser1)
    {
        this->user1FlagOnline.store(statusOnline, std::memory_order_release);
    }
    if (idUser == this->infoChat->idUser2){
        this->user2FlagOnline.store(statusOnline, std::memory_order_release);
    }
    throw custom_exc::network::ExceptionChat(QString("RChat::setStatusUser(). Param idUser does not owner"), 2);
}

QList<models::Message *> network::units::RChat::getAllMsgChat()
{
    try {
        return this->dbManager->getAllMsgsByChatId(this->infoChat->id);
    }
    catch (custom_exc::database::ExceptionDateBase & excDB)
    {
        throw excDB;
    }
}
QList<models::Message *> network::units::RChat::getMsgsIndexFrom(const quint64 beginIndex)
{
    try {
        return this->dbManager->getMsgsByChatIdIndexFrom(this->infoChat->id,
                                                         beginIndex);
    }
    catch (custom_exc::database::ExceptionDateBase & excDB)
    {
        throw excDB;
    }
}
models::Message * network::units::RChat::addMsg(const QString & idUser,
                                                const QString & textMsg,
                                                bool isFile)
{
    QString idAnotherUser;
    if (idUser != this->infoChat->idUser1 && idUser != this->infoChat->idUser2) {
        throw custom_exc::network::ExceptionChat(QString("RChat::addMsg(). Param idUser does not owner"), 3);
    }
    idAnotherUser = this->getAnotherUserId(idUser);
    try {
        models::Message * msg = this->dbManager->addMsg(network::units::UniqueNameGenerator::generateId(),
                                                        this->infoChat->id,
                                                        idUser,
                                                        idAnotherUser,
                                                        textMsg,
                                                        this->infoChat->countMsg,
                                                        false,
                                                        0);
        this->infoChat->countMsg++;
        this->dbManager->setCountMsgInChatByChatId(this->infoChat->id,
                                                   this->infoChat->countMsg);
        return msg;
    }
    catch (custom_exc::database::ExceptionDateBase & excDB)
    {
        throw excDB;
    }
}
models::Message * network::units::RChat::addFile(const QString & idUser,
                                                 const QString & textMsg,
                                                 QList<models::FileChunk *> chunks,
                                                 quint64 fileSize)
{
    QString idMsg;
    QString fileExtension;
    QString idAnotherUser;
    QString localFilePath;
    if (idUser != this->infoChat->idUser1 && idUser != this->infoChat->idUser2) {
        throw custom_exc::network::ExceptionChat(QString("RChat::addFile(). Param idUser does not owner"), 3);
    }
    idAnotherUser = this->getAnotherUserId(idUser);
    fileExtension = network::units::UniqueNameGenerator::getExtensionFromFileName(textMsg);
    if (fileExtension.isEmpty()) {
        throw custom_exc::network::ExceptionChat(QString("RChat::addFile(). Param textMsg is unvalid filename"), 3);
    }
    localFilePath = this->filesDir + network::units::UniqueNameGenerator::generateFileName(fileExtension);
    database::FileManager file = database::FileManager(localFilePath);
    try {
        file.saveFileFromFileChunks(chunks);
    }
    catch (custom_exc::database::ExceptionFile & excFile){
        throw excFile;
    }
    idMsg = network::units::UniqueNameGenerator::generateId();
    try {
        this->dbManager->addMsgFile(network::units::UniqueNameGenerator::generateId(),
                                    localFilePath,
                                    idMsg,
                                    this->infoChat->id,
                                    idUser,
                                    idAnotherUser,
                                    textMsg,
                                    this->infoChat->countMsg,
                                    fileSize);
        this->infoChat->countMsg++;
        this->dbManager->setCountMsgInChatByChatId(this->infoChat->id,
                                                   this->infoChat->countMsg);
        models::Message * msg = this->dbManager->getMsgById(idMsg);
        return msg;
    }
    catch (custom_exc::database::ExceptionDateBase & excDB)
    {
        throw excDB;
    }
}
QList<models::FileChunk*> network::units::RChat::getFile (const QString &idUser,
                                                          const QString &idMsg)
{
    models::File * fileModels = nullptr;
    QList<models::FileChunk*> chunks;
    if (idUser != this->infoChat->idUser1 && idUser != this->infoChat->idUser2) {
        throw custom_exc::network::ExceptionChat(QString("RChat::getFile(). Param idUser does not owner"), 3);
    }
    try {
        fileModels = this->dbManager->getFileByMsgId(idMsg);
        database::FileManager file(fileModels->localPathFile);
        chunks = file.getChunksFromFile(network::transmitted_objects::MAX_SIZE_BYTE_FILE);
        models::deleteModel(fileModels);
        return chunks;
    }
    catch (custom_exc::database::ExceptionDateBase & excDB) {
        models::deleteModel(fileModels);
        throw excDB;
    }
    catch (custom_exc::database::ExceptionFile & excFile) {
        throw excFile;
    }
}
network::units::RChat::~RChat()
{
    models::deleteModel(this->infoChat);
}

network::units::RChatsController::RChatsController(database::DatabaseManager * dbManage,
                                                   const QString & filesPathDir) noexcept
                                                   : network::units::IChatsController(),
                                                     dbManager(dbManage),
                                                     filesPathDir(filesPathDir)
{}
void network::units::RChatsController::addUnitInChatsByIdUser(const QString & userId,
                                                              network::units::RChat * unit) noexcept
{
    if (!this->chatsByIdUser.contains(userId)) {
        chatsByIdUser.insert(userId,
                             QList<network::units::RChat *>());
    }
    chatsByIdUser.value(userId).append(unit);
}
void network::units::RChatsController::init() {
    QList <models::Chat *> modelsChat;
    models::User * modelUser1 = nullptr;
    models::User * modelUser2 = nullptr;
    try {
        modelsChat = this->dbManager->getAllChat();
    }
    catch (custom_exc::database::ExceptionDateBase & excDB) {
        throw excDB;
    }
    for (auto iter = modelsChat.begin(); iter !=modelsChat.end(); iter++) {
        models::Chat * model = *iter;
        try {
            modelUser1 = this->dbManager->getUserById(model->idUser1);
            modelUser2 = this->dbManager->getUserById(model->idUser2);
        }
        catch (custom_exc::database::ExceptionDateBase & excDB) {
            models::deleteModel(modelUser1);
            models::deleteModel(modelUser2);
            throw excDB;
        }
        network::units::RChat * unit = new network::units::RChat(model,
                                                                this->dbManager,
                                                                this->filesPathDir,
                                                                modelUser1->username,
                                                                modelUser2->username);
        this->addUnitInChatsByIdUser(model->idUser1,
                                     unit);
        this->addUnitInChatsByIdUser(model->idUser2,
                                     unit);
        models::deleteModel(modelUser1);
        models::deleteModel(modelUser2);
    }
}
network::units::RChatsController::~RChatsController()
{
    for (auto iter = this->chatsByIdUser.begin(); iter != chatsByIdUser.end(); iter++) {
        auto iterListBegin = iter.value().begin();
        auto iterListEnd = iter.value().end();
        for (; iterListBegin != iterListEnd; iterListBegin++) {
            models::deleteModel(*iterListBegin);
        }
    }
}

network::units::IChat* network::units::RChatsController::addChat(const QString & idCreator,
                                                                 const QString & userNameAnotherUser)
{
    models::User * thisUser = nullptr;
    models::User * anotherUser = nullptr;
    network::units::RChat * unitChat = nullptr;
    models::Chat * modelChat = nullptr;
    try {
        thisUser = this->dbManager->getUserById(idCreator);
        anotherUser = this->dbManager->getUserByUsername(userNameAnotherUser);
        if (thisUser == nullptr) {
            models::deleteModel(anotherUser);
            throw custom_exc::network::ExceptionChatContorller(QString("RChatsController::addChat(). A user with param idCreator does not exist."),
                                                               1);
        }
        if (anotherUser == nullptr){
            models::deleteModel(thisUser);
            throw custom_exc::network::ExceptionChatContorller(QString("RChatsController::addChat(). A user with this username does not exist."),
                                                               2);
        }
        if (anotherUser->id == idCreator) {
            models::deleteModel(thisUser);
            models::deleteModel(anotherUser);
            throw custom_exc::network::ExceptionChatContorller(QString("RChatsController::addChat(). It is impossible to create a chat with yourself."),
                                                               3);
        }
        modelChat = this->dbManager->addChat(network::units::UniqueNameGenerator::generateId(),
                                             idCreator,
                                             anotherUser->id);

        network::units::RChat * unit = new network::units::RChat(modelChat,
                                                                 this->dbManager,
                                                                 this->filesPathDir,
                                                                 thisUser->username,
                                                                 anotherUser->username);
        this->addUnitInChatsByIdUser(idCreator,
                                     unit);
        this->addUnitInChatsByIdUser(anotherUser->id,
                                     unit);
        models::deleteModel(thisUser);
        models::deleteModel(anotherUser);
        models::deleteModel(modelChat);
        return unit;
    }
    catch (custom_exc::database::ExceptionDateBase & excDB) {
        models::deleteModel(thisUser);
        models::deleteModel(anotherUser);
        throw excDB;
    }
}

QList<network::units::IChat *> network::units::RChatsController::getAllChatsByUserId(const QString & idUser)
{
    QList<network::units::IChat *> listChats = QList<network::units::IChat *>();
    if (this->chatsByIdUser.contains(idUser))
    {
        throw custom_exc::network::ExceptionChatContorller(QString("RChatsController::getAllChatsByUserId(). This idUser does not exist."),
                                                           4);
    }
    return listChats;
}

network::units::RClientAuthController::RClientAuthController(database::DatabaseManager * dbManager)
                                                            : dbManager(dbManager)
{}

models::User * network::units::RClientAuthController::getInfoByUsername(const QString & username)
{
    models::User * modelUser = nullptr;
    try {
        modelUser = this->dbManager->getUserByUsername(username);
        if (modelUser == nullptr) {
            throw custom_exc::network::ExceptionAuth(QString("RClientAuthController::getInfoByUsername. User does not exist"), 2);
        }
        return modelUser;
    }
    catch (custom_exc::database::ExceptionDateBase & excDb) {
        throw excDb;
    }
}
models::User * network::units::RClientAuthController::createUser(const QString &username,
                                                                 const QString &password)
{
    models::User * modelUser = nullptr;
    try {
        modelUser = this->dbManager->getUserByUsername(username);
        if (modelUser != nullptr) {
            models::deleteModel(modelUser);
            throw custom_exc::network::ExceptionAuth(QString("RClientAuthController::createUser().This username is unavaible"),
                                                     1);
        }
        modelUser = this->dbManager->addUser(network::units::UniqueNameGenerator::generateId(),
                                 username,
                                 password);
        return modelUser;
    }
    catch (custom_exc::database::ExceptionDateBase & excDb) {
        throw excDb;
    }
}

network::units::IClientWorker::IClientWorker()
                                            : QThread()
{}

network::units::RClientWorker::RClientWorker(QTcpSocket * socket,
                                             network::units::IClientAuthController * authController,
                                             network::units::IChatsController* chatsController)
    : infoUser(nullptr),
    clientSocket(socket),
    chatsController(chatsController)
{
    this->flagLogIn.store(false);
    this->flagRun.store(true);
    this->chatsById = QHash<QString, network::units::IChat *>();
}
network::units::RClientWorker::~RClientWorker()
{
    this->stop();
}

void network::units::RClientWorker::loadChats()
{
    QList<network::units::IChat *> unitsChat;
    {
        QMutexLocker locker(&this->chatsController->mutexChats);
        try {
            unitsChat = chatsController->getAllChatsByUserId(this->infoUser->id);
        }
        catch (custom_exc::database::ExceptionDateBase & excDb){
            throw custom_exc::network::ExceptionClientWorker(QString("RClientWorker::RClientWorker(). Error: Failed to retrieve the list of chats due to database errors." +
                                                                     excDb.getMsg()),
                                                             1);
        }
    }
    for (auto iter = unitsChat.begin(); iter != unitsChat.end(); iter++) {
        network::units::IChat * unitChat = *iter;
        unitChat->setStatusUser(this->infoUser->id,
                                true);
        chatsById.insert(unitChat->getIdChat(),
                         unitChat);
    }
}

template <typename TypeTransactionObj>
void network::units::RClientWorker::sendObj(TypeTransactionObj *& obj)
{
    try {
        this->sendFrame(network::transmitted_objects::NetworkSerializerAndDeleter::serialize(*obj));
    }
    catch (custom_exc::network::ExceptionClientWorker & exc) {
        throw exc;
    }
}

template <typename TypeTransactionObj>
void network::units::RClientWorker::recvObj(TypeTransactionObj *& obj)
{
    QByteArray bytesObj;
    try {
        bytesObj = this->recvFrame();
        bool flagGood = network::transmitted_objects::NetworkSerializerAndDeleter::deserialize(bytesObj,
                                                                                               *obj);
        if (flagGood == false) {
            // ошибка при дисериализации
            throw custom_exc::network::ExceptionClientWorker(QString("RClientWorker::recvObj(). Error with deserialize obj"),
                                                                     1);
        }
    }
    catch (custom_exc::network::ExceptionClientWorker & exc) {
        throw exc;
    }
}


QString network::units::RClientWorker::createSessionCode() noexcept
{
    return network::units::UniqueNameGenerator::generateId();
}
bool network::units::RClientWorker::isValidAccessCode(const QString &code) noexcept
{
    if (code == this->currentAccessCode) {
        return true;
    }
    return false;
}
void network::units::RClientWorker::deleteMsg(QList<models::Message *> msgs) noexcept
{
    for (quint64 i = 0; i < msgs.size(); i++) {
        models::deleteModel(msgs[i]);
    }
}
void network::units::RClientWorker::deleteFileChunk(QList<models::FileChunk *> chunks) noexcept
{
    for (quint64 i = 0; i < chunks.size(); i++){
        models::deleteModel(chunks[i]);
    }
}

void network::units::RClientWorker::sendFrame(const QByteArray &payload)
{
    if (this->clientSocket->state()!= QAbstractSocket::ConnectedState) {
        // сокет мертв
        throw custom_exc::network::ExceptionClientWorker(QString("RClientWorker::sendFrame(). Error: socket is closed"),
                                                         1);
    }

    QByteArray frame;
    QDataStream out(&frame,
                    QIODevice::WriteOnly);
    out.setVersion(network::transmitted_objects::NetworkSerializerAndDeleter::VERSION_QDATASTREAM);
    out.setByteOrder(QDataStream::BigEndian);
    out << quint32(payload.size());
    frame.append(payload);

    const qint64 written = this->clientSocket->write(frame);
    if (written < 0) {
        // сокет мертв
        throw custom_exc::network::ExceptionClientWorker(QString("RClientWorker::sendFrame(). Error: count written byte is less 0"),
                                                         1);
    }

    if (!clientSocket->waitForBytesWritten(network::units::TIMEOUT_RESPONSE)) {
        // достигнут таймаут
        throw custom_exc::network::ExceptionClientWorker(QString("RClientWorker::sendFrame(). Error: timeout"),
                                                         2);
    };
}

QByteArray network::units::RClientWorker::recvFrame()
{
    while (this->recvBytesBuffer.size() < int(sizeof(quint32))) {
        if (!this->clientSocket->waitForReadyRead(network::units::TIMEOUT_RESPONSE)) {
            // разрыв соединения или таймаут
            throw custom_exc::network::ExceptionClientWorker(QString("RClientWorker::recvFrame(). Error: timeout or close coonection"),
                                                             1);
        }
    }
    QDataStream in(this->recvBytesBuffer.left(sizeof(quint32)));
    in.setVersion(network::transmitted_objects::NetworkSerializerAndDeleter::VERSION_QDATASTREAM);
    in.setByteOrder(QDataStream::BigEndian);
    quint32 size = 0;
    in >> size;
    if (size == 0 || size> network::transmitted_objects::NetworkSerializerAndDeleter::MAX_FRAME_SIZE){
        // некорректный размер
        throw custom_exc::network::ExceptionClientWorker(QString("RClientWorker::recvFrame(). Error: unvalid frame size"),
                                                         2);
    }
    while (this->recvBytesBuffer.size() < int(sizeof(quint32)) + int(size)) {
        if (!clientSocket->waitForReadyRead(network::units::TIMEOUT_RESPONSE)) {
            throw custom_exc::network::ExceptionClientWorker(QString("RClientWorker::recvFrame(). Error: timeout"),
                                                             3);
        }
        this->recvBytesBuffer.append(clientSocket->readAll());
    }
    QByteArray payload = this->recvBytesBuffer.mid(sizeof(quint32), size);
    this->recvBytesBuffer.remove(0, sizeof(quint32) + size);
    return payload;
}
void network::units::RClientWorker::printMsgErr(const QString msgErr) noexcept
{
    QString information;
    information = "INFO\n";
    information += "client " + this->infoUser->username + " with id: " + this->infoUser->id + "\n";
    information += "\t" + msgErr + "\n";
    information += "\t" + QDateTime::currentDateTime().toString();
    cmd_writer::CmdWriter::writeMsg(information);
}
void network::units::RClientWorker::getNewChats()
{
    QList<network::units::IChat *> newListChats;
    {
        QMutexLocker lockerChatsConroller(&this->chatsController->mutexChats);
        try {
            newListChats = this->chatsController->getAllChatsByUserId(this->infoUser->id);
        }
        catch (custom_exc::database::ExceptionDateBase & excDb) {
            throw excDb;
        }
    }
    if (newListChats.size() > this->chatsById.size()) {
        quint64 diffCount = newListChats.size() - this->chatsById.size();
        for (int i = newListChats.size() - 1 - diffCount; i < newListChats.size(); i++) {
            this->chatsById.insert(newListChats[i]->getIdChat(),
                                   newListChats[i]);
        }
    }
}
void network::units::RClientWorker::sendInitTransactionsSession()
{
    QString requestCode = this->createSessionCode();
    network::transmitted_objects::ServerRequestInitTransactionClient * obj = nullptr;
    try{
        obj = new network::transmitted_objects::ServerRequestInitTransactionClient(requestCode);
        this->sendObj(obj);
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork){
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
    catch (custom_exc::network::ExceptionCreateResponse & excResponse) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excResponse;
    }
    this->currentAccessCode = requestCode;
    network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
}
void network::units::RClientWorker::sendCountChats()
{
    qsizetype currentCountChats = this->chatsById.size();
    network::transmitted_objects::ServerResponseCount * obj;
    try{
        obj = new network::transmitted_objects::ServerResponseCount(currentCountChats);
        this->sendObj(obj);
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork){
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
    catch (custom_exc::network::ExceptionCreateResponse & excResponse){
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excResponse;
    }
    network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
}
void network::units::RClientWorker::sendInfoChat()
{
    QString anotherUserId;
    QString nameCopyist;
    QString statusCopyist;
    quint64 countMsg;

    network::transmitted_objects::ServerResponseChatInfo * obj = nullptr;
    anotherUserId = this->currentUpdateChat->getAnotherUserId(this->infoUser->id);

    try {
        nameCopyist = this->currentUpdateChat->getUsername(anotherUserId);
        if (this->currentUpdateChat->getStatusUser(anotherUserId)) {
            statusCopyist = network::transmitted_objects::STATUS_ONLINE_COPYIST;
        }
        else {
            statusCopyist = network::transmitted_objects::STATUS_OFFLINE_COPYIST;
        }
        countMsg = this->currentUpdateChat->getCountMsg();
        obj = new network::transmitted_objects::ServerResponseChatInfo(nameCopyist,
                                                                       statusCopyist,
                                                                       countMsg);
        this->sendObj(obj);
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
    }
    catch (custom_exc::database::ExceptionDateBase & excDb){
        throw excDb;
    }
    catch (custom_exc::network::ExceptionCreateResponse & excInitTransObj)
    {
        throw excInitTransObj;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
}

quint64 network::units::RClientWorker::recvCountMsgForSend()
{
    quint64 countMsg;
    network::transmitted_objects::CLientRequestCount * obj = nullptr;
    try {
        obj = new network::transmitted_objects::CLientRequestCount(QString("1"),
                                                                   0);
        this->recvObj(obj);
    }
    catch (custom_exc::network::ExceptionCreateRequest & excRequest) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excRequest;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork){
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
    if (!this->isValidAccessCode(obj->getRequestCode())) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionAccess(QString("RClientWorker::recvCountMsgForSend(). Error: access code is unvalid."),
                                                   1);
    }
    if (obj->getCountMsg() < 0) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionAccess(QString("RClientWorker::recvCountMsgForSend(). Error: count msg for send is less zero."),
                                                   2);
    }
    if (obj->getCountMsg() > this->currentUpdateChat->getCountMsg()) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionAccess(QString("RClientWorker::recvCountMsgForSend(). Error: count msg for send is more avaible msgs'es count."),
                                                   3);
    }
    countMsg = obj->getCountMsg();
    network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
    return countMsg;
}
quint64 network::units::RClientWorker::recvNumberMsgForSend()
{
    quint64 numberMsg;
    network::transmitted_objects::ClientRequestGetMsgChat * obj = nullptr;
    try {
        obj = new network::transmitted_objects::ClientRequestGetMsgChat(QString("1"),
                                                                        1);
        this->recvObj(obj);
    }
    catch (custom_exc::network::ExceptionCreateRequest & excRequest) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excRequest;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
    if (!this->isValidAccessCode(obj->getRequestCode())) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionAccess(QString("RClientWorker::recvNumberMsgForSend(). Error: access code is unvalid."),
                                                   1);
    }
    if (obj->getNumMsg() < 0) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionAccess(QString("RClientWorker::recvNumberMsgForSend(). Error: number msg for send is less zero."),
                                                   2);
    }
    if (obj->getNumMsg() >= this->currentUpdateChat->getCountMsg()) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionAccess(QString("RClientWorker::recvNumberMsgForSend(). Error: number msg for send is more last msg's index in chat."),
                                                   3);
    }
    numberMsg = obj->getNumMsg();
    network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
    return numberMsg;
}

void network::units::RClientWorker::sendMsg(models::Message * modelMsg)
{
    QString nameOwner;
    QString statusReadMsg;
    if (modelMsg->isReaded == true) {
        statusReadMsg = network::transmitted_objects::STATUS_READED_MSG;
    }
    else {
        statusReadMsg = network::transmitted_objects::STATUS_UNREADED_MSG;
    }
    network::transmitted_objects::ServerResponseMsgChat * obj = nullptr;
    try {
        nameOwner = this->currentUpdateChat->getUsername(modelMsg->owner);
        obj = new network::transmitted_objects::ServerResponseMsgChat(modelMsg->text_msg,
                                                                      statusReadMsg,
                                                                      nameOwner,
                                                                      modelMsg->createdAt.toString(),
                                                                      modelMsg->id,
                                                                      modelMsg->isFile);
        this->sendObj(obj);
    }
    catch (custom_exc::database::ExceptionDateBase & excDb) {
        throw excDb;
    }
    catch (custom_exc::network::ExceptionCreateResponse & excResponse) {
        throw excResponse;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
}

quint64 network::units::RClientWorker::recvCountFilesForSend()
{
    quint64 countFiles;
    network::transmitted_objects::CLientRequestCount * obj = nullptr;
    try {
        obj = new network::transmitted_objects::CLientRequestCount(QString("1"),
                                                                   0);
        this->recvObj(obj);
    }
    catch (custom_exc::network::ExceptionCreateRequest & excRequest) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excRequest;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork){
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
    if (!this->isValidAccessCode(obj->getRequestCode())) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionAccess(QString("RClientWorker::recvCountFilesForSend(). Error: access code is unvalid."),
                                                   1);
    }
    if (obj->getCountMsg() < 0) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionAccess(QString("RClientWorker::recvCountFilesForSend(). Error: count msg for send is less zero."),
                                                   2);
    }
    countFiles = obj->getCountMsg();
    network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
    return countFiles;
}
QString network::units::RClientWorker::recvIdFileForSend()
{
    QString idMsgForSendFile;
    network::transmitted_objects::ClientRequestGetFile * obj = nullptr;
    try {
        obj = new network::transmitted_objects::ClientRequestGetFile(QString("1"),
                                                                     QString("1"));
        this->recvObj(obj);
    }
    catch (custom_exc::network::ExceptionCreateRequest & excRequest) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excRequest;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork){
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
    if (!this->isValidAccessCode(obj->getRequestCode())) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionAccess(QString("RClientWorker::recvIdFileForSend(). Error: access code is unvalid."),
                                                   1);
    }
    idMsgForSendFile = obj->getIdParentMsg();
    network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
    return idMsgForSendFile;
}

void network::units::RClientWorker::sendFileChunk(models::FileChunk * chunk)
{
    network::transmitted_objects::ServerResponseFileChunk * obj = nullptr;
    try {
        obj = new network::transmitted_objects::ServerResponseFileChunk(chunk->data);
        this->sendObj(obj);
    }
    catch (custom_exc::database::ExceptionDateBase & excDb) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excDb;
    }
    catch (custom_exc::network::ExceptionCreateResponse & excResponse) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excResponse;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
    network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
}

void network::units::RClientWorker::sendCountChunksInFile(quint64 countChunk){
    network::transmitted_objects::ServerResponseCount  * obj = nullptr;
    try {
        obj = new network::transmitted_objects::ServerResponseCount(countChunk);
        this->sendObj(obj);
    }
    catch (custom_exc::network::ExceptionCreateResponse & excResponse) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excResponse;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
    network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
}

quint64 network::units::RClientWorker::recvCountMsgForRecv()
{
    quint64 countMsg;
    network::transmitted_objects::CLientRequestCount * obj = nullptr;
    try {
        obj = new network::transmitted_objects::CLientRequestCount(QString("1"),
                                                                   0);
        this->recvObj(obj);
    }
    catch (custom_exc::network::ExceptionCreateRequest & excRequest) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excRequest;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork){
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
    if (!this->isValidAccessCode(obj->getRequestCode())) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionAccess(QString("RClientWorker::recvCountFilesForSend(). Error: access code is unvalid."),
                                                   1);
    }
    if (obj->getCountMsg() < 0) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionAccess(QString("RClientWorker::recvCountFilesForSend(). Error: count msg for send is less zero."),
                                                   2);
    }
    countMsg = obj->getCountMsg();
    network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
    return countMsg;
}

QString network::units::RClientWorker::recvMsg()
{
    QString textMsg;
    network::transmitted_objects::ClientRequestPostMsg * obj = nullptr;
    try {
        obj = new network::transmitted_objects::ClientRequestPostMsg(QString("1"),
                                                                     QString("2"));
        this->recvObj(obj);
    }
    catch (custom_exc::network::ExceptionCreateRequest & excRequest) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excRequest;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork){
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
    if (!this->isValidAccessCode(obj->getRequestCode())) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionAccess(QString("RClientWorker::recvMsg(). Error: access code is unvalid."),
                                                   1);
    }
    if (obj->getTextMsg().isEmpty()) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionAccess(QString("RClientWorker::recvMsg(). Error: msg is empty."),
                                                   2);
    }
    textMsg = obj->getTextMsg();
    network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
    return textMsg;
}

quint64 network::units::RClientWorker::recvCountFilesForRecv() {
    quint64 countFiles;
    network::transmitted_objects::CLientRequestCount * obj = nullptr;
    try {
        obj = new network::transmitted_objects::CLientRequestCount(QString("1"),
                                                                   0);
        this->recvObj(obj);
    }
    catch (custom_exc::network::ExceptionCreateRequest & excRequest) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excRequest;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork){
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
    if (!this->isValidAccessCode(obj->getRequestCode())) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionAccess(QString("RClientWorker::recvCountFilesForRecv(). Error: access code is unvalid."),
                                                   1);
    }
    if (obj->getCountMsg() < 0) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionAccess(QString("RClientWorker::recvCountFilesForRecv(). Error: count msg for send is less zero."),
                                                   2);
    }
    countFiles = obj->getCountMsg();
    network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
    return countFiles;
}

QPair<QString, quint64> network::units::RClientWorker::recvFileInfo()
{
    QPair<QString, quint64> pairFileNameAndCountChunk;
    network::transmitted_objects::ClientRequestPostFileInfo * obj = nullptr;
    try {
        obj = new network::transmitted_objects::ClientRequestPostFileInfo(QString("1"),
                                                                      QString("2"),
                                                                      1);
        this->recvObj(obj);
    }
    catch (custom_exc::network::ExceptionCreateRequest & excRequest) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excRequest;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork){
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
    if (obj->getFileName().isEmpty() ) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionClientWorker(QString("RClientWorker::recvFileInfo(). Error: fileName is empty."),
                                                         2);
    }
    if (obj->getCountChunk() <= 0) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionClientWorker(QString("RClientWorker::recvFileInfo(). Error: countChunk is less or equils 0."),
                                                         3);
    }
    pairFileNameAndCountChunk.first = obj->getFileName();
    pairFileNameAndCountChunk.second = obj->getCountChunk();
    network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
    return pairFileNameAndCountChunk;
}
QByteArray network::units::RClientWorker::recvFileChunk()
{
    QByteArray chunkFile;
    network::transmitted_objects::ClientRequestPostFileChunk * obj = nullptr;
    try {
        obj = new network::transmitted_objects::ClientRequestPostFileChunk(QString("1"),
                                                                           chunkFile);
        this->recvObj(obj);
    }
    catch (custom_exc::network::ExceptionCreateRequest & excRequest) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excRequest;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork){
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
    if (obj->getChunk().size() == 0) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionClientWorker(QString("RClientWorker::recvFileChunk(). Error: chunkSize is zero"),
                                                         3);
    }
    chunkFile = obj->getChunk();
    network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
    return chunkFile;
}

void network::units::RClientWorker::oneSessionChat()
{
    QMutexLocker lokerChat(&this->currentUpdateChat->mutexChat);
    quint64 countMsgForSend;
    quint64 numberMsgForSend;
    quint64 countFilesForSend;
    quint64 countChunksInFile;
    QString idMsgForSendFile;
    quint64 countMsgForRecv;
    QString textMsg;
    quint64 countFilesForRecv;
    try {
        this->currentUpdateChat->setStatusUser(this->infoUser->id,
                                               true);
        // отпрвака информации о чате
        this->sendInfoChat();
        // получнение количества сообщений для отправки
        countMsgForSend = this->recvCountMsgForSend();
        // если нужно отправить все чаты
        if (countMsgForSend == this->currentUpdateChat->getCountMsg()){
            this->msgsForSend = this->currentUpdateChat->getAllMsgChat();
        }
        // если только новые
        else {
            // fatal ERROR если beginIndex < 0 (НЕ ОБРАБОТАН)
            quint64 beginIndex = this->currentUpdateChat->getCountMsg() - countMsgForSend;
            this->msgsForSend = this->currentUpdateChat->getMsgsIndexFrom(beginIndex);
        }
        for (quint64 i = 0; i < countMsgForSend; i++) {
            // получение индекса сообщения для отправки
            numberMsgForSend = this->recvNumberMsgForSend();
            // fatal ERROR если numberMsgForSend < 0 или > max (НЕ ОБРАБОТАН)
            // отправка сообщения по полученному индексу
            this->sendMsg(this->msgsForSend[i]);
        }
        this->deleteMsg(this->msgsForSend);
        this->fileChunks = QList<models::FileChunk *>();
        // получение количества файлов для отправки
        countFilesForSend = this->recvCountFilesForSend();
        for (quint64 i = 0; i < countFilesForSend; i++) {
            // получение айди файла для отправки
            idMsgForSendFile = this->recvIdFileForSend();
            this->currentUpdateChat->getFile(this->infoUser->id,
                                             idMsgForSendFile);
            // отправка количества чанков файла
            this->sendCountChunksInFile(this->fileChunks.size());
            for (quint64 i = 0; i < this->fileChunks.size(); i++) {
                // получение индекса отправляемоего ЧАНКА
                quint64 indexChunk = this->recvNumberMsgForSend();
                // отправка чанка соотествуеющего индексу
                this->sendFileChunk(this->fileChunks[i]);
            }
            this->deleteFileChunk(this->fileChunks);
            this->fileChunks = QList<models::FileChunk *>();
        }
        // получение новых сообщений
        countMsgForRecv = this->recvCountMsgForRecv();
        // FATAL_ERROR, если количество countMsgForRecv < 0
        for (quint64 i = 0; i < countMsgForRecv; i++) {
            textMsg = this->recvMsg();
            this->msg = this->currentUpdateChat->addMsg(this->infoUser->id,
                                                  textMsg,
                                                  false);
            this->sendMsg(this->msg);
            models::deleteModel(this->msg);
        }
        // получение новых файлов
        countFilesForRecv = this->recvCountFilesForRecv();
        // FATAL_ERROR, если countFilesForRecv < 0
        for (quint64 i = 0; i < countFilesForRecv; i++) {
            // получение инфы о файле
            QPair<QString, quint64> PairfileNameAndCountChunks = this->recvFileInfo();
            for (quint64 i= 0; i < PairfileNameAndCountChunks.second; i++) {
                QByteArray chunk = this->recvFileChunk();
                models::FileChunk * modelChunk = new models::FileChunk;
                modelChunk->numberChunk = i;
                modelChunk->data = chunk;
                this->fileChunks.push_back(modelChunk);
            }
            this->msg = this->currentUpdateChat->addFile(this->infoUser->id,
                                             PairfileNameAndCountChunks.first,
                                             this->fileChunks,
                                             PairfileNameAndCountChunks.second * network::transmitted_objects::MAX_SIZE_BYTE_FILE);
            this->sendMsg(this->msg);
            models::deleteModel(this->msg);
            this->deleteFileChunk(this->fileChunks);
        }
    }
    catch (custom_exc::database::ExceptionDateBase & excDb){
        models::deleteModel(this->msg);
        this->deleteMsg(this->msgsForSend);
        this->deleteFileChunk(this->fileChunks);
        throw excDb;
    }
    catch (custom_exc::network::ExceptionCreateResponse & excInitTransObj)
    {
        models::deleteModel(this->msg);
        this->deleteMsg(this->msgsForSend);
        this->deleteFileChunk(this->fileChunks);
        throw excInitTransObj;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork) {
        models::deleteModel(this->msg);
        this->deleteMsg(this->msgsForSend);
        this->deleteFileChunk(this->fileChunks);
        throw excNetwork;
    }
    catch (custom_exc::network::ExceptionCreateRequest & excRequest) {
        models::deleteModel(this->msg);
        this->deleteMsg(this->msgsForSend);
        this->deleteFileChunk(this->fileChunks);
        throw excRequest;
    }
    catch (custom_exc::network::ExceptionAccess & excAccess) {
        models::deleteModel(this->msg);
        this->deleteMsg(this->msgsForSend);
        this->deleteFileChunk(this->fileChunks);
        throw excAccess;
    }
}

quint64 network::units::RClientWorker::recvCountNewChats()
{
    quint64 countChats;
    network::transmitted_objects::CLientRequestCount * obj = nullptr;
    try {
        obj = new network::transmitted_objects::CLientRequestCount(QString("1"),
                                                                   0);
        this->recvObj(obj);
    }
    catch (custom_exc::network::ExceptionCreateRequest & excRequest) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excRequest;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork){
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
    if (!this->isValidAccessCode(obj->getRequestCode())) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionAccess(QString("RClientWorker::recvCountNewChats(). Error: access code is unvalid."),
                                                   1);
    }
    if (obj->getCountMsg() < 0) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionAccess(QString("RClientWorker::recvCountNewChats(). Error: count msg for send is less zero."),
                                                   2);
    }
    countChats = obj->getCountMsg();
    network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
    return countChats;
}

QString network::units::RClientWorker::recvInfoNewChat()
{
    QString userName;
    network::transmitted_objects::ClientRequestPostNewChat * obj = nullptr;
    try {
        obj = new network::transmitted_objects::ClientRequestPostNewChat(QString("1"),
                                                                   QString("1"));
        this->recvObj(obj);
    }
    catch (custom_exc::network::ExceptionCreateRequest & excRequest) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excRequest;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork){
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
    if (!this->isValidAccessCode(obj->getRequestCode())) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionAccess(QString("RClientWorker::recvInfoNewChat(). Error: access code is unvalid."),
                                                   1);
    }
    if (obj->getUsername().isEmpty()) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw custom_exc::network::ExceptionAccess(QString("RClientWorker::recvInfoNewChat(). Error: username is empty."),
                                                   1);
    }
    userName = obj->getUsername();
    return userName;
}

void network::units::RClientWorker::sendStatusOperation(const QString & msg,
                                                        const bool flagErr)
{
    network::transmitted_objects::ServerResponseStatusOperation * obj = nullptr;

    try {
        obj = new network::transmitted_objects::ServerResponseStatusOperation(msg,
                                                                              flagErr);
        this->sendObj(obj);
    }
    catch (custom_exc::network::ExceptionCreateResponse & excResponse) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excResponse;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork){
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
}

void network::units::RClientWorker::sendInfoNewChat(const QString &nameCopyist,
                                                    const QString &statusCopyist,
                                                    const quint64 countMsg)
{
    network::transmitted_objects::ServerResponseChatInfo * obj = nullptr;

    try {
        obj = new network::transmitted_objects::ServerResponseChatInfo(nameCopyist,
                                                                       statusCopyist,
                                                                       countMsg);
        this->sendObj(obj);
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
    }
    catch (custom_exc::network::ExceptionCreateResponse & excResponse)
    {
        throw excResponse;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
}

void network::units::RClientWorker::sessionCreateNewChats()
{
    bool flagErr = false;
    QString msgErr = QString();
    quint64 countNewChats;
    QString userName;
    network::units::IChat * unitChat = nullptr;
    try {
        countNewChats = this->recvCountNewChats();
        for (quint64 i = 0; i < countNewChats; i++) {
            userName = this->recvInfoNewChat();
            try {
                {
                    QMutexLocker lockerChatsController(&this->chatsController->mutexChats);
                    unitChat = this->chatsController->addChat(this->infoUser->id,
                                                              userName);
                }
            }
            catch (custom_exc::database::ExceptionDateBase & excDB) {
                if (excDB.getStatusCode() != 2 && excDB.getStatusCode() != 3) {
                    // внутренняя ошибка
                    throw excDB;
                }
                if (excDB.getStatusCode() == 2) {
                    // не существует пользователя с таким username
                    flagErr = true;
                    msgErr = units::MSG_ERR_CREATE_CHAT_NOT_EXIST_USER;
                }
                if (excDB.getStatusCode() == 3) {
                    // невозможно создать чат с самим собой
                    msgErr = units::MSG_ERR_CREATE_CHAT_NOT_EXIST_USER;
                    flagErr = true;
                }
            }
            // отправка сообщения об успехе операции
            this->sendStatusOperation(msgErr,
                                      flagErr);
            // отправляем добавленный статус
            if (flagErr == false) {
                this->sendInfoNewChat(userName,
                                      network::transmitted_objects::STATUS_OFFLINE_COPYIST,
                                      0);
                this->chatsById.insert(unitChat->getIdChat(),
                                       unitChat);
                unitChat->setStatusUser(this->infoUser->id,
                                        true);
            }
            flagErr = false;
            msgErr = QString();
        }
    }
    catch (custom_exc::network::ExceptionCreateRequest & excRequest) {
        throw excRequest;
    }
    catch (custom_exc::network::ExceptionCreateResponse & excResponse) {
        throw excResponse;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork){
        throw excNetwork;
    }
}

void network::units::RClientWorker::interactionSession()
{
    try {
        this->sendInitTransactionsSession();
        this->sendCountChats();
        for (auto iter = this->chatsById.begin(); iter !=chatsById.end(); iter++) {
            if (!this->flagRun) {
                this->stop();
            }
            this->currentUpdateChat = iter.value();
            this->oneSessionChat();
        }
        this->sessionCreateNewChats();
    }
    catch (custom_exc::database::ExceptionDateBase & excDb){
        throw excDb;
    }
    catch (custom_exc::network::ExceptionCreateResponse & excInitTransObj)
    {
        throw excInitTransObj;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork) {
        throw excNetwork;
    }
    catch (custom_exc::network::ExceptionCreateRequest & excRequest) {
        throw excRequest;
    }
    catch (custom_exc::network::ExceptionAccess & excAccess) {
        throw excAccess;
    }
    return;
}

network::units::UserAuthData network::units::RClientWorker::recvAuthData()
{
    network::units::UserAuthData authInfo;
    network::transmitted_objects::ClientRequestLogIn * obj = nullptr;
    try {
        obj = new network::transmitted_objects::ClientRequestLogIn(QString("1"),
                                                                   QString("1"),
                                                                   QString("1"),
                                                                   false);
        this->recvObj(obj);
    }
    catch (custom_exc::network::ExceptionCreateRequest & excRequest) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excRequest;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork){
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
    authInfo.username = obj->getUsername();
    authInfo.password = obj->getPassword();
    authInfo.flagRegestration = obj->getFlagReg();
    return authInfo;
}

void network::units::RClientWorker::sendInfoLogIn (const QString &idUser,
                                                   const QString &username,
                                                   const QString &password,
                                                   const QString &dateReg)
{
    network::transmitted_objects::ServerResponseLogIN * obj = nullptr;
    try {
        obj = new network::transmitted_objects::ServerResponseLogIN(idUser,
                                                                    username,
                                                                    password,
                                                                    dateReg);
        this->sendObj(obj);
    }
    catch (custom_exc::network::ExceptionCreateResponse & excResponse) {
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excResponse;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork){
        network::transmitted_objects::NetworkSerializerAndDeleter::deleteTransmitedObj(obj);
        throw excNetwork;
    }
}
// метод, описывающий сессию аунтефикации
void network::units::RClientWorker::authenticationSession(){
    network::units::UserAuthData authInfo;
    models::User * modelUser = nullptr;

    try {
        authInfo = this->recvAuthData();
        if (authInfo.username.isEmpty() || authInfo.password.isEmpty()) {
            this->sendStatusOperation(network::units::MSG_ERR_AUTH_UNVALID_DATA,
                                      true);
            throw custom_exc::network::ExceptionAuth(QString("RClientWorker::authenticationSession(). username or password is empty()"),
                                                     1);
        }
        if (authInfo.flagRegestration) {
            modelUser = this->authController->createUser(authInfo.username,
                                                         authInfo.password);
            this->sendStatusOperation(QString(),
                                      false);
            throw custom_exc::network::ExceptionAuth(QString("RClientWorker::authenticationSession(). User registered"),
                                                     4);
        }
        else {
            modelUser = this->authController->getInfoByUsername(authInfo.username);
            if (modelUser->password != authInfo.password) {
                this->sendStatusOperation(network::units::MSG_ERR_LOG_IN_UNVALID_DATA,
                                          true);
                models::deleteModel(modelUser);
                throw custom_exc::network::ExceptionAuth(QString("RClientWorker::authenticationSession(). User press unvalid password"),
                                                         3);
            }
            this->sendStatusOperation(QString(),
                                      false);
            this->sendInfoLogIn(modelUser->id,
                                modelUser->username,
                                modelUser->password,
                                modelUser->registration.toString());
            this->infoUser = modelUser;
            this->flagLogIn.store(true);
        }
    }
    catch (custom_exc::network::ExceptionCreateRequest & excRequest) {
        models::deleteModel(modelUser);
        this->sendStatusOperation(network::units::MSG_ERR_INTERNAL_LOGIC,
                                  true);
        throw excRequest;
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork){
        models::deleteModel(modelUser);
        this->sendStatusOperation(network::units::MSG_ERR_NETWORK_LOGIC,
                                  true);
        throw excNetwork;
    }
    catch (custom_exc::database::ExceptionDateBase & excDb) {
        models::deleteModel(modelUser);
        this->sendStatusOperation(network::units::MSG_ERR_INTERNAL_LOGIC,
                                  true);
        throw excDb;
    }
    catch (custom_exc::network::ExceptionCreateResponse & excResponse) {
        models::deleteModel(modelUser);
        throw excResponse;
    }
    catch (custom_exc::network::ExceptionAuth & excAunth) {
        if (excAunth.getStatusCode() == 1) {
            this->sendStatusOperation(network::units::MSG_ERR_REGISTRATION_UNVALID_DATA,
                                      true);
        }
        if (excAunth.getStatusCode() == 2) {
            this->sendStatusOperation(network::units::MSG_ERR_LOG_IN_UNVALID_DATA,
                                      true);
        }
        models::deleteModel(modelUser);
        throw excAunth;
    }
}
void network::units::RClientWorker::run() noexcept
{
    if (this->clientSocket) {
        this->clientSocket->moveToThread(this);
    }
    try {
        // сессия аунтефикации
        this->authenticationSession();
        // подгрузка чатов в случае, когда выполнен вход
        this->loadChats();

        while (this->flagRun.load(std::memory_order_acquire)) {
            this->getNewChats();
            this->interactionSession();
            QThread::msleep(network::units::TIME_SLEEP_MS_CLIENT_WORKER);
        }
        // потенциальная логика по завершении работы с клиентом
    }
    catch (custom_exc::database::ExceptionDateBase & excDb){
        // поведение при ошибках с БД
        this->printMsgErr(excDb.getMsg());
        this->stop();
    }
    catch (custom_exc::network::ExceptionCreateResponse & excResponse)
    {
        // поведение при ошибках c построением ответов
        this->printMsgErr(excResponse.getMsg());
        this->stop();
    }
    catch (custom_exc::network::ExceptionClientWorker & excNetwork) {
        // поведение при ошибках работы с сетью
        this->printMsgErr(excNetwork.getMsg());
        this->stop();
    }
    catch (custom_exc::network::ExceptionCreateRequest & excRequest) {
        // поведение при ошибках c построением запросов
        this->printMsgErr(excRequest.getMsg());
        this->stop();
    }
    catch (custom_exc::network::ExceptionAccess & excAccess) {
        // поведение при ошибках доступа в пакетах запроса клиента
        this->printMsgErr(excAccess.getMsg());
        this->stop();
    }
    catch (custom_exc::network::ExceptionAuth & excAuth){
        // поведение при ошибке аунтефикации
        this->printMsgErr(excAuth.getMsg());
        this->stop();
    }
}

void network::units::RClientWorker::stop(){
    this->flagLogIn.store(false);
    QString msgForPrint = "DISCONNECT INFO\n";
    msgForPrint += "Client " + this->infoUser->username + " with id:" + this->infoUser->id + "\n";
    if (this->clientSocket->state() != QAbstractSocket::UnconnectedState) {
        this->clientSocket->disconnectFromHost();
        if (!this->clientSocket->waitForDisconnected(network::units::TIMEOUT_DISCONNECT)) {
            msgForPrint += "\tTimeout. Client's cocket does not closed with disconnectFromHost(). He closed compulsorily.\n";
            this->clientSocket->abort();
        }
        msgForPrint += "\tdissconect\n";
    }
    else {
        msgForPrint += "\talready dissconect\n";
    }
    for (auto iter = this->chatsById.begin(); iter != this->chatsById.end(); iter++) {
        iter.value()->setStatusUser(this->infoUser->id,
                                    false);
    }
    this->flagRun.store(false, std::memory_order_release);
    models::deleteModel(this->msg);
    this->deleteMsg(this->msgsForSend);
    this->deleteFileChunk(this->fileChunks);
    cmd_writer::CmdWriter::writeMsg(msgForPrint);
}

QString network::units::RClientWorker::getIdUser()
{
    if (this->infoUser == nullptr) {
        return QString();
    }
    return this->infoUser->id;
}
QString network::units::RClientWorker::getUserame(){
    if (this->infoUser == nullptr) {
        return QString();
    }
    return this->infoUser->username;
}
QString network::units::RClientWorker::getPassword(){
    if (this->infoUser == nullptr) {
        return QString();
    }
    return this->infoUser->password;
}
bool network::units::RClientWorker::isActive(){
    return this->flagRun.load(std::memory_order_acquire);
}
bool network::units::RClientWorker::isLogIn() {
    return this->flagLogIn.load(std::memory_order_acquire);
}

network::server::IServerMessager::IServerMessager(const quint64 port,
                                                  const quint64 maxCountClients)
                                                  : numberPort(port),
                                                    maxCountClients(maxCountClients)
{
    if (this->numberPort < MIN_AVAIBLE_NUMBER_PORT || this->numberPort > MAX_AVAIBLE_NUMBER_PORT) {
        throw custom_exc::network::ExceptionServer(QString("IServerMessager(). Param numberPort is more or less normal value (MIN_AVAIBLE_NUMBER_PORT-MAX_AVAIBLE_NUMBER_PORT)."),
                                                   1);
    }
    if (this->maxCountClients <= 0) {
        throw custom_exc::network::ExceptionServer(QString("IServerMessager(). Param maxCountClients is equils or less 0"),
                                                   1);
    }
}
quint64 network::server::IServerMessager::getPort() noexcept
{
    return this->numberPort;
}
quint64 network::server::IServerMessager::getMaxCountClient() noexcept
{
    return this->maxCountClients;
}

network::units::RClientsController::RClientsController(network::units::IClientAuthController * authController,
                                                       network::units::IChatsController * chatsController)
    : authController(authController),
      chatsController(chatsController)
{}

network::units::RClientsController::~RClientsController()
{
    this->clearAllConnections();
}

void network::units::RClientsController::clearClosedConnections()
{
    if (activeConnections.size() == 0) {
        return;
    }
    for (auto iter = this->activeConnections.begin(); iter != this->activeConnections.end(); ){
        network::units::IClientWorker * worker = *iter;
        if (worker != nullptr){
            if (!worker->isActive()) {
                iter = activeConnections.erase(iter);
                delete worker;
                worker = nullptr;
                continue;
            }
        }
        iter++;
    }
}
void network::units::RClientsController::clearAllConnections()
{
    if (activeConnections.size() == 0) {
        return;
    }
    for (auto iter = this->activeConnections.begin(); iter != this->activeConnections.end(); ){
        network::units::IClientWorker * worker = *iter;
        if (worker != nullptr){
            iter = activeConnections.erase(iter);
            delete worker;
            worker = nullptr;
        }
        iter++;
    }
}
void network::units::RClientsController::connectUser(QTcpSocket & socket)
{
    this->clearClosedConnections();
    network::units::RClientWorker * worker;
    worker = new network::units::RClientWorker(&socket,
                                               this->authController,
                                               this->chatsController);
    this->activeConnections.push_back(worker);
    worker->run();
}


// network::server::RTcpLocalServerMessager::RTcpLocalServerMessager(const quint64 numberPort,
//                                                                   const quint64 maxCountClients,
//                                                                   const QString & dbPath)
//                                                                   try :IServerMessager(numberPort,
//                                                                                        maxCountClients,
//                                                                                        dbPath),
//                                                                        onlineClients(QList<units::IClient *>()),
//                                                                        activeChats(QList<units::IChat *>()),
//                                                                        dataBaseManager(new database::DatabaseManager(dbPath)),
//                                                                        obj(QObject()),
//                                                                        writer(cmd_writer::CmdWriter())
// {
//     this->tcpServer = new QTcpServer();
//     QAbstractSocket::connect(tcpServer,
//                              &QTcpServer::newConnection,
//                              this,
//                              &RTcpLocalServerMessager::slotNewConnection);
//     if (!this->tcpServer->listen(QHostAddress::Any,
//                                 this->getPort())){
//         writer.writeMsg(QString("server is not started\n\t") +
//                         QString("RTcpLocalServerMessager(). Error with start listen(). ")+ tcpServer->errorString());
//         throw custom_exc::network::ExceptionServer(QString("RTcpLocalServerMessager(). Error with start listen(). " + tcpServer->errorString()),
//                                                    2);
//     }
//     else
//     {
//         writer.writeMsg(QString("server is started on port ") + QString::number(this->getPort()));
//     }
// }
// catch(custom_exc::network::ExceptionServer & excS)
// {
//     throw excS;
// }

// void network::server::RTcpLocalServerMessager::slotNewConnection()
// {

// }














