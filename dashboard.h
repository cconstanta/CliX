#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QWidget>

class QLabel;

class DashboardPage : public QWidget
{
    Q_OBJECT
public:
    explicit DashboardPage(QWidget *parent = nullptr);
    void refresh();

private:
    QLabel *m_hello = nullptr;
    QLabel *m_date = nullptr;
    QLabel *m_booked = nullptr;
    QLabel *m_done = nullptr;
    QLabel *m_revenue = nullptr;
    QLabel *m_pay = nullptr;
    QLabel *m_note = nullptr;
};

#endif
