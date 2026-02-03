#include "signupwidget.h"
#include "ui_signupwidget.h"
#include "httpmanager.h"

SignupWidget::SignupWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::SignupWidget)
{
    ui->setupUi(this);
    ui->password_edit->setEchoMode(QLineEdit::Password);
    ui->confirm_edit->setEchoMode(QLineEdit::Password);
    showTip("welcome",true);
    connect(HttpManager::GetInstance().get(),&HttpManager::sig_reg_mod_finish,this, &SignupWidget::slot_reg_mod_finish);
    initHttpHandlers();
}

SignupWidget::~SignupWidget()
{
    delete ui;
}

void SignupWidget::on_verify_button_clicked()
{
    auto email = ui->email_edit->text();
    QRegularExpression regex(R"((\w+)(\.|_)?(\w*)@(\w+)(\.(\w+))+)");
    bool match = regex.match(email).hasMatch();
    if(match){
        //发送验证码
    }else{
        showTip(tr("email address error"),false);
    }
}

void SignupWidget::slot_reg_mod_finish(ReqId id, QString res, ErrorCodes err)
{
    if(err!=ErrorCodes::SUCCESS){
        showTip(tr("网络请求错误"),false);
        return;
    }
    //解析Json字符串，转成QByteArray，方便反序列化
    QJsonDocument doc = QJsonDocument::fromJson(res.toUtf8());
    if(doc.isNull()||!doc.isObject()){
        showTip(tr("Json解析失败"),false);
        return;
    }
    QJsonObject obj = doc.object();
    handlers_[id](obj);
}

void SignupWidget::initHttpHandlers()
{
    handlers_.insert(ReqId::ID_GET_VERIFY_CODE,[this](const QJsonObject& obj){
        int error = obj["error"].toInt();
        if(error != ErrorCodes::SUCCESS){
            showTip(tr("参数错误"), false);
            return;
        }

        auto email = obj["email"].toString();
        showTip(tr("验证码已经发送到邮箱"),true);
        qDebug()<<"email is"<<email;
    });
}

void SignupWidget::showTip(QString str,bool isOk)
{
    ui->error_tip->setText(str);
    if(isOk){
        ui->error_tip->setProperty("state","normal");
        repolish(ui->error_tip);//repolish the qss, otherwise the qt doesn't change style
    }else{
        ui->error_tip->setProperty("state","error");
        repolish(ui->error_tip);
    }
}

