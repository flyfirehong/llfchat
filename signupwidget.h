#ifndef SIGNUPWIDGET_H
#define SIGNUPWIDGET_H

#include <QWidget>
#include "global.h"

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
    void slot_reg_mod_finish(ReqId id, QString res, ErrorCodes err);

private:
    void initHttpHandlers();
    void showTip(QString str,bool isOK);
    Ui::SignupWidget *ui;
    QMap<ReqId,std::function<void(const QJsonObject&)>> handlers_;
};

#endif // SIGNUPWIDGET_H
