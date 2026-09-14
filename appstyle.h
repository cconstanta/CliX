#ifndef APPSTYLE_H
#define APPSTYLE_H

#include <QString>

namespace AppStyle {

inline QString applicationQss()
{
    return QStringLiteral(R"(
* { font-family: "Segoe UI", "PT Sans", "Noto Sans", sans-serif; }

QMainWindow, QWidget#shellRoot {
    background: #F3F4F6;
    color: #111827;
}

QWidget#sidebar {
    background: #142033;
}

QLabel#brandMark {
    color: #F8FAFC;
    font-size: 20px;
    font-weight: 700;
    letter-spacing: 1px;
}

QLabel#brandSub {
    color: #94A3B8;
    font-size: 11px;
}

QPushButton#navBtn {
    background: transparent;
    color: #CBD5E1;
    border: none;
    border-radius: 8px;
    text-align: left;
    padding: 10px 14px;
    font-size: 13px;
    font-weight: 500;
}
QPushButton#navBtn:hover { background: #1E334F; color: #FFFFFF; }
QPushButton#navBtn:checked {
    background: #0F766E;
    color: #FFFFFF;
    font-weight: 600;
}

QPushButton#logoutBtn {
    background: transparent;
    color: #94A3B8;
    border: 1px solid #334155;
    border-radius: 8px;
    padding: 8px 12px;
}
QPushButton#logoutBtn:hover { background: #1E334F; color: #F8FAFC; }

QWidget#topBar {
    background: #FFFFFF;
    border-bottom: 1px solid #E5E7EB;
}

QLabel#pageTitle {
    font-size: 18px;
    font-weight: 650;
    color: #111827;
}

QLabel#pageHint { color: #6B7280; font-size: 12px; }

QLabel#userChip {
    color: #334155;
    font-size: 12px;
}

QFrame#card, QFrame#statCard {
    background: #FFFFFF;
    border: 1px solid #E5E7EB;
    border-radius: 10px;
}

QLabel#statValue {
    font-size: 22px;
    font-weight: 700;
    color: #111827;
}
QLabel#statCaption { color: #6B7280; font-size: 12px; }

QLineEdit, QComboBox, QDateEdit, QTimeEdit, QTextEdit {
    background: #FFFFFF;
    border: 1px solid #D1D5DB;
    border-radius: 8px;
    padding: 7px 10px;
    min-height: 20px;
    selection-background-color: #0F766E;
}
QLineEdit:focus, QComboBox:focus, QDateEdit:focus, QTimeEdit:focus {
    border: 1px solid #0F766E;
}

QPushButton {
    background: #0F766E;
    color: #FFFFFF;
    border: none;
    border-radius: 8px;
    padding: 8px 16px;
    font-weight: 600;
}
QPushButton:hover { background: #0D9488; }
QPushButton:pressed { background: #115E59; }
QPushButton:disabled { background: #CBD5E1; color: #F8FAFC; }

QPushButton#secondaryBtn {
    background: #FFFFFF;
    color: #134E4A;
    border: 1px solid #99F6E4;
}
QPushButton#secondaryBtn:hover { background: #F0FDFA; }

QPushButton#dangerBtn {
    background: #FFFFFF;
    color: #B91C1C;
    border: 1px solid #FECACA;
}
QPushButton#dangerBtn:hover { background: #FEF2F2; }

QTableWidget {
    background: #FFFFFF;
    border: 1px solid #E5E7EB;
    border-radius: 8px;
    gridline-color: #F3F4F6;
    selection-background-color: #CCFBF1;
    selection-color: #134E4A;
}
QHeaderView::section {
    background: #F8FAFC;
    color: #475569;
    border: none;
    border-bottom: 1px solid #E5E7EB;
    border-right: 1px solid #F3F4F6;
    padding: 8px;
    font-weight: 600;
    font-size: 12px;
}

QScrollArea { border: none; background: transparent; }
QScrollBar:vertical { width: 10px; background: transparent; }
QScrollBar::handle:vertical { background: #CBD5E1; border-radius: 5px; min-height: 30px; }

QProgressBar {
    border: none;
    background: #E5E7EB;
    border-radius: 6px;
    text-align: center;
    color: #111827;
    height: 12px;
}
QProgressBar::chunk { background: #0F766E; border-radius: 6px; }
)");
}

inline QString authQss()
{
    return QStringLiteral(R"(
QWidget#authRoot { background: #F3F4F6; }
QWidget#brandPanel { background: #142033; }
QLabel#authLogo { color: #F8FAFC; font-size: 28px; font-weight: 700; letter-spacing: 2px; }
QLabel#authTag { color: #99F6E4; font-size: 13px; }
QLabel#authPitch { color: #CBD5E1; font-size: 13px; }
QFrame#authCard {
    background: #FFFFFF;
    border: 1px solid #E5E7EB;
    border-radius: 12px;
}
QLabel#authTitle { font-size: 22px; font-weight: 700; color: #111827; }
QLabel#authLead { color: #6B7280; font-size: 13px; }
QLineEdit {
    border: 1px solid #D1D5DB;
    border-radius: 8px;
    padding: 9px 12px;
    min-height: 22px;
    background: #FFFFFF;
}
QLineEdit:focus { border: 1px solid #0F766E; }
QPushButton#primaryAuth {
    background: #0F766E;
    color: white;
    border: none;
    border-radius: 8px;
    padding: 10px;
    font-weight: 600;
}
QPushButton#primaryAuth:hover { background: #0D9488; }
QPushButton#linkAuth {
    background: transparent;
    color: #0F766E;
    border: none;
    font-weight: 600;
}
)");
}

}

#endif
