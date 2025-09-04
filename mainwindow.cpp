#include "mainwindow.h"
#include "ui_mainwindow.h"

#include<QTcpserver>
#include<QtNetwork>
MainWindow::MainWindow(QWidget *parent) ://定义构造函数
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
 /* QTcpServer  *mserver=new QTcpServer;
    mserver->listen(QHostAddress::Any,0); */


}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButtonstart_clicked()
{



    // 创建客户端socket
    msocket = new QTcpSocket(this);

    // 连接到服务器（使用与服务器相同的端口）
    msocket->connectToHost("127.0.0.1", ui->spinBox->value());

    // 设置收到数据时的处理（与服务器接收代码完全对应）
    QObject::connect(msocket, &QTcpSocket::readyRead, this, [&](){
        QByteArray arr = msocket->readAll();
        QString str(arr);
        ui->lineEdit->setText(str);
    });
}

void MainWindow::on_pushButtonsend_clicked()
{
    QString str = ui->lineEdit_2->text();
    QByteArray arr = str.toUtf8();
    msocket->write(arr);
}

