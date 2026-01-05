#ifndef SIGNUPWIDGET_H
#define SIGNUPWIDGET_H

#include <QWidget>

namespace Ui {
class SignupWidget;
}

class SignupWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SignupWidget(QWidget *parent = nullptr);
    ~SignupWidget();

private slots:
    void on_verify_button_clicked();

private:
    void showTip(QString str,bool isOK);
    Ui::SignupWidget *ui;
};

#endif // SIGNUPWIDGET_H
