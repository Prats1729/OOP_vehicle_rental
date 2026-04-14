#ifndef DASHBOARDWINDOW_H
#define DASHBOARDWINDOW_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QListWidget>
#include <QComboBox>
#include "SystemManager.h"
#include "User.h"

class DashboardWindow : public QWidget {
    Q_OBJECT
public:
    DashboardWindow(SystemManager* manager, User* loggedInUser, QWidget *parent = nullptr);

private slots:
    void refreshInventory();
    void handleRent();
    void handleReturn();
    void handleLogout();
    void onVehicleClicked(QListWidgetItem* item);
    void filterChanged();

private:
    SystemManager* sysManager;
    User* activeUser;

    QLabel* welcomeLabel;
    QLabel* userInfoLabel;
    QLabel* statusLabel;
    QListWidget* vehicleList;
    QListWidget* rentedList;
    QLineEdit* vehicleIdInput;
    QLineEdit* daysInput;
    QPushButton* rentButton;
    QPushButton* returnButton;
    QPushButton* refreshButton;
    QPushButton* logoutButton;
    QComboBox* filterBox;
};

#endif
