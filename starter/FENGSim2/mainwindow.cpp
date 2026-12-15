#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include "vtkwidget.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    VTKWidget* vtkWidget = new VTKWidget();
    this->setCentralWidget(vtkWidget);
}

MainWindow::~MainWindow()
{
    delete ui;
}

