#include "view.h"
#include "tetris_adapter.h"
#include "snake_adapter.h"
#include <QApplication>
#include <QDialog>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    // Простое диалоговое окно выбора игры
    QDialog menu;
    menu.setWindowTitle("Select Game");
    menu.setFixedSize(250, 150);
    
    QVBoxLayout *layout = new QVBoxLayout(&menu);
    
    QLabel *label = new QLabel("Choose game:");
    QPushButton *tetrisBtn = new QPushButton("🎮 Tetris");
    QPushButton *snakeBtn = new QPushButton("🐍 Snake");
    
    layout->addWidget(label);
    layout->addWidget(tetrisBtn);
    layout->addWidget(snakeBtn);
    
    Adapter* adapter = nullptr;
    
    QObject::connect(tetrisBtn, &QPushButton::clicked, [&]() {
        adapter = new TetrisAdapter();
        menu.accept();
    });
    
    QObject::connect(snakeBtn, &QPushButton::clicked, [&]() {
        adapter = new SnakeAdapter();
        menu.accept();
    });
    
    // Показываем меню и ждем выбора
    menu.exec();
    
    if (adapter) {
        View view(adapter);
        view.setWindowTitle(adapter == (Adapter*)new TetrisAdapter() ? "Tetris" : "Snake");
        view.show();
        return app.exec();
    }
    
    return 0;
}