#include "widget.h"
#include "./ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    loginwgt_ = new LoginWidget(this);
    signupwgt_ = new SignupWidget(this);
    signupwgt_->hide();
    connect(loginwgt_,&LoginWidget::switchSignUpPage,this,&Widget::switchToSignUpPage);
}

Widget::~Widget()
{
    delete ui;
}

void Widget::switchToSignUpPage()
{
    loginwgt_->hide();
    signupwgt_->show();
}
