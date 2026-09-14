#ifndef LOGINFORM_H
#define LOGINFORM_H

#include <QWidget>

class QLineEdit;

class LoginForm : public QWidget
{
    Q_OBJECT
public:
    explicit LoginForm(QWidget *parent = nullptr);

signals:
    void loginAttempt(const QString &email, const QString &password);
    void registrationClicked();

private:
    QLineEdit *m_email = nullptr;
    QLineEdit *m_password = nullptr;
};

#endif
