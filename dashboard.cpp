#include "dashboard.h"
#include "database.h"
#include "session.h"

#include <QtWidgets>
#include <QSqlQuery>

static QFrame *statCard(const QString &caption, QLabel **valueOut)
{
    auto *card = new QFrame;
    card->setObjectName("statCard");
    auto *lay = new QVBoxLayout(card);
    lay->setContentsMargins(18, 16, 18, 16);
    auto *cap = new QLabel(caption);
    cap->setObjectName("statCaption");
    auto *val = new QLabel("—");
    val->setObjectName("statValue");
    *valueOut = val;
    lay->addWidget(cap);
    lay->addWidget(val);
    return card;
}

DashboardPage::DashboardPage(QWidget *parent) : QWidget(parent)
{
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(24, 20, 24, 20);
    root->setSpacing(16);

    m_hello = new QLabel;
    m_hello->setStyleSheet("font-size:22px;font-weight:700;color:#111827;");
    m_date = new QLabel;
    m_date->setObjectName("pageHint");
    root->addWidget(m_hello);
    root->addWidget(m_date);

    auto *row = new QHBoxLayout;
    row->setSpacing(12);
    row->addWidget(statCard(QString::fromUtf8("Записи на сегодня"), &m_booked), 1);
    row->addWidget(statCard(QString::fromUtf8("Выполнено"), &m_done), 1);
    row->addWidget(statCard(QString::fromUtf8("Выручка услуг за месяц"), &m_revenue), 1);
    row->addWidget(statCard(QString::fromUtf8("К выплате вам"), &m_pay), 1);
    root->addLayout(row);

    auto *card = new QFrame;
    card->setObjectName("card");
    auto *cl = new QVBoxLayout(card);
    cl->setContentsMargins(20, 18, 20, 18);
    auto *h = new QLabel(QString::fromUtf8("Как пользоваться"));
    h->setStyleSheet("font-weight:650;font-size:14px;");
    m_note = new QLabel;
    m_note->setWordWrap(true);
    m_note->setObjectName("pageHint");
    cl->addWidget(h);
    cl->addWidget(m_note);
    root->addWidget(card);
    root->addStretch();
    refresh();
}

void DashboardPage::refresh()
{
    const auto &s = Session::instance();
    m_hello->setText(QString::fromUtf8("Здравствуйте, %1").arg(s.name().isEmpty() ? s.email() : s.name()));
    m_date->setText(QDate::currentDate().toString("d MMMM yyyy"));

    QDate today = QDate::currentDate();
    QDate from(today.year(), today.month(), 1);
    QDate to(today.year(), today.month(), today.daysInMonth());

    QSqlQuery q;
    if (s.isMaster()) {
        q.prepare("SELECT COUNT(*) FROM appointments WHERE master_id=? AND appointment_date=?");
        q.addBindValue(s.userId());
        q.addBindValue(today.toString("yyyy-MM-dd"));
    } else {
        q.prepare("SELECT COUNT(*) FROM appointments WHERE appointment_date=?");
        q.addBindValue(today.toString("yyyy-MM-dd"));
    }
    m_booked->setText(q.exec() && q.next() ? q.value(0).toString() : "0");

    QSqlQuery q2;
    if (s.isMaster()) {
        q2.prepare("SELECT COUNT(*) FROM appointments WHERE master_id=? AND appointment_date=? AND status='completed'");
        q2.addBindValue(s.userId());
        q2.addBindValue(today.toString("yyyy-MM-dd"));
    } else {
        q2.prepare("SELECT COUNT(*) FROM appointments WHERE appointment_date=? AND status='completed'");
        q2.addBindValue(today.toString("yyyy-MM-dd"));
    }
    m_done->setText(q2.exec() && q2.next() ? q2.value(0).toString() : "0");

    double rev = Database::instance().getServiceRevenue(from, to,
                    s.isMaster() ? s.userId() : -1);
    m_revenue->setText(QString("%1 ₽").arg(rev, 0, 'f', 0));

    auto settings = Database::instance().getSalarySettings(s.userId());
    double base = settings.value("base_salary").toDouble();
    double pct = Database::instance().getEmployeeServiceEarnings(s.userId(), from, to);
    m_pay->setText(QString("%1 ₽").arg(base + pct, 0, 'f', 0));

    if (s.isOwner())
        m_note->setText(QString::fromUtf8("Слева — журнал, сотрудники, касса и расчёт зарплаты. Цифра «к выплате» на этом экране предварительная: оклад плюс процент с выполненных услуг за текущий месяц, без премий и вычетов."));
    else if (s.isAdmin())
        m_note->setText(QString::fromUtf8("Основная работа администратора — журнал на сегодня. Касса нужна для аренды и закупок; выручка с услуг считается по выполненным записям отдельно."));
    else
        m_note->setText(QString::fromUtf8("В разделе «Мой день» отмечайте выполненные услуги. Процент считается только после статуса «выполнено»."));
}
