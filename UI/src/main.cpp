#include <QApplication>
#include <QPushButton>
#include <QLocalSocket>
#include <QVBoxLayout>
#include <QWidget>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>
#include <QLabel>
#include <QElapsedTimer>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    QVBoxLayout layout(&window);

    QPushButton button("Click me!");
    button.setProperty("widgetName", "testButton");
    layout.addWidget(&button);

    QLabel textLabel("Hello, world!");
    layout.addWidget(&textLabel);

    // Socket
    QLocalSocket socket;
    socket.connectToServer("/tmp/ide_bun.sock");

    if (!socket.waitForConnected(1000))
    {
        qWarning() << "oh god nee toch";
    }
    else
    {
        qDebug() << "Connected to Bun backend.";
    }

    static QElapsedTimer ipcTimer;

    // send to ipc
    QObject::connect(&button, &QPushButton::clicked, [&]()
                     {
        QJsonObject msg;
        msg["event"] = "button_click";
        msg["id"] = 1;
        msg["payload"] = "Run Build";
        msg["widgetName"] = button.property("widgetName").toString();

        QJsonDocument doc(msg);
        QByteArray data = doc.toJson(QJsonDocument::Compact) + "\n";

        ipcTimer.start(); 

        socket.write(data);
        socket.flush();

        qDebug() << "Sent to Bun:" << data; });

    // print bun reply
    QObject::connect(&socket, &QLocalSocket::readyRead, [&]()
                     {
        QByteArray data = socket.readAll();

        // Parse reply
        QJsonDocument replyDoc = QJsonDocument::fromJson(data);
        if (replyDoc.isObject()) {
            QJsonObject replyObj = replyDoc.object();
            qDebug() << "Bun replied with ID:" << replyObj["replyTo"].toInt();
            qDebug() << "Bun replied with status:" << replyObj["status"].toString();
            qDebug() << "Bun replied with message:" << replyObj["message"].toString();
            textLabel.setText(replyObj["message"].toString());
            qDebug() << "IPC roundtrip took" << ipcTimer.elapsed() << "ms";
        }
    });

    window.setWindowTitle("TeunIDE");
    window.show();

    return app.exec();
}