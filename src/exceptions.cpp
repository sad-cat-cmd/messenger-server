#include <exceptions.hpp>

custom_exc::BaseException::BaseException(const QString &msg,
                                         const quint64 code)
                                         : msg(msg),
                                           code(code)
{}
QString custom_exc::BaseException::getMsg() noexcept
{
    return this->msg;
}
qint64 custom_exc::BaseException::getStatusCode() noexcept
{
    return this->code;
}

custom_exc::network::ExceptionCreateResponse::ExceptionCreateResponse(const QString & msg,
                                                                      const qint64 code)
                                                                      : custom_exc::BaseException(msg, code)
{}

custom_exc::network::ExceptionCreateRequest::ExceptionCreateRequest(const QString & msg,
                                                                    const qint64 code)
                                                                    : custom_exc::BaseException(msg, code)
{}

custom_exc::database::ExceptionDateBase::ExceptionDateBase(const QString & msg,
                                                           const quint64 code)
                                                           : BaseException(msg, code)
{}

custom_exc::database::ExceptionFile::ExceptionFile(const QString & msg,
                                                   const quint64 code)
                                                   : BaseException(msg, code)
{}

custom_exc::network::ExceptionServer::ExceptionServer(const QString& msg,
                                                      const qint64 code)
                                                      : BaseException(msg, code)
{}

custom_exc::network::ExceptionChat::ExceptionChat(const QString& msg,
                                                  const qint64 code)
                                                  : BaseException(msg, code)
{}

custom_exc::network::ExceptionChatContorller::ExceptionChatContorller(const QString& msg,
                                                                      const qint64 code)
                                                                      : BaseException(msg, code)
{}

custom_exc::network::ExceptionClientWorker::ExceptionClientWorker(const QString& msg, const qint64 code)
                                                                  : BaseException(msg, code)
{}

custom_exc::network::ExceptionAccess::ExceptionAccess(const QString& msg, const qint64 code)
                                                      : BaseException(msg, code)
{}

custom_exc::network::ExceptionClientController::ExceptionClientController(const QString & msg,
                                                                          const quint64 code)
                                                                          : BaseException(msg, code)
{}

custom_exc::network::ExceptionAuth::ExceptionAuth(const QString & msg,
                                                  const quint64 code)
                                                  : BaseException(msg, code)
{}
