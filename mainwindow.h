#include <QMainWindow>
#include <QSerialPort>
#include <QSerialPortInfo>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void sendCommand(const QString &cmd);
    void readData();
    void updatePorts();
    void onPortChanged(int index);

private:
    Ui::MainWindow *ui;
    QSerialPort *serial;
};