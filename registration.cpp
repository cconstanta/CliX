#include "registration.h"
#include "appstyle.h"
#include "database.h"
#include <QtWidgets>

RegistrationForm::RegistrationForm(QWidget *parent) : QWidget(parent)
{
    setWindowTitle(QString::fromUtf8("CliX — регистрация"));
    setMinimumSize(920, 620);
    resize(960, 660);
    setObjectName("authRoot");
    setStyleSheet(AppStyle::authQss());

    auto *root = new QHBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    auto *brand = new QWidget;
    brand->setObjectName("brandPanel");
    brand->setFixedWidth(380);
    auto *bl = new QVBoxLayout(brand);
    bl->setContentsMargins(40, 48, 40, 40);
    auto *logo = new QLabel("CLIX");
    logo->setObjectName("authLogo");
    auto *tag = new QLabel(QString::fromUtf8("Новый сотрудник"));
    tag->setObjectName("authTag");
    auto *pitch = new QLabel(QString::fromUtf8("Администратор и мастер входят по одноразовому коду. Первого владельца система заводит сама, второго — только по коду."));
    pitch->setObjectName("authPitch");
    pitch->setWordWrap(true);
    bl->addStretch();
    bl->addWidget(logo);
    bl->addWidget(tag);
    bl->addSpacing(16);
    bl->addWidget(pitch);
    bl->addStretch();

    auto *right = new QWidget;
    auto *rl = new QVBoxLayout(right);
    rl->setContentsMargins(48, 24, 48, 24);

    auto *card = new QFrame;
    card->setObjectName("authCard");
    card->setMaximumWidth(460);
    auto *cl = new QVBoxLayout(card);
    cl->setContentsMargins(28, 24, 28, 20);
    cl->setSpacing(8);

    auto *title = new QLabel(QString::fromUtf8("Регистрация"));
    title->setObjectName("authTitle");
    cl->addWidget(title);

    auto addField = [&](QLineEdit **edit, const QString &ph, bool pass = false) {
        *edit = new QLineEdit;
        (*edit)->setPlaceholderText(ph);
        if (pass) (*edit)->setEchoMode(QLineEdit::Password);
        cl->addWidget(*edit);
    };

    addField(&m_email, "Email");
    addField(&m_first, QString::fromUtf8("Имя"));
    addField(&m_last, QString::fromUtf8("Фамилия"));
    addField(&m_middle, QString::fromUtf8("Отчество (необязательно)"));
    addField(&m_password, QString::fromUtf8("Пароль, не короче 6 символов"), true);
    addField(&m_confirm, QString::fromUtf8("Повтор пароля"), true);

    m_role = new QComboBox;
    m_role->addItem(QString::fromUtf8("Мастер"), "Master");
    m_role->addItem(QString::fromUtf8("Администратор"), "Admin");
    m_role->addItem(QString::fromUtf8("Владелец"), "Owner");
    cl->addWidget(m_role);

    m_invite = new QLineEdit;
    m_invite->setPlaceholderText(QString::fromUtf8("Код приглашения"));
    cl->addWidget(m_invite);

    auto *go = new QPushButton(QString::fromUtf8("Создать учётку"));
    go->setObjectName("primaryAuth");
    go->setCursor(Qt::PointingHandCursor);
    auto *back = new QPushButton(QString::fromUtf8("Уже есть вход"));
    back->setObjectName("linkAuth");
    back->setCursor(Qt::PointingHandCursor);
    cl->addSpacing(6);
    cl->addWidget(go);
    cl->addWidget(back);

    rl->addWidget(card, 0, Qt::AlignCenter);
    root->addWidget(brand);
    root->addWidget(right, 1);

    connect(go, &QPushButton::clicked, this, &RegistrationForm::submit);
    connect(back, &QPushButton::clicked, this, &RegistrationForm::loginClicked);
}

void RegistrationForm::submit()
{
    const QString email = m_email->text().trimmed();
    const QString password = m_password->text();
    const QString first = m_first->text().trimmed();
    const QString last = m_last->text().trimmed();
    const QString role = m_role->currentData().toString();
    const QString invite = m_invite->text().trimmed();

    if (email.isEmpty() || password.isEmpty() || first.isEmpty() || last.isEmpty()) {
        QMessageBox::warning(this, QString::fromUtf8("Регистрация"), QString::fromUtf8("Заполните почту, имя, фамилию и пароль."));
        return;
    }
    QRegularExpression re(R"(^[A-Za-z0-9._%+\-]+@[A-Za-z0-9.\-]+\.[A-Za-z]{2,}$)");
    if (!re.match(email).hasMatch()) {
        QMessageBox::warning(this, QString::fromUtf8("Регистрация"), QString::fromUtf8("Почта выглядит некорректно."));
        return;
    }
    if (password.size() < 6) {
        QMessageBox::warning(this, QString::fromUtf8("Регистрация"), QString::fromUtf8("Пароль короче 6 символов."));
        return;
    }
    if (password != m_confirm->text()) {
        QMessageBox::warning(this, QString::fromUtf8("Регистрация"), QString::fromUtf8("Пароли не совпадают."));
        return;
    }
    if (Database::instance().userExists(email)) {
        QMessageBox::warning(this, QString::fromUtf8("Регистрация"), QString::fromUtf8("Такая почта уже занята."));
        return;
    }

    const bool ownerExists = Database::instance().hasOwner();
    QString inviteRole;
    const bool needInvite = !(role == QLatin1String("Owner") && !ownerExists);

    if (needInvite) {
        if (invite.isEmpty()) {
            QMessageBox::warning(this, QString::fromUtf8("Регистрация"),
                                 QString::fromUtf8("Нужен код приглашения."));
            return;
        }
        if (!Database::instance().validateInviteCode(invite, inviteRole)) {
            QMessageBox::warning(this, QString::fromUtf8("Регистрация"),
                                 QString::fromUtf8("Код недействителен или уже использован."));
            return;
        }
        if (inviteRole == QLatin1String("CoOwner"))
            inviteRole = QLatin1String("Owner");
        if (inviteRole != role) {
            QMessageBox::warning(this, QString::fromUtf8("Регистрация"),
                                 QString::fromUtf8("Код выдан на другую роль."));
            return;
        }
    }

    if (!Database::instance().createUser(email, password, first, last,
                                         m_middle->text().trimmed(), role, invite)) {
        QMessageBox::warning(this, QString::fromUtf8("Регистрация"),
                             QString::fromUtf8("Не удалось создать учётку."));
        return;
    }
    QMessageBox::information(this, QString::fromUtf8("Регистрация"),
                             QString::fromUtf8("Учётка создана, можно входить."));
    emit registrationSuccess();
    emit loginClicked();
}
