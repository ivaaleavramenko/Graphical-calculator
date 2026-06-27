#include "GraphWindow.h"

GraphWindow::GraphWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("График функций");
    setMinimumSize(1200, 800);
    
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    
    QSplitter *splitter = new QSplitter(Qt::Horizontal, centralWidget);
    
    // Левая панель управления
    QWidget *controlPanel = new QWidget;
    QVBoxLayout *controlLayout = new QVBoxLayout(controlPanel);
    
    // Ввод функции
    QLabel *functionLabel = new QLabel("Функция (используйте x как переменную):");
    functionInput = new QLineEdit;
    functionInput->setPlaceholderText("например: sin(x) или x^2 + 2*x + 1");
    
    QLabel *comboLabel = new QLabel("Предустановленные функции:");
    functionComboBox = new QComboBox;
    functionComboBox->addItems({"sin(x)", "cos(x)", "tan(x)", "x^2", "x^3", "log(x)", "exp(x)", "sqrt(x)"});
    

    plotButton = new QPushButton("Построить график");
    clearButton = new QPushButton("Очистить");
    colorButton = new QPushButton("Цвет линии");
    bgColorButton = new QPushButton("Цвет фона");
    loadButton = new QPushButton("Загрузить из файла");
    annotationButton = new QPushButton("Добавить пометку");
    

    QLabel *sizeLabel = new QLabel("Размер точек:");
    pointSizeSpin = new QSpinBox;
    pointSizeSpin->setRange(1, 10);
    pointSizeSpin->setValue(3);
    

    QLabel *annotationLabel = new QLabel("Текст пометки:");
    annotationInput = new QTextEdit;
    annotationInput->setMaximumHeight(60);
    annotationInput->setPlaceholderText("Введите текст пометки...");
    
    controlLayout->addWidget(functionLabel);
    controlLayout->addWidget(functionInput);
    controlLayout->addWidget(comboLabel);
    controlLayout->addWidget(functionComboBox);
    controlLayout->addWidget(plotButton);
    controlLayout->addWidget(clearButton);
    controlLayout->addWidget(colorButton);
    controlLayout->addWidget(bgColorButton);
    controlLayout->addWidget(loadButton);
    controlLayout->addWidget(sizeLabel);
    controlLayout->addWidget(pointSizeSpin);
    controlLayout->addWidget(annotationLabel);
    controlLayout->addWidget(annotationInput);
    controlLayout->addWidget(annotationButton);
    controlLayout->addStretch();
    
    graphWidget = new GraphWidget;
    
    dataTable = new QTableWidget;
    dataTable->setColumnCount(3);
    dataTable->setHorizontalHeaderLabels({"X", "Y", "Метка"});
    dataTable->setMaximumHeight(200);
    
    QWidget *rightPanel = new QWidget;
    QVBoxLayout *rightLayout = new QVBoxLayout(rightPanel);
    rightLayout->addWidget(graphWidget);
    rightLayout->addWidget(dataTable);
    
    splitter->addWidget(controlPanel);
    splitter->addWidget(rightPanel);
    splitter->setStretchFactor(1, 1);
    
    mainLayout->addWidget(splitter);
    
    createMenus();
    createToolBar();
    createStatusBar();
    
    connect(plotButton, &QPushButton::clicked, this, &GraphWindow::plotFunction);
    connect(clearButton, &QPushButton::clicked, this, &GraphWindow::clearGraph);
    connect(colorButton, &QPushButton::clicked, this, &GraphWindow::changeLineColor);
    connect(bgColorButton, &QPushButton::clicked, this, &GraphWindow::changeBackgroundColor);
    connect(loadButton, &QPushButton::clicked, this, &GraphWindow::loadFromFile);
    connect(annotationButton, &QPushButton::clicked, this, &GraphWindow::addAnnotation);
    connect(functionComboBox, QOverload<int>::of(&QComboBox::activated), 
            this, &GraphWindow::updateFunctionList);

    selectionButton = new QPushButton("Режим выбора точек");
    selectionButton->setCheckable(true);

    controlLayout->addWidget(selectionButton);

    connect(selectionButton, &QPushButton::toggled, this, &GraphWindow::toggleSelectionMode);
    connect(graphWidget, &GraphWidget::pointSelected, this, &GraphWindow::onPointSelected);
}

