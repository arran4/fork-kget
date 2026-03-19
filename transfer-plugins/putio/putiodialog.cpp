#include "putiodialog.h"
#include "core/kget.h"
#include "kget_debug.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMessageBox>

PutIoDialog::PutIoDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Put.io Downloads");

    m_nam = new QNetworkAccessManager(this);

    QLabel *lbl = new QLabel("OAuth Token:", this);
    m_apiKeyEdit = new QLineEdit(this);

    m_listWidget = new QListWidget(this);
    m_importButton = new QPushButton("Import", this);
    m_refreshButton = new QPushButton("Refresh", this);
    m_deleteCheckbox = new QCheckBox("Delete from Put.io upon completion", this);

    connect(m_importButton, &QPushButton::clicked, this, &PutIoDialog::importSelected);
    connect(m_refreshButton, &QPushButton::clicked, this, &PutIoDialog::refreshList);

    QVBoxLayout *layout = new QVBoxLayout(this);

    QHBoxLayout *keyLayout = new QHBoxLayout();
    keyLayout->addWidget(lbl);
    keyLayout->addWidget(m_apiKeyEdit);
    layout->addLayout(keyLayout);

    layout->addWidget(m_listWidget);
    layout->addWidget(m_deleteCheckbox);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addWidget(m_refreshButton);
    btnLayout->addStretch();
    btnLayout->addWidget(m_importButton);

    layout->addLayout(btnLayout);
}

void PutIoDialog::refreshList()
{
    if (m_apiKeyEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Error", "Please enter an OAuth Token.");
        return;
    }

    m_listWidget->clear();
    m_itemIds.clear();

    QNetworkRequest request(QUrl("https://api.put.io/v2/files/list"));
    request.setRawHeader("Authorization", QString("Bearer %1").arg(m_apiKeyEdit->text()).toUtf8());

    QNetworkReply *reply = m_nam->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        this->onReplyFinished(reply);
    });
}

void PutIoDialog::onReplyFinished(QNetworkReply *reply)
{
    reply->deleteLater();
    if (reply->error() != QNetworkReply::NoError) {
        QMessageBox::warning(this, "Error", "Failed to fetch from Put.io: " + reply->errorString());
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
    QJsonObject obj = doc.object();
    if (obj.contains("files")) {
        QJsonArray arr = obj["files"].toArray();
        for (int i = 0; i < arr.size(); ++i) {
            QJsonObject itemObj = arr[i].toObject();
            if (itemObj["file_type"].toString() == "FILE") {
                QString name = itemObj["name"].toString();
                int id = itemObj["id"].toInt();
                QListWidgetItem *li = new QListWidgetItem(name, m_listWidget);
                m_itemIds[li] = id;
            }
        }
    }
}

void PutIoDialog::importSelected()
{
    QList<QListWidgetItem*> selected = m_listWidget->selectedItems();
    for (QListWidgetItem *item : selected) {
        int id = m_itemIds[item];
        // Note: Real implementation uses /files/ID/download endpoint
        // For simplicity, pass to KGet as standard URL:
        QUrl url("https://api.put.io/v2/files/" + QString::number(id) + "/download?oauth_token=" + m_apiKeyEdit->text());
        KGet::addTransfer(url);
    }
    accept();
}

#include "moc_putiodialog.cpp"
