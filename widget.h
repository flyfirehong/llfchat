#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include "loginWidget.h"
#include "signupwidget.h"
/******************************************************************************
 *
 * @file       widget.h
 * @brief      mainwindow
 *
 * @author     BigShark
 * @date       2026/01/04
 * @history
 *****************************************************************************/

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
public slots:
    void switchToSignUpPage();
private:
    Ui::Widget *ui;
    LoginWidget *loginwgt_;
    SignupWidget *signupwgt_;


};
#endif // WIDGET_H