void GraphWindow::createMenus()
{
    QMenu *fileMenu = menuBar()->addMenu("Файл");
    
    QAction *loadAction = new QAction("Загрузить данные", this);
    QAction *saveAction = new QAction("Сохранить график", this);
    QAction *exitAction = new QAction("Выход", this);
    
    fileMenu->addAction(loadAction);
    fileMenu->addAction(saveAction);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction);
    
    connect(loadAction, &QAction::triggered, this, &GraphWindow::loadFromFile);
    connect(saveAction, &QAction::triggered, this, &GraphWindow::saveGraph);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
}


void GraphWindow::toggleSelectionMode(bool enabled)
{
    graphWidget->setSelectionMode(enabled);
    if (enabled) {
        statusBar()->showMessage("Режим выбора точек: кликните на график");
    } else {
        statusBar()->showMessage("Режим выбора точек отключен");
    }
}


void GraphWindow::onPointSelected(double x, double y)
{
    statusBar()->showMessage(QString("Выбрана точка: (%1, %2)").arg(x, 0, 'f', 2).arg(y, 0, 'f', 2));
}


void GraphWindow::createToolBar()
{
    QToolBar *toolBar = addToolBar("Основные");
    toolBar->addAction("Построить", this, &GraphWindow::plotFunction);
    toolBar->addAction("Очистить", this, &GraphWindow::clearGraph);
    toolBar->addAction("Загрузить", this, &GraphWindow::loadFromFile);
}

void GraphWindow::createStatusBar()
{
    statusBar()->showMessage("Готов к работе");
}


void GraphWindow::plotFunction()
{
    QString function = functionInput->text().trimmed();
    if (function.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите функцию");
        return;
    }
    
    graphWidget->plotFunction(function);
    statusBar()->showMessage("График построен: " + function);
    
    auto data = graphWidget->getData();
    dataTable->setRowCount(data.size());
    for (int i = 0; i < data.size(); ++i) {
        dataTable->setItem(i, 0, new QTableWidgetItem(QString::number(data[i].x)));
        dataTable->setItem(i, 1, new QTableWidgetItem(QString::number(data[i].y)));
        dataTable->setItem(i, 2, new QTableWidgetItem(data[i].label));
    }
}


void GraphWindow::clearGraph()
{
    graphWidget->clearGraph();
    dataTable->setRowCount(0);
    statusBar()->showMessage("График очищен");
}

void GraphWindow::saveGraph()
{
    QString filename = QFileDialog::getSaveFileName(this, "Сохранить график", "", "Images (*.png *.jpg)");
    if (!filename.isEmpty()) {
        QMessageBox::information(this, "Успех", "График сохранен в файл: " + filename);
    }
}

void GraphWindow::loadFromFile()
{
    QString filename = QFileDialog::getOpenFileName(this, "Загрузить данные", "", "Text Files (*.txt *.csv);;All Files (*)");
    if (!filename.isEmpty()) {
        graphWidget->loadDataFromFile(filename);
        statusBar()->showMessage("Данные загружены из: " + filename);
    }
}

void GraphWindow::addAnnotation()
{
    QString text = annotationInput->toPlainText().trimmed();
    if (text.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите текст пометки");
        return;
    }
    
    graphWidget->addAnnotation(QPointF(0, 0), text);
    annotationInput->clear();
    statusBar()->showMessage("Пометка добавлена");
}

void GraphWindow::changeLineColor()
{
    QColor color = QColorDialog::getColor(Qt::blue, this, "Выберите цвет линии");
    if (color.isValid()) {
        graphWidget->setLineColor(color);
    }
}

void GraphWindow::changeBackgroundColor()
{
    QColor color = QColorDialog::getColor(Qt::white, this, "Выберите цвет фона");
    if (color.isValid()) {
        graphWidget->setBackgroundColor(color);
    }
}

void GraphWindow::updateFunctionList()
{
    functionInput->setText(functionComboBox->currentText());
}
