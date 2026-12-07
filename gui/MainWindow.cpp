
#include "MainWindow.h"

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QStackedWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
    applyDarkTheme();

    setWindowTitle("DarkAngel Gym Manager");
    resize(1200, 750);
}

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Sidebar
    QFrame *sidebar = new QFrame();
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(240);

    QVBoxLayout *sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(20, 25, 20, 20);
    sidebarLayout->setSpacing(12);

    QLabel *logo = new QLabel("DARKANGEL");
    logo->setObjectName("logo");

    QLabel *subtitle = new QLabel("GYM MANAGER");
    subtitle->setObjectName("subtitle");

    sidebarLayout->addWidget(logo);
    sidebarLayout->addWidget(subtitle);
    sidebarLayout->addSpacing(35);

    QStringList menuItems = {
        "Dashboard",
        "Exercises",
        "Exercise Media",
        "Workout Plans",
        "Training History",
        "Progress"
    };

    for (const QString &item : menuItems)
    {
        QPushButton *button = new QPushButton(item);
        button->setObjectName("menuButton");
        button->setCursor(Qt::PointingHandCursor);
        button->setMinimumHeight(45);

        sidebarLayout->addWidget(button);
    }

    sidebarLayout->addStretch();

    QLabel *footer = new QLabel("Version 1.0.0");
    footer->setObjectName("footer");
    sidebarLayout->addWidget(footer);

    // Main content
    QStackedWidget *pages = new QStackedWidget();

    QWidget *dashboard = new QWidget();
    QVBoxLayout *dashboardLayout = new QVBoxLayout(dashboard);
    dashboardLayout->setContentsMargins(35, 30, 35, 30);

    QLabel *heading = new QLabel("Dashboard");
    heading->setObjectName("heading");

    QLabel *welcome = new QLabel(
        "Welcome to DarkAngel Gym Manager."
    );
    welcome->setObjectName("welcome");

    dashboardLayout->addWidget(heading);
    dashboardLayout->addWidget(welcome);
    dashboardLayout->addStretch();

    pages->addWidget(dashboard);

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(pages, 1);
}

void MainWindow::applyDarkTheme()
{
    setStyleSheet(R"(
        QMainWindow {
            background-color: #101216;
        }

        #sidebar {
            background-color: #171a21;
            border-right: 1px solid #292e38;
        }

        #logo {
            color: #ffffff;
            font-size: 25px;
            font-weight: bold;
        }

        #subtitle {
            color: #8b93a5;
            font-size: 11px;
            letter-spacing: 3px;
        }

        #menuButton {
            color: #c5cad5;
            background-color: transparent;
            border: none;
            border-radius: 7px;
            text-align: left;
            padding-left: 15px;
            font-size: 14px;
        }

        #menuButton:hover {
            background-color: #292e38;
            color: white;
        }

        #heading {
            color: white;
            font-size: 30px;
            font-weight: bold;
        }

        #welcome {
            color: #929aaa;
            font-size: 15px;
        }

        #footer {
            color: #707887;
            font-size: 11px;
        }
    )");
}
