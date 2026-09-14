#ifndef REGISTRATIONFORM_H
#define REGISTRATIONFORM_H

#include <QWidget>

class QLineEdit;
class QComboBox;

class RegistrationForm : public QWidget
{
    Q_OBJECT
public:
    explicit RegistrationForm(QWidget *parent = nullptr);

signals:
    void loginClicked();
    void registrationSuccess();

private:
    void submit();
    QLineEdit *m_email = nullptr;
    QLineEdit *m_password = nullptr;
    QLineEdit *m_confirm = nullptr;
    QLineEdit *m_first = nullptr;
    QLineEdit *m_last = nullptr;
    QLineEdit *m_middle = nullptr;
    QLineEdit *m_invite = nullptr;
    QComboBox *m_role = nullptr;
};

#endif
