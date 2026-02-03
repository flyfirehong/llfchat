#include "httpmanager.h"

HttpManager::~HttpManager()
{

}

HttpManager::HttpManager() {
    connect(this,&HttpManager::sig_http_finished,this,&HttpManager::slot_http_finish);
}

void HttpManager::postHttpReq(QUrl url, QJsonObject json, ReqId req_id, Modules mod)
{
    QByteArray data = QJsonDocument(json).toJson();
    QNetworkRequest request(url);
    //参数1表示http请求头类型，引号中的是MIMIE类型，用于表示请求的内容类型
    request.setHeader(QNetworkRequest::ContentTypeHeader,"application/json");
    request.setHeader(QNetworkRequest::ContentLengthHeader,QByteArray::number(data.length()));
    auto self = shared_from_this();//生成this指针的一个智能对象
    QNetworkReply *reply = manager_.post(request, data);
    //发送是异步的
    QObject::connect(reply,&QNetworkReply::finished,[self, reply, req_id, mod](){
        //处理错误情况
        if(reply->error()!=QNetworkReply::NoError){
            qDebug()<<reply->errorString();
            // 通知完成
            emit self->sig_http_finished(req_id, "",ErrorCodes::ERR_NETWORK,mod);
            reply->deleteLater();//不用的时候回收
            return;
        }
        //无错误
        QString res = reply->readAll();
        //发送信号通知完成
        emit self->sig_http_finished(req_id,res,ErrorCodes::SUCCESS,mod);
        reply->deleteLater();//记得回收
    });
}

void HttpManager::slot_http_finish(ReqId id, QString res, ErrorCodes err, Modules mod)
{
    if(mod == Modules::REGISTERMOD){
        // 通知指定模块的http响应结束了
        emit sig_reg_mod_finish(id,res,err);
    }
}
