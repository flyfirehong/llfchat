#ifndef GLOBAL_H
#define GLOBAL_H
/******************************************************************************
 *
 * @file       global.h
 * @brief      Commonly used header files and functions
 *
 * @author     BigShark
 * @date       2026/01/05
 * @history
 *****************************************************************************/
#include <QWidget>
#include <functional>
#include <QRegularExpression>
#include "QStyle"
#include <memory>
#include <iostream>
#include <mutex>
#include <QtNetwork/QNetworkReply>

extern std::function<void(QWidget*)> repolish;//repolish the qss style

enum ReqId{
    ID_GET_VERIFY_CODE = 1001,// 获取验证码
    ID_REG_USER = 1002,// 注册用户
};

enum Modules{
    REGISTERMOD = 0,// 注册模块
};

enum ErrorCodes{
    SUCCESS = 0,
    ERR_JSON = 1,//json解析失败
    ERR_NETWORK = 2,//网络错误
};

#endif // GLOBAL_H
