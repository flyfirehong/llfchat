#include "signupwidget.h"
#include "ui_signupwidget.h"
#include "global.h"

SignupWidget::SignupWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::SignupWidget)
{
    ui->setupUi(this);
    ui->password_edit->setEchoMode(QLineEdit::Password);
    ui->confirm_edit->setEchoMode(QLineEdit::Password);
    showTip("welcome",true);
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
        //send http verify code
    }else{
        showTip(tr("email address error"),false);
    }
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

