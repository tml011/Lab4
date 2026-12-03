#include "mainwindow.h"

#include <QApplication>
#include <QLibraryInfo>
#include <QPalette>
#include <QStyleFactory>
#include <QTranslator>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("VisualEditor");
    QApplication::setOrganizationName("USATU");

    // Русские надписи в стандартных диалогах Qt (цвет, кнопки и т.п.).
    QTranslator qtTranslator;
    if (qtTranslator.load(QStringLiteral("qtbase_ru"),
                          QLibraryInfo::path(QLibraryInfo::TranslationsPath))) {
        app.installTranslator(&qtTranslator);
    }

    // Fusion и светлая палитра дают одинаковый вид независимо от темы Windows.
    QApplication::setStyle(QStyleFactory::create("Fusion"));

    QPalette palette;
    palette.setColor(QPalette::Window, QColor("#f5f6f8"));
    palette.setColor(QPalette::WindowText, QColor("#2c3e50"));
    palette.setColor(QPalette::Base, QColor("#ffffff"));
    palette.setColor(QPalette::AlternateBase, QColor("#f4f6f9"));
    palette.setColor(QPalette::ToolTipBase, QColor("#ffffff"));
    palette.setColor(QPalette::ToolTipText, QColor("#2c3e50"));
    palette.setColor(QPalette::Text, QColor("#2c3e50"));
    palette.setColor(QPalette::Button, QColor("#f5f6f8"));
    palette.setColor(QPalette::ButtonText, QColor("#2c3e50"));
    palette.setColor(QPalette::BrightText, QColor("#e74c3c"));
    palette.setColor(QPalette::Link, QColor("#2d6cdf"));
    palette.setColor(QPalette::Highlight, QColor("#2d6cdf"));
    palette.setColor(QPalette::HighlightedText, QColor("#ffffff"));
    palette.setColor(QPalette::Disabled, QPalette::Text, QColor("#9aa7b8"));
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor("#9aa7b8"));
    app.setPalette(palette);

    MainWindow window;
    window.show();

    return app.exec();
}
