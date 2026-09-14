#ifndef SESSION_H
#define SESSION_H

#include <QString>

class Session
{
public:
    static Session &instance();

    void setUser(int id, const QString &email, const QString &name, const QString &role);
    void clear();

    bool isActive() const;
    int userId() const;
    QString email() const;
    QString name() const;
    QString role() const;
    QString roleTitle() const;
    bool isOwner() const;
    bool isAdmin() const;
    bool isMaster() const;

private:
    Session() = default;
    int m_id = -1;
    QString m_email;
    QString m_name;
    QString m_role;
};

#endif
