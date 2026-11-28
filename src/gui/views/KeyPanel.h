#pragma once
#include <QWidget>
#include <QTextEdit>
#include <QPushButton>


namespace ecc::gui {

class KeyPanel : public QWidget {
    Q_OBJECT
public:
    explicit KeyPanel(QWidget* parent = nullptr);
private:
    QTextEdit* output_;
    QPushButton* genButton_;
};

} // namespace ecc::gui
