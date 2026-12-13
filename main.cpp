#include "GarmentViewport.h"

#include <QApplication>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QMainWindow>
#include <QPushButton>
#include <QVBoxLayout>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("SAA PHENIOX CLOTHES");
    window.resize(1080, 700);

    auto *editor = new QWidget;
    window.setCentralWidget(editor);

    auto *Layout = new QHBoxLayout(editor);

    /*Left Side: Garment preview and movement gizmo*/
    auto *viewport = new GarmentViewport;
    Layout->addWidget(viewport, 1);

    /*Rigth side: garment presents and contorls*/
    auto *sidebar = new QWidget;
    sidebar->setFixedWidth(225);
    auto *tools = new QVBoxLayout(sidebar);
    Layout->addWidget(sidebar);

    auto *box = new QGroupBox("Garment presets");
    auto *boxLayout = new QVBoxLayout(box);

    auto *presets = new QListWidget;
    presets -> addItems({"Shirt", "T-shirt", "Jacket", "Sweater", "Tactical Vest", "Boots"});
    presets -> setMinimumHeight(218);
    boxLayout->addWidget(box);
    tools->addWidget(box);

    auto *reset = new QPushButton("Reset positions");
    tools->addWidget(reset);

    auto *hint = new QLabel ("Drag a colored axis.\nRigth-drag to orbit");
    hint -> setWordWrap(true);
    tools->addWidget(hint);
    tools->addStretch();

    QObject::connect(presets, &QListWidget::currentRowChanged, viewport, [viewport](int row)
    {
        if (row >= 0)
        {
            viewport->selectGarment(static_cast<Garment>(row));
        }
    });

    QObject::connect(reset, &QPushButton::clicked, viewport, &GarmentViewport::resetGarment);

    presets->setCurrentRow(static_cast<int>(Garment::Jacket));

    app.setStyleSheet(R"(QWidget{ background: #191e25; color: #e4eaf1; font-size: 14px;} QGroupBox {border: 1px solid #404957 border-raduis: 7px; margin-top: 12px; padding: 9px 3px 3px; font-weigth: bold;} QGroupBox::tile {subcontrol-origin: margin; left: 10px; padding: 0 4px;} QListWidget {border: none; outline: none;} QListWidget::item {padding: 6px} QListWidget::item:select {backgorund: #504574; color: white;} QPushButton {background: #303945; border: 1px solid #495463; border-raduis: 5px; padding: 7px;} QPushButton:hover {background: #414a59;} QLabel{color: #abb8c6;})");

    window.show();
    return app.exec();
}