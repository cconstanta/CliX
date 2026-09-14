#include <QApplication>
#include <QMessageBox>
#include "appstyle.h"
#include "database.h"
#include "session.h"
#include "login.h"
#include "registration.h"
#include "shellwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("CliX");
    QApplication::setOrganizationName("CliX");
    app.setStyleSheet(AppStyle::applicationQss());

    if (!Database::instance().initializeDatabase()) {
        QMessageBox::critical(nullptr, "CliX",
            QString::fromUtf8("Не удалось открыть базу данных."));
        return 1;
    }
    Database::instance().ensureDemoData();

    LoginForm login;
    RegistrationForm registration;
    ShellWindow *shell = nullptr;

    QObject::connect(&login, &LoginForm::registrationClicked, [&]() {
        login.hide();
        registration.show();
    });
    QObject::connect(&registration, &RegistrationForm::loginClicked, [&]() {
        registration.hide();
        login.show();
    });

    QObject::connect(&login, &LoginForm::loginAttempt,
                     [&](const QString &email, const QString &password) {
        if (email.isEmpty() || password.isEmpty()) {
            QMessageBox::warning(&login, "CliX", QString::fromUtf8("Укажите почту и пароль."));
            return;
        }
        if (!Database::instance().validateUser(email, password)) {
            QMessageBox::warning(&login, "CliX", QString::fromUtf8("Неверная почта, пароль или учётка отключена."));
            return;
        }
        const int id = Database::instance().getUserId(email);
        const QString role = Database::instance().getUserRole(email);
        const QString name = Database::instance().getUserName(email);
        if (id <= 0 || role.isEmpty()) {
            QMessageBox::warning(&login, "CliX", QString::fromUtf8("Не удалось прочитать профиль."));
            return;
        }
        Session::instance().setUser(id, email, name, role);
        login.hide();
        if (shell) {
            shell->deleteLater();
            shell = nullptr;
        }
        shell = new ShellWindow;
        QObject::connect(shell, &ShellWindow::logoutRequested, [&]() {
            Session::instance().clear();
            if (shell) {
                shell->close();
                shell->deleteLater();
                shell = nullptr;
            }
            login.show();
        });
        shell->show();
    });

    login.show();
    return app.exec();
}
