#include "LoginWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFont>
#include <QInputDialog>
#include <QMessageBox>

LoginWindow::LoginWindow(SystemManager* manager, QWidget *parent) 
    : QWidget(parent), sysManager(manager), dashboard(nullptr) {
    
    setWindowTitle("Vehicle Rental System");
    setFixedSize(360, 320);

    // Dark theme
    setStyleSheet(
        "QWidget { background-color: #1e1e2e; color: #cdd6f4; }"
        "QLineEdit { background-color: #313244; color: #cdd6f4; border: 1px solid #45475a; "
        "  border-radius: 6px; padding: 8px 10px; font-size: 13px; }"
        "QLineEdit:focus { border: 1px solid #89b4fa; }"
    );

    QFont mainFont("Sans Serif", 10);
    setFont(mainFont);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(36, 28, 36, 24);
    layout->setSpacing(6);

    // Title
    QLabel* title = new QLabel("Vehicle Rental", this);
    title->setFont(QFont("Sans Serif", 17, QFont::Bold));
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("color: #89b4fa; margin-bottom: 2px;");
    layout->addWidget(title);

    QLabel* subtitle = new QLabel("Sign in to your account", this);
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setStyleSheet("color: #6c7086; font-size: 11px; margin-bottom: 12px;");
    layout->addWidget(subtitle);

    // License
    QLabel* licLabel = new QLabel("License No", this);
    licLabel->setStyleSheet("font-size: 11px; color: #a6adc8; margin-top: 4px;");
    layout->addWidget(licLabel);
    licenseInput = new QLineEdit(this);
    licenseInput->setPlaceholderText("e.g. DL123");
    layout->addWidget(licenseInput);

    // Password
    QLabel* passLabel = new QLabel("Password", this);
    passLabel->setStyleSheet("font-size: 11px; color: #a6adc8; margin-top: 4px;");
    layout->addWidget(passLabel);
    passwordInput = new QLineEdit(this);
    passwordInput->setPlaceholderText("Enter password");
    passwordInput->setEchoMode(QLineEdit::Password);
    layout->addWidget(passwordInput);

    layout->addSpacing(8);

    // Login button
    loginButton = new QPushButton("Login", this);
    loginButton->setStyleSheet(
        "QPushButton { background-color: #89b4fa; color: #1e1e2e; border: none; "
        "  border-radius: 6px; padding: 10px; font-size: 13px; font-weight: bold; }"
        "QPushButton:hover { background-color: #74c7ec; }"
    );
    layout->addWidget(loginButton);

    // Register link
    registerButton = new QPushButton("New here? Create an account", this);
    registerButton->setStyleSheet(
        "QPushButton { background: none; border: none; color: #6c7086; font-size: 11px; padding: 2px; }"
        "QPushButton:hover { color: #89b4fa; }"
    );
    layout->addWidget(registerButton);

    // Status
    statusLabel = new QLabel("", this);
    statusLabel->setAlignment(Qt::AlignCenter);
    statusLabel->setStyleSheet("font-size: 11px;");
    layout->addWidget(statusLabel);

    connect(loginButton, &QPushButton::clicked, this, &LoginWindow::handleLogin);
    connect(registerButton, &QPushButton::clicked, this, &LoginWindow::handleRegister);
}

void LoginWindow::handleLogin() {
    QString license = licenseInput->text().trimmed();
    QString password = passwordInput->text();

    if (license.isEmpty() || password.isEmpty()) {
        statusLabel->setStyleSheet("color: #f38ba8; font-size: 11px;");
        statusLabel->setText("Please fill in all fields.");
        shakeWindow();
        return;
    }

    User* u = sysManager->findUser(license.toStdString());
    
    if (u != nullptr && u->getPassword() == password.toStdString()) {
        this->hide();
        dashboard = new DashboardWindow(sysManager, u);
        dashboard->show();
    } else {
        statusLabel->setStyleSheet("color: #f38ba8; font-size: 11px;");
        statusLabel->setText("Invalid credentials.");
        shakeWindow();
    }
}

void LoginWindow::handleRegister() {
    bool ok;
    QString name = QInputDialog::getText(this, "Register", "Full name:", QLineEdit::Normal, "", &ok);
    if (!ok || name.isEmpty()) return;

    QString license = QInputDialog::getText(this, "Register", "License No:", QLineEdit::Normal, "", &ok);
    if (!ok || license.isEmpty()) return;

    QString contact = QInputDialog::getText(this, "Register", "Contact:", QLineEdit::Normal, "", &ok);
    if (!ok || contact.isEmpty()) return;

    QString password = QInputDialog::getText(this, "Register", "Password:", QLineEdit::Password, "", &ok);
    if (!ok || password.isEmpty()) return;

    if (sysManager->findUser(license.toStdString()) != nullptr) {
        QMessageBox::warning(this, "Error", "License already registered!");
        return;
    }

    User newUser(name.toStdString(), license.toStdString(), contact.toStdString(), password.toStdString());
    sysManager->addUser(newUser);

    statusLabel->setStyleSheet("color: #a6e3a1; font-size: 11px;");
    statusLabel->setText("Registered! You can now log in.");
}

void LoginWindow::shakeWindow() {
    QPropertyAnimation* anim = new QPropertyAnimation(this, "pos");
    anim->setDuration(250);
    QPoint p = this->pos();
    anim->setKeyValueAt(0, p);
    anim->setKeyValueAt(0.15, p + QPoint(6, 0));
    anim->setKeyValueAt(0.3, p + QPoint(-6, 0));
    anim->setKeyValueAt(0.45, p + QPoint(4, 0));
    anim->setKeyValueAt(0.6, p + QPoint(-4, 0));
    anim->setKeyValueAt(0.75, p + QPoint(2, 0));
    anim->setKeyValueAt(1, p);
    anim->start(QPropertyAnimation::DeleteWhenStopped);
}
