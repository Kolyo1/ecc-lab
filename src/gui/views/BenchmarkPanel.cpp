#include "gui/views/BenchmarkPanel.h"
#include "core/concurrency/BenchmarkRunner.h"
#include <QVBoxLayout>
#include <QTableWidget>
#include <QPushButton>
#include <QHeaderView>

namespace ecc::gui {

BenchmarkPanel::BenchmarkPanel(QWidget* parent) : QWidget(parent) {
    auto layout = new QVBoxLayout(this);

    auto btn = new QPushButton("Run Benchmarks", this);
    layout->addWidget(btn);

    auto table = new QTableWidget(this);
    table->setColumnCount(3);
    table->setHorizontalHeaderLabels({"Label", "Threads", "Time (ms)"});
    table->horizontalHeader()->setStretchLastSection(true);
    layout->addWidget(table);

    connect(btn, &QPushButton::clicked, this, [table](){
        table->setRowCount(0);
        BenchmarkRunner runner;
        auto entries = runner.measureSpeedup(
            [](unsigned threads){
                volatile int sum = 0;
                for(int i = 0; i < 1000000; i++) sum += i * (int)threads;
            },
            {1,2,4,8}
        );
        for(const auto& e : entries){
            int row = table->rowCount();
            table->insertRow(row);
            table->setItem(row, 0, new QTableWidgetItem(QString::fromStdString((e.label))));
            table->setItem(row, 1, new QTableWidgetItem(QString::number(e.threads)));
            table->setItem(row, 2, new QTableWidgetItem(QString::number(e.ms, 'f', 2)));
        }
    });
}

} // namespace ecc::gui
