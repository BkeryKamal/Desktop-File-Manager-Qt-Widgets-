#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include<QFileSystemModel>
#include<QTreeView>
#include <QDir>
#include<QHBoxLayout>
#include <QHeaderView>
#include<QSplitter>
#include<QListView>

#include <QMenuBar>
#include <QInputDialog>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{

    QWidget* w = new QWidget(this);
    w->setAutoFillBackground(1);
    setWindowTitle("Qt Dual-Pane File Manager");
    resize(800, 600);
    auto* outer = new QHBoxLayout(w);
    auto* _file = new QFileSystemModel(w);
    _file->setRootPath(QDir::homePath());
    _file->setFilter(QDir::AllDirs | QDir::NoDotAndDotDot);

    auto* _file_list= new QFileSystemModel(w);
    _file_list->setRootPath(QDir::homePath());


    auto* tree = new QTreeView(w);
    tree->maximumSize();
    tree->setColumnHidden(1, true); // Hide Size
    tree->setColumnHidden(2, true); // Hide Type
    tree->setColumnHidden(3, true); // Hide Date
    tree->setModel(_file);
    tree->setAnimated(1);
    tree->setSortingEnabled(1);

    auto* listView = new QListView();
    listView->setModel(_file_list);

    // 5. Menu / Actions for File Operations
    QMenu *fileMenu = menuBar()->addMenu("&Edit");
    fileMenu->addAction("New Folder", w, [=]() {
        QModelIndex index = listView->currentIndex();
        if (!index.isValid()) return;

        QString name = QInputDialog::getText(w, "New Folder", "Enter folder name:");
        if (!name.isEmpty()) {
            // _file->mkdir(index, name);
        }
    });
    fileMenu->addAction("Delete", w, [=]() {
        QModelIndex index = listView->currentIndex();
        if (!index.isValid()) return;

        bool ok = false;
        if (_file->isDir(index)) {
            // ok = _file->rmdir(index);
        } else {
            // ok = _file->remove(index);
        }

        if (!ok) {
            QMessageBox::warning(w, "Error", "Could not delete item. Check permissions.");
        }
    });

    auto* splitter = new QSplitter(Qt::Horizontal, this);
    splitter->addWidget(tree);
    splitter->addWidget(listView);
    setCentralWidget(splitter);

    // listView->setRootIndex(homeIndex);

    tree->setRootIndex(_file->index(QDir::homePath()));
    listView->setRootIndex(_file_list->index(QDir::homePath()));
    QObject::connect(tree, &QTreeView::clicked, w, [=](const QModelIndex &index){
        // tree->setRootIndex(_file->index(QDir::homePath()));


            listView->setRootIndex(_file_list->setRootPath(_file->filePath(index)));


    });

    QObject::connect(listView, &QListView::doubleClicked, w, [=](const QModelIndex &index) {
        if (_file_list->isDir(index)) {
            tree->setCurrentIndex(index);
            tree->scrollTo(index);
            listView->setRootIndex(index);
        }

    });


//    QTreeView::





    // ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

