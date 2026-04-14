#include "DashboardWindow.h"
#include "RentalAgreement.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QString>
#include <QMessageBox>
#include <QFont>
#include <QFrame>

DashboardWindow::DashboardWindow(SystemManager* manager, User* loggedInUser, QWidget *parent)
    : QWidget(parent), sysManager(manager), activeUser(loggedInUser) {
    
    setWindowTitle("Vehicle Rental System");
    resize(580, 520);

    // Dark theme
    QString theme = 
        "QWidget { background-color: #1e1e2e; color: #cdd6f4; font-size: 12px; }"
        "QGroupBox { border: 1px solid #45475a; border-radius: 6px; margin-top: 8px; padding: 8px 6px 6px 6px; font-weight: bold; color: #89b4fa; font-size: 12px; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 4px; }"
        "QListWidget { background-color: #313244; color: #cdd6f4; border: 1px solid #45475a; border-radius: 4px; padding: 2px; font-size: 12px; }"
        "QListWidget::item { padding: 3px 4px; }"
        "QListWidget::item:selected { background-color: #45475a; }"
        "QLineEdit { background-color: #313244; color: #cdd6f4; border: 1px solid #45475a; border-radius: 4px; padding: 5px 8px; font-size: 12px; }"
        "QLineEdit:focus { border: 1px solid #89b4fa; }"
        "QComboBox { background-color: #313244; color: #cdd6f4; border: 1px solid #45475a; border-radius: 4px; padding: 4px 8px; font-size: 12px; }"
        "QLabel { color: #cdd6f4; }";
    setStyleSheet(theme);

    QFont mainFont("Sans Serif", 10);
    setFont(mainFont);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(16, 12, 16, 12);
    mainLayout->setSpacing(6);

    // ---- Top bar: user info + logout ----
    QHBoxLayout* topBar = new QHBoxLayout();
    topBar->setSpacing(8);

    welcomeLabel = new QLabel(this);
    welcomeLabel->setText(QString::fromStdString(activeUser->getName()));
    welcomeLabel->setFont(QFont("Sans Serif", 14, QFont::Bold));
    welcomeLabel->setStyleSheet("color: #89b4fa;");
    topBar->addWidget(welcomeLabel);

    userInfoLabel = new QLabel(this);
    userInfoLabel->setText(QString::fromStdString(activeUser->getLicense()) + "  •  " + QString::fromStdString(activeUser->getContact()));
    userInfoLabel->setStyleSheet("color: #6c7086; font-size: 11px;");
    userInfoLabel->setAlignment(Qt::AlignBottom);
    topBar->addWidget(userInfoLabel);

    topBar->addStretch();

    logoutButton = new QPushButton("Logout", this);
    logoutButton->setFixedHeight(28);
    logoutButton->setStyleSheet(
        "QPushButton { background-color: #45475a; color: #f38ba8; border: none; "
        "border-radius: 4px; padding: 4px 14px; font-size: 11px; font-weight: bold; }"
        "QPushButton:hover { background-color: #585b70; }"
    );
    topBar->addWidget(logoutButton);
    mainLayout->addLayout(topBar);

    // Thin separator
    QFrame* sep = new QFrame(this);
    sep->setFrameShape(QFrame::HLine);
    sep->setStyleSheet("color: #45475a;");
    sep->setFixedHeight(1);
    mainLayout->addWidget(sep);

    // ---- Filter row ----
    QHBoxLayout* filterRow = new QHBoxLayout();
    filterRow->setSpacing(6);
    QLabel* filterLabel = new QLabel("Filter:", this);
    filterLabel->setStyleSheet("font-size: 11px; color: #a6adc8;");
    filterRow->addWidget(filterLabel);
    filterBox = new QComboBox(this);
    filterBox->setFixedWidth(90);
    filterBox->addItem("All");
    filterBox->addItem("Car");
    filterBox->addItem("Bike");
    filterBox->addItem("Bus");
    filterRow->addWidget(filterBox);
    filterRow->addStretch();

    refreshButton = new QPushButton("↻ Refresh", this);
    refreshButton->setFixedHeight(26);
    refreshButton->setStyleSheet(
        "QPushButton { background-color: #45475a; color: #cdd6f4; border: none; "
        "border-radius: 4px; padding: 3px 12px; font-size: 11px; }"
        "QPushButton:hover { background-color: #585b70; }"
    );
    filterRow->addWidget(refreshButton);
    mainLayout->addLayout(filterRow);

    // ---- Vehicle lists side by side ----
    QHBoxLayout* listsRow = new QHBoxLayout();
    listsRow->setSpacing(8);

    QGroupBox* availBox = new QGroupBox("Available", this);
    QVBoxLayout* avL = new QVBoxLayout();
    avL->setContentsMargins(4, 4, 4, 4);
    vehicleList = new QListWidget(this);
    vehicleList->setMaximumHeight(160);
    avL->addWidget(vehicleList);
    availBox->setLayout(avL);
    listsRow->addWidget(availBox);

    QGroupBox* rentedBox = new QGroupBox("Rented Out", this);
    QVBoxLayout* reL = new QVBoxLayout();
    reL->setContentsMargins(4, 4, 4, 4);
    rentedList = new QListWidget(this);
    rentedList->setMaximumHeight(160);
    reL->addWidget(rentedList);
    rentedBox->setLayout(reL);
    listsRow->addWidget(rentedBox);

    mainLayout->addLayout(listsRow);

    // ---- Actions: compact inline ----
    QGroupBox* actionBox = new QGroupBox("Quick Actions", this);
    QVBoxLayout* actLayout = new QVBoxLayout();
    actLayout->setContentsMargins(8, 8, 8, 8);
    actLayout->setSpacing(6);

    QHBoxLayout* inputRow = new QHBoxLayout();
    inputRow->setSpacing(6);
    vehicleIdInput = new QLineEdit(this);
    vehicleIdInput->setPlaceholderText("Vehicle ID");
    vehicleIdInput->setFixedWidth(120);
    inputRow->addWidget(vehicleIdInput);
    daysInput = new QLineEdit(this);
    daysInput->setPlaceholderText("Days");
    daysInput->setFixedWidth(60);
    inputRow->addWidget(daysInput);

    rentButton = new QPushButton("Rent", this);
    rentButton->setFixedHeight(30);
    rentButton->setStyleSheet(
        "QPushButton { background-color: #a6e3a1; color: #1e1e2e; border: none; "
        "border-radius: 4px; padding: 4px 16px; font-weight: bold; font-size: 12px; }"
        "QPushButton:hover { background-color: #94e2d5; }"
    );
    inputRow->addWidget(rentButton);

    returnButton = new QPushButton("Return", this);
    returnButton->setFixedHeight(30);
    returnButton->setStyleSheet(
        "QPushButton { background-color: #fab387; color: #1e1e2e; border: none; "
        "border-radius: 4px; padding: 4px 16px; font-weight: bold; font-size: 12px; }"
        "QPushButton:hover { background-color: #f9e2af; }"
    );
    inputRow->addWidget(returnButton);
    actLayout->addLayout(inputRow);

    actionBox->setLayout(actLayout);
    mainLayout->addWidget(actionBox);

    // Status
    statusLabel = new QLabel("", this);
    statusLabel->setAlignment(Qt::AlignCenter);
    statusLabel->setStyleSheet("font-size: 11px; padding: 2px;");
    mainLayout->addWidget(statusLabel);

    // Connect
    connect(refreshButton, &QPushButton::clicked, this, &DashboardWindow::refreshInventory);
    connect(rentButton, &QPushButton::clicked, this, &DashboardWindow::handleRent);
    connect(returnButton, &QPushButton::clicked, this, &DashboardWindow::handleReturn);
    connect(logoutButton, &QPushButton::clicked, this, &DashboardWindow::handleLogout);
    connect(vehicleList, &QListWidget::itemClicked, this, &DashboardWindow::onVehicleClicked);
    connect(rentedList, &QListWidget::itemClicked, this, &DashboardWindow::onVehicleClicked);
    connect(filterBox, &QComboBox::currentTextChanged, this, [this](){ filterChanged(); });

    refreshInventory();
}

