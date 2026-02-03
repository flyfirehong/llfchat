#ifndef HTTPMANAGER_H
#define HTTPMANAGER_H
#include "singleton.h"
#include <QString>
#include <QUrl>
#include <QObject>
#include <QtNetwork/QNetworkAccessManager>
#include <QJsonObject>
#include <QJsonDocument>
//CRTP
//模板在运行的时候才会去实例，所以编译时可以通过
class HttpManager:public QWidget, public SingleTon<HttpManager>,
        public std::enable_shared_from_this<HttpManager>
{
    Q_OBJECT
public:
    ~HttpManager();
private:
    friend class SingleTon<HttpManager>;//使基类能够访问构造函数
    HttpManager();
    //后两个参数模块和模块中具体功能的id，异步回调的时候需要知道是从哪里发出来的
    void postHttpReq(QUrl url, QJsonObject json, ReqId req_id,Modules mod);
    QNetworkAccessManager manager_;

private slots:
    void slot_http_finish(ReqId id, QString res, ErrorCodes err, Modules mod);
signals:
    void sig_http_finished(ReqId id, QString res, ErrorCodes err, Modules mod);
    void sig_reg_mod_finish(ReqId id, QString res, ErrorCodes err);
};

#endif // HTTPMANAGER_H
