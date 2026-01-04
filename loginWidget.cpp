#include "loginWidget.h"
#include "ui_loginWidget.h"

LoginWidget::LoginWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LoginWidget)
{
    ui->setupUi(this);
    connect(ui->signup_button,&QPushButton::clicked,this,&LoginWidget::switchSignUpPage);
}

LoginWidget::~LoginWidget()
{
    delete ui;
}
