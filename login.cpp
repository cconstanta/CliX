#include "login.h"
#include "appstyle.h"
#include <QtWidgets>

LoginForm::LoginForm(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("CliX");
    setMinimumSize(920, 560);
    resize(960, 600);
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
    auto *tag = new QLabel(QString::fromUtf8("Учёт салона"));
    tag->setObjectName("authTag");
    auto *pitch = new QLabel(QString::fromUtf8("Журнал записей, касса и расчёт зарплаты на одном рабочем месте."));
    pitch->setObjectName("authPitch");
    pitch->setWordWrap(true);
    bl->addStretch();
    bl->addWidget(logo);
    bl->addSpacing(6);
    bl->addWidget(tag);
    bl->addSpacing(16);
    bl->addWidget(pitch);
    bl->addStretch();

    auto *right = new QWidget;
    auto *rl = new QVBoxLayout(right);
    rl->setContentsMargins(56, 0, 56, 0);
    rl->setAlignment(Qt::AlignCenter);

    auto *card = new QFrame;
    card->setObjectName("authCard");
    card->setFixedWidth(400);
    auto *cl = new QVBoxLayout(card);
    cl->setContentsMargins(28, 28, 28, 24);
    cl->setSpacing(10);

    auto *title = new QLabel(QString::fromUtf8("Вход"));
    title->setObjectName("authTitle");
    auto *lead = new QLabel(QString::fromUtf8("Рабочая учётка салона. Демо: owner@company.com / owner123"));
    lead->setObjectName("authLead");
    lead->setWordWrap(true);

    m_email = new QLineEdit;
    m_email->setPlaceholderText("Email");
    m_password = new QLineEdit;
    m_password->setPlaceholderText(QString::fromUtf8("Пароль"));
    m_password->setEchoMode(QLineEdit::Password);

    auto *enter = new QPushButton(QString::fromUtf8("Войти"));
    enter->setObjectName("primaryAuth");
    enter->setCursor(Qt::PointingHandCursor);
    enter->setDefault(true);

    auto *reg = new QPushButton(QString::fromUtf8("Нет учётки — регистрация по коду"));
    reg->setObjectName("linkAuth");
    reg->setCursor(Qt::PointingHandCursor);

    cl->addWidget(title);
    cl->addWidget(lead);
    cl->addSpacing(8);
    cl->addWidget(m_email);
    cl->addWidget(m_password);
    cl->addSpacing(8);
    cl->addWidget(enter);
    cl->addWidget(reg);

    rl->addWidget(card, 0, Qt::AlignCenter);
    root->addWidget(brand);
    root->addWidget(right, 1);

    connect(enter, &QPushButton::clicked, this, [this]() {
        emit loginAttempt(m_email->text().trimmed(), m_password->text());
    });
    connect(m_password, &QLineEdit::returnPressed, enter, &QPushButton::click);
    connect(reg, &QPushButton::clicked, this, &LoginForm::registrationClicked);
}
