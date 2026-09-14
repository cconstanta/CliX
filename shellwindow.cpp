#include "shellwindow.h"
#include "session.h"
#include "dashboard.h"
#include "schedulewindow.h"
#include "workwindow.h"
#include "employeeswindow.h"
#include "financeswindow.h"
#include "payrollwindow.h"
#include "salarywindow.h"

#include <QtWidgets>

ShellWindow::ShellWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle(QString::fromUtf8("CliX — салон"));
    resize(1280, 800);
    setMinimumSize(1100, 680);
    buildUi();
}

QPushButton *ShellWindow::addNav(const QString &key, const QString &title)
{
    auto *btn = new QPushButton(title);
    btn->setObjectName("navBtn");
    btn->setCheckable(true);
    btn->setCursor(Qt::PointingHandCursor);
    m_nav.insert(key, btn);
    m_navGroup->addButton(btn);
    connect(btn, &QPushButton::clicked, this, [this, key]() { onNav(key); });
    return btn;
}

void ShellWindow::buildUi()
{
    auto *root = new QWidget;
    root->setObjectName("shellRoot");
    setCentralWidget(root);

    auto *outer = new QHBoxLayout(root);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(0);

    auto *side = new QWidget;
    side->setObjectName("sidebar");
    side->setFixedWidth(232);
    auto *sl = new QVBoxLayout(side);
    sl->setContentsMargins(16, 22, 16, 16);
    sl->setSpacing(6);

    auto *brand = new QLabel("CLIX");
    brand->setObjectName("brandMark");
    auto *sub = new QLabel(QString::fromUtf8("Рабочее место салона"));
    sub->setObjectName("brandSub");
    sl->addWidget(brand);
    sl->addWidget(sub);
    sl->addSpacing(18);

    m_navGroup = new QButtonGroup(this);
    m_navGroup->setExclusive(true);

    sl->addWidget(addNav("home", QString::fromUtf8("Сводка")));
    if (!Session::instance().isMaster())
        sl->addWidget(addNav("schedule", QString::fromUtf8("Журнал")));
    if (Session::instance().isMaster())
        sl->addWidget(addNav("work", QString::fromUtf8("Мой день")));
    if (Session::instance().isOwner())
        sl->addWidget(addNav("people", QString::fromUtf8("Сотрудники")));
    if (!Session::instance().isMaster())
        sl->addWidget(addNav("cash", QString::fromUtf8("Касса")));
    if (Session::instance().isOwner())
        sl->addWidget(addNav("pay", QString::fromUtf8("Зарплаты")));
    if (!Session::instance().isOwner())
        sl->addWidget(addNav("mysalary", QString::fromUtf8("Моя зарплата")));

    sl->addStretch();

    auto *who = new QLabel(Session::instance().name() + "\n" + Session::instance().roleTitle());
    who->setStyleSheet("color:#94A3B8;font-size:12px;");
    sl->addWidget(who);

    auto *out = new QPushButton(QString::fromUtf8("Выйти"));
    out->setObjectName("logoutBtn");
    out->setCursor(Qt::PointingHandCursor);
    connect(out, &QPushButton::clicked, this, &ShellWindow::logoutRequested);
    sl->addWidget(out);

    auto *main = new QWidget;
    auto *ml = new QVBoxLayout(main);
    ml->setContentsMargins(0, 0, 0, 0);
    ml->setSpacing(0);

    auto *top = new QWidget;
    top->setObjectName("topBar");
    top->setFixedHeight(58);
    auto *tl = new QHBoxLayout(top);
    tl->setContentsMargins(24, 0, 24, 0);
    m_pageTitle = new QLabel;
    m_pageTitle->setObjectName("pageTitle");
    m_pageHint = new QLabel;
    m_pageHint->setObjectName("pageHint");
    auto *titles = new QVBoxLayout;
    titles->setSpacing(0);
    titles->addWidget(m_pageTitle);
    titles->addWidget(m_pageHint);
    tl->addLayout(titles);
    tl->addStretch();
    m_userChip = new QLabel(Session::instance().email());
    m_userChip->setObjectName("userChip");
    tl->addWidget(m_userChip);

    m_stack = new QStackedWidget;

    auto addPage = [this](const QString &key, QWidget *w) {
        m_pageIndex.insert(key, m_stack->addWidget(w));
    };

    addPage("home", new DashboardPage(m_stack));
    if (!Session::instance().isMaster())
        addPage("schedule", new ScheduleWindow(m_stack));
    if (Session::instance().isMaster())
        addPage("work", new WorkWindow(Session::instance().userId(), m_stack));
    if (Session::instance().isOwner())
        addPage("people", new EmployeesWindow(m_stack));
    if (!Session::instance().isMaster())
        addPage("cash", new FinancesWindow(m_stack));
    if (Session::instance().isOwner())
        addPage("pay", new PayrollWindow(m_stack));
    if (!Session::instance().isOwner())
        addPage("mysalary", new SalaryWindow(Session::instance().userId(), m_stack));

    m_titles["home"] = QString::fromUtf8("Сводка");
    m_hints["home"] = QString::fromUtf8("Коротко по салону на сегодня");
    m_titles["schedule"] = QString::fromUtf8("Журнал");
    m_hints["schedule"] = QString::fromUtf8("Записи мастеров на выбранную дату");
    m_titles["work"] = QString::fromUtf8("Мой день");
    m_hints["work"] = QString::fromUtf8("Ваши клиенты и статусы услуг");
    m_titles["people"] = QString::fromUtf8("Сотрудники");
    m_hints["people"] = QString::fromUtf8("Роли, приглашения, доступ");
    m_titles["cash"] = QString::fromUtf8("Касса");
    m_hints["cash"] = QString::fromUtf8("Выручка услуг и ручные операции");
    m_titles["pay"] = QString::fromUtf8("Зарплаты");
    m_hints["pay"] = QString::fromUtf8("Оклад, процент, премии и вычеты");
    m_titles["mysalary"] = QString::fromUtf8("Моя зарплата");
    m_hints["mysalary"] = QString::fromUtf8("Расчёт за текущий месяц");

    ml->addWidget(top);
    ml->addWidget(m_stack, 1);

    outer->addWidget(side);
    outer->addWidget(main, 1);

    if (m_nav.contains("home"))
        m_nav["home"]->setChecked(true);
    openPage("home");
}

void ShellWindow::onNav(const QString &key)
{
    openPage(key);
}

void ShellWindow::openPage(const QString &key)
{
    if (!m_pageIndex.contains(key))
        return;
    m_stack->setCurrentIndex(m_pageIndex.value(key));
    m_pageTitle->setText(m_titles.value(key));
    m_pageHint->setText(m_hints.value(key));
    if (auto *dash = qobject_cast<DashboardPage*>(m_stack->currentWidget()))
        dash->refresh();
}
