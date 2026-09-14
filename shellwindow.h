#ifndef SHELLWINDOW_H
#define SHELLWINDOW_H

#include <QMainWindow>
#include <QMap>

class QStackedWidget;
class QPushButton;
class QLabel;
class QButtonGroup;

class ShellWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit ShellWindow(QWidget *parent = nullptr);

signals:
    void logoutRequested();

private slots:
    void onNav(const QString &key);

private:
    void buildUi();
    QPushButton *addNav(const QString &key, const QString &title);
    void openPage(const QString &key);

    QStackedWidget *m_stack = nullptr;
    QButtonGroup *m_navGroup = nullptr;
    QLabel *m_pageTitle = nullptr;
    QLabel *m_pageHint = nullptr;
    QLabel *m_userChip = nullptr;
    QMap<QString, int> m_pageIndex;
    QMap<QString, QPushButton*> m_nav;
    QMap<QString, QString> m_titles;
    QMap<QString, QString> m_hints;
};

#endif