void DashboardWindow::refreshInventory() {
    vehicleList->clear();
    rentedList->clear();
    QString filter = filterBox->currentText();

    for (int i = 0; i < (int)sysManager->inventory.size(); i++) {
        Vehicle* v = sysManager->inventory[i];
        QString type = QString::fromStdString(v->getType());

        if (filter != "All" && type != filter) continue;

        QString entry = "[" + type + "]  " 
                      + QString::fromStdString(v->getID())
                      + "   $" 
                      + QString::number(v->getBasePrice()) 
                      + "/day";

        if (v->isAvailable()) {
            vehicleList->addItem(entry);
        } else {
            rentedList->addItem(entry);
        }
    }
}

void DashboardWindow::filterChanged() {
    refreshInventory();
}

void DashboardWindow::onVehicleClicked(QListWidgetItem* item) {
    QString text = item->text();
    // Extract ID from "[Car]  C001   $200/day"
    QStringList parts = text.split("  ");
    if (parts.size() >= 2) {
        QString vid = parts[1].trimmed();
        vehicleIdInput->setText(vid);
    }
}

void DashboardWindow::handleRent() {
    std::string vid = vehicleIdInput->text().trimmed().toStdString();
    int days = daysInput->text().toInt();

    if (vid.empty() || days <= 0) {
        statusLabel->setStyleSheet("color: #f38ba8; font-size: 11px;");
        statusLabel->setText("Enter a valid Vehicle ID and days.");
        return;
    }

    Vehicle* v = sysManager->findVehicle(vid);

    if (v == nullptr || !v->isAvailable()) {
        statusLabel->setStyleSheet("color: #f38ba8; font-size: 11px;");
        statusLabel->setText("Vehicle not found or already rented.");
        return;
    }

    double bill = v->calculateRent(days);
    QString msg = "Rent " + QString::fromStdString(vid) 
                + " (" + QString::fromStdString(v->getType()) + ") for " 
                + QString::number(days) + " days?\nTotal: $" 
                + QString::number(bill, 'f', 2);

    int reply = QMessageBox::question(this, "Confirm Rental", msg, 
                                       QMessageBox::Yes | QMessageBox::No);
    if (reply != QMessageBox::Yes) return;

    RentalAgreement rental(*activeUser, v, days);
    rental.printInvoice();
    rental.saveLog("rental_log.txt", "rentals.csv");
    sysManager->rental_history.push_back(rental);
    v->setAvailable(false);
    sysManager->saveVehicles("vehicles.csv");

    statusLabel->setStyleSheet("color: #a6e3a1; font-size: 11px;");
    statusLabel->setText("✓ Rented " + QString::fromStdString(vid) 
                        + " — $" + QString::number(bill, 'f', 2));

    vehicleIdInput->clear();
    daysInput->clear();
    refreshInventory();
}

void DashboardWindow::handleReturn() {
    std::string vid = vehicleIdInput->text().trimmed().toStdString();

    if (vid.empty()) {
        statusLabel->setStyleSheet("color: #f38ba8; font-size: 11px;");
        statusLabel->setText("Enter a Vehicle ID to return.");
        return;
    }

    Vehicle* v = sysManager->findVehicle(vid);

    if (v == nullptr) {
        statusLabel->setStyleSheet("color: #f38ba8; font-size: 11px;");
        statusLabel->setText("Vehicle not found.");
        return;
    }

    if (v->isAvailable()) {
        statusLabel->setStyleSheet("color: #fab387; font-size: 11px;");
        statusLabel->setText(QString::fromStdString(vid) + " is already available.");
        return;
    }

    v->setAvailable(true);
    sysManager->saveVehicles("vehicles.csv");
    statusLabel->setStyleSheet("color: #a6e3a1; font-size: 11px;");
    statusLabel->setText("✓ " + QString::fromStdString(vid) + " returned.");

    vehicleIdInput->clear();
    refreshInventory();
}

void DashboardWindow::handleLogout() {
    this->close();
}
