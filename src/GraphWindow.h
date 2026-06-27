#ifndef GRAPHWINDOW_H
#define GRAPHWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QComboBox>
#include <QSpinBox>
#include <QColorDialog>
#include <QFileDialog>
#include <QMessageBox>
#include <QTextEdit>
#include <QTableWidget>
#include <QSplitter>
#include <QToolBar>
#include <QStatusBar>
#include <QAction>
#include <QMenu>
#include <QMenuBar>
#include "GraphWidget.h"



class GraphWindow : public QMainWindow
{
    Q_OBJECT
    
    void createMenus();
    void createToolBar();
    void createStatusBar();

    QPushButton *selectionButton;

    GraphWidget         *graphWidget;
    QLineEdit           *functionInput;
    QComboBox           *functionComboBox;
    QSpinBox            *pointSizeSpin;
    QPushButton         *plotButton;
    QPushButton         *clearButton;
    QPushButton         *colorButton;
    QPushButton         *bgColorButton;
    QPushButton         *loadButton;
    QPushButton         *annotationButton;
    QTextEdit           *annotationInput;
    QTableWidget        *dataTable;

public:
    GraphWindow(QWidget *parent = nullptr);

private slots:
    void toggleSelectionMode(bool enabled);
    void onPointSelected(double x, double y);
    void plotFunction();
    void clearGraph();
    void saveGraph();
    void loadFromFile();
    void addAnnotation();
    void changeLineColor();
    void changeBackgroundColor();
    void updateFunctionList();
};

#endif
