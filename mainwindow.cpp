#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QSerialPort>
#include <QSerialPortInfo>
QByteArray buffer;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    serial = new QSerialPort(this);

    updatePorts();

    // выбор порта
    connect(ui->comboPorts, SIGNAL(currentIndexChanged(int)),
            this, SLOT(onPortChanged(int)));

    // чтение данных
    connect(serial, &QSerialPort::readyRead,
            this, &MainWindow::readData);

    // кнопки
    connect(ui->btn1, &QPushButton::clicked, [=]{ sendCommand("HC00"); });
    connect(ui->btn2, &QPushButton::clicked, [=]{ sendCommand("HC02"); });
    connect(ui->btn3, &QPushButton::clicked, [=]{ sendCommand("HC08"); });
    connect(ui->btn4, &QPushButton::clicked, [=]{ sendCommand("HC32"); });
    connect(ui->btn5, &QPushButton::clicked, [=]{ sendCommand("HC74"); });
    connect(ui->btn6, &QPushButton::clicked, [=]{ sendCommand("HC109"); });
}

MainWindow::~MainWindow()
{
    if (serial->isOpen())
        serial->close();

    delete ui;
}

// обновление списка портов
void MainWindow::updatePorts()
{
    ui->comboPorts->clear();

    const auto ports = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &port : ports)
    {
        ui->comboPorts->addItem(port.portName());
    }
}

// смена порта
void MainWindow::onPortChanged(int index)
{
    if (serial->isOpen())
        serial->close();

    QString portName = ui->comboPorts->itemText(index);

    serial->setPortName(portName);
    serial->setBaudRate(QSerialPort::Baud115200);

    if (!serial->open(QIODevice::ReadWrite))
    {
        ui->textReceived->setText("Error opening port");
    }
    else
    {
        ui->textReceived->setText("Port opened: " + portName);
    }
}

// отправка команды
void MainWindow::sendCommand(const QString &cmd)
{
    if (!serial->isOpen())
    {
        ui->textReceived->setText("Port not open");
        return;
    }

    QByteArray data = cmd.toUtf8();
    data.append('\r\n');

    serial->write(data);

    ui->textSent->setText(cmd);
}

// чтение данных
void MainWindow::readData()
{
    buffer.append(serial->readAll());

    int index;
    while ((index = buffer.indexOf('\n')) != -1)
    {
        QByteArray line = buffer.left(index);
        buffer.remove(0, index + 1);

        QString text = QString::fromUtf8(line);

        ui->textReceived->append(text);
    }
}