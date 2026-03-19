#include "torboxdialog.h"
#include "core/kget.h"
#include "kget_debug.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMessageBox>

TorBoxDialog::TorBoxDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("TorBox Downloads");

    m_nam = new QNetworkAccessManager(this);

    QLabel *lbl = new QLabel("API Key:", this);
    m_apiKeyEdit = new QLineEdit(this);
    // Ideally this would be saved in KConfig, simple demo for now

    m_listWidget = new QListWidget(this);
    m_importButton = new QPushButton("Import", this);
    m_refreshButton = new QPushButton("Refresh", this);
    m_deleteCheckbox = new QCheckBox("Delete from TorBox upon completion (not fully implemented in KGet Core without hooks)", this);

    connect(m_importButton, &QPushButton::clicked, this, &TorBoxDialog::importSelected);
    connect(m_refreshButton, &QPushButton::clicked, this, &TorBoxDialog::refreshList);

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

void TorBoxDialog::refreshList()
{
    if (m_apiKeyEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Error", "Please enter an API Key.");
        return;
    }

    m_listWidget->clear();
    m_itemIds.clear();

    QNetworkRequest request(QUrl("https://api.torbox.app/v1/api/torrents/request"));
    request.setRawHeader("Authorization", QString("Bearer %1").arg(m_apiKeyEdit->text()).toUtf8());

    QNetworkReply *reply = m_nam->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        this->onReplyFinished(reply);
    });
}

void TorBoxDialog::onReplyFinished(QNetworkReply *reply)
{
    reply->deleteLater();
    if (reply->error() != QNetworkReply::NoError) {
        QMessageBox::warning(this, "Error", "Failed to fetch from TorBox: " + reply->errorString());
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
    QJsonObject obj = doc.object();
    if (obj.contains("data")) {
        QJsonArray arr = obj["data"].toArray();
        for (int i = 0; i < arr.size(); ++i) {
            QJsonObject itemObj = arr[i].toObject();
            if (itemObj["download_state"].toString() == "completed") {
                // To fetch the actual download link you usually have to hit another endpoint
                // /v1/api/torrents/requestdl with the torrent id and file_id.
                // For simplicity in this plugin implementation layout:
                QString name = itemObj["name"].toString();
                int id = itemObj["id"].toInt();
                QListWidgetItem *li = new QListWidgetItem(name, m_listWidget);
                m_itemIds[li] = id;
            }
        }
    }
}

void TorBoxDialog::importSelected()
{
    QList<QListWidgetItem*> selected = m_listWidget->selectedItems();
    for (QListWidgetItem *item : selected) {
        int id = m_itemIds[item];
        // Note: Real implementation needs to request the DL link per file
        // QNetworkRequest request(QUrl("https://api.torbox.app/v1/api/torrents/requestdl?torrent_id=" + QString::number(id) + "&file_id=1"));
        // For now, demonstrate passing the URL back to KGet.
        QUrl url("https://torbox.app/download/" + QString::number(id));
        KGet::addTransfer(url);
    }
    accept();
}

#include "moc_torboxdialog.cpp"
