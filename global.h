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

extern std::function<void(QWidget*)> repolish;//repolish the qss style

#endif // GLOBAL_H
