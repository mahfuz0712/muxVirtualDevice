#pragma once

#include <QMainWindow>

class QLineEdit;
class QLabel;
class QPushButton;
class QPlainTextEdit;

class MainWindow final : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void chooseImage();
    void inspectImage();

private:
    void setStatus(const QString& text);

    QLineEdit* imagePath_ = nullptr;
    QLabel* formatValue_ = nullptr;
    QLabel* sizeValue_ = nullptr;
    QLabel* hashValue_ = nullptr;
    QLabel* statusValue_ = nullptr;
    QPlainTextEdit* report_ = nullptr;
    QPushButton* inspectButton_ = nullptr;
    QPushButton* playButton_ = nullptr;
};
