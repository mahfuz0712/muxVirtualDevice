#include "MainWindow.h"
#include "ImageInspector.h"

#include <QFileDialog>
#include <QFileInfo>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QPlainTextEdit>
#include <QVBoxLayout>
#include <QWidget>

namespace {
QLabel* makeLabel(const QString& text, QWidget* parent = nullptr)
{
    auto* label = new QLabel(text, parent);
    label->setWordWrap(true);
    return label;
}
}

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
{
    setWindowTitle("MUX Virtual Device — TB-X505X");
    resize(1100, 720);
    setMinimumSize(900, 600);

    auto* central = new QWidget(this);
    auto* root = new QVBoxLayout(central);
    root->setContentsMargins(24, 20, 24, 20);
    root->setSpacing(16);

    auto* headerRow = new QHBoxLayout;
    auto* brand = makeLabel("MUX VIRTUAL DEVICE");
    brand->setObjectName("brand");
    auto* device = makeLabel("LENOVO TB-X505X  /  RECOVERY IMAGE LAB");
    device->setObjectName("muted");
    headerRow->addWidget(brand);
    headerRow->addStretch();
    headerRow->addWidget(device);
    root->addLayout(headerRow);

    auto* intro = makeLabel("Load and inspect your actual recovery image before attempting any physical-device flash.");
    intro->setObjectName("muted");
    root->addWidget(intro);

    auto* pickerCard = new QFrame;
    pickerCard->setObjectName("card");
    auto* pickerLayout = new QVBoxLayout(pickerCard);
    pickerLayout->setContentsMargins(18, 18, 18, 18);
    pickerLayout->addWidget(makeLabel("RECOVERY IMAGE"));
    auto* pathRow = new QHBoxLayout;
    imagePath_ = new QLineEdit;
    imagePath_->setPlaceholderText("Select a recovery.img file...");
    auto* browse = new QPushButton("BROWSE");
    browse->setObjectName("secondary");
    pathRow->addWidget(imagePath_, 1);
    pathRow->addWidget(browse);
    pickerLayout->addLayout(pathRow);

    auto* actions = new QHBoxLayout;
    inspectButton_ = new QPushButton("INSPECT IMAGE");
    playButton_ = new QPushButton("PLAY");
    playButton_->setEnabled(false);
    playButton_->setToolTip("Actual TB-X505X hardware emulation backend is not implemented yet.");
    actions->addWidget(inspectButton_);
    actions->addWidget(playButton_);
    actions->addStretch();
    pickerLayout->addLayout(actions);
    root->addWidget(pickerCard);

    auto* infoCard = new QFrame;
    infoCard->setObjectName("card");
    auto* infoLayout = new QVBoxLayout(infoCard);
    infoLayout->setContentsMargins(18, 18, 18, 18);
    infoLayout->addWidget(makeLabel("IMAGE INSPECTION"));
    formatValue_ = makeLabel("Format: —");
    sizeValue_ = makeLabel("Size: —");
    hashValue_ = makeLabel("SHA-256: —");
    infoLayout->addWidget(formatValue_);
    infoLayout->addWidget(sizeValue_);
    infoLayout->addWidget(hashValue_);
    root->addWidget(infoCard);

    auto* reportCard = new QFrame;
    reportCard->setObjectName("card");
    auto* reportLayout = new QVBoxLayout(reportCard);
    reportLayout->setContentsMargins(18, 18, 18, 18);
    reportLayout->addWidget(makeLabel("INSPECTION REPORT"));
    report_ = new QPlainTextEdit;
    report_->setReadOnly(true);
    report_->setPlaceholderText("Select an image and click INSPECT IMAGE.");
    reportLayout->addWidget(report_, 1);
    root->addWidget(reportCard, 1);

    statusValue_ = makeLabel("STATUS  •  READY");
    statusValue_->setObjectName("status");
    root->addWidget(statusValue_);

    setCentralWidget(central);

    connect(browse, &QPushButton::clicked, this, &MainWindow::chooseImage);
    connect(inspectButton_, &QPushButton::clicked, this, &MainWindow::inspectImage);

    setStyleSheet(R"(
        QMainWindow, QWidget { background: #05090c; color: #d9faff; font-family: "Segoe UI"; font-size: 10pt; }
        #brand { color: #00d9f5; font-size: 19pt; font-weight: 700; letter-spacing: 2px; }
        #muted { color: #78aeb8; }
        #card { background: #0a1419; border: 1px solid #164451; border-radius: 10px; }
        QLineEdit, QPlainTextEdit { background: #03080b; border: 1px solid #1a5968; border-radius: 6px; padding: 9px; selection-background-color: #007f95; }
        QPushButton { background: #00bcd4; color: #001216; border: 0; border-radius: 6px; padding: 10px 18px; font-weight: 700; }
        QPushButton:hover { background: #35e7ff; }
        QPushButton:disabled { background: #25383d; color: #71868b; }
        QPushButton#secondary { background: #102b33; color: #00d9f5; border: 1px solid #08758a; }
        #status { color: #00d9f5; font-weight: 600; }
    )");
}

void MainWindow::chooseImage()
{
    const QString path = QFileDialog::getOpenFileName(
        this, "Select recovery image", QString(),
        "Android images (*.img *.bin);;All files (*.*)");
    if (!path.isEmpty()) {
        imagePath_->setText(path);
        formatValue_->setText("Format: —");
        sizeValue_->setText("Size: —");
        hashValue_->setText("SHA-256: —");
        report_->clear();
        setStatus("IMAGE SELECTED  •  READY TO INSPECT");
    }
}

void MainWindow::inspectImage()
{
    const QString path = imagePath_->text().trimmed();
    if (path.isEmpty() || !QFileInfo::exists(path)) {
        setStatus("ERROR  •  SELECT A VALID IMAGE FILE");
        return;
    }

    const ImageReport result = ImageInspector::inspect(path);
    if (!result.readable) {
        setStatus("ERROR  •  IMAGE COULD NOT BE READ");
        report_->setPlainText(result.warning);
        return;
    }

    formatValue_->setText("Format: " + result.format);
    sizeValue_->setText("Size: " + result.size);
    hashValue_->setText("SHA-256: " + (result.sha256.isEmpty() ? "Unavailable" : result.sha256));

    report_->setPlainText(
        "File: " + QFileInfo(path).fileName() +
        "\n\n" + result.details +
        "\n\nIMPORTANT\n" + result.warning +
        "\n\nExecution state: NOT BOOTED — inspection only.");

    setStatus("INSPECTION COMPLETE  •  NO IMAGE WAS EXECUTED");
}

void MainWindow::setStatus(const QString& text)
{
    statusValue_->setText("STATUS  •  " + text);
}
