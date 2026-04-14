#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QPropertyAnimation>
#include "SystemManager.h"
#include "DashboardWindow.h"

class LoginWindow : public QWidget {
    Q_OBJECT
public:
    explicit LoginWindow(SystemManager* manager, QWidget *parent = nullptr);

private slots:
    void handleLogin();
    void handleRegister();

private:
    void shakeWindow();
    
    SystemManager* sysManager;
    QLineEdit* licenseInput;
    QLineEdit* passwordInput;
    QPushButton* loginButton;
    QPushButton* registerButton;
    QLabel* statusLabel;
    DashboardWindow* dashboard;
};

#endif
