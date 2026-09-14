#include "session.h"

Session &Session::instance()
{
    static Session s;
    return s;
}

void Session::setUser(int id, const QString &email, const QString &name, const QString &role)
{
    m_id = id;
    m_email = email;
    m_name = name;
    m_role = role;
}

void Session::clear()
{
    m_id = -1;
    m_email.clear();
    m_name.clear();
    m_role.clear();
}

bool Session::isActive() const { return m_id > 0; }
int Session::userId() const { return m_id; }
QString Session::email() const { return m_email; }
QString Session::name() const { return m_name; }
QString Session::role() const { return m_role; }

QString Session::roleTitle() const
{
    if (m_role == QLatin1String("Owner")) return QString::fromUtf8("Владелец");
    if (m_role == QLatin1String("Admin")) return QString::fromUtf8("Администратор");
    if (m_role == QLatin1String("Master")) return QString::fromUtf8("Мастер");
    return m_role;
}

bool Session::isOwner() const { return m_role == QLatin1String("Owner"); }
bool Session::isAdmin() const { return m_role == QLatin1String("Admin"); }
bool Session::isMaster() const { return m_role == QLatin1String("Master"); }
