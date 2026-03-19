#include "premiumizedialog.h"
#include "core/kget.h"
#include "kget_debug.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMessageBox>

PremiumizeDialog::PremiumizeDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Premiumize Downloads");

    m_nam = new QNetworkAccessManager(this);

    QLabel *lbl = new QLabel("API Key:", this);
    m_apiKeyEdit = new QLineEdit(this);

    m_listWidget = new QListWidget(this);
    m_importButton = new QPushButton("Import", this);
    m_refreshButton = new QPushButton("Refresh", this);
    m_deleteCheckbox = new QCheckBox("Delete from Premiumize upon completion", this);

    connect(m_importButton, &QPushButton::clicked, this, &PremiumizeDialog::importSelected);
    connect(m_refreshButton, &QPushButton::clicked, this, &PremiumizeDialog::refreshList);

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

void PremiumizeDialog::refreshList()
{
    if (m_apiKeyEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Error", "Please enter an API Key.");
        return;
    }

    m_listWidget->clear();
    m_itemIds.clear();

    QUrl url("https://www.premiumize.me/api/folder/list");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/x-www-form-urlencoded");

    QByteArray data = "apikey=" + m_apiKeyEdit->text().toUtf8();

    QNetworkReply *reply = m_nam->post(request, data);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        this->onReplyFinished(reply);
    });
}

void PremiumizeDialog::onReplyFinished(QNetworkReply *reply)
{
    reply->deleteLater();
    if (reply->error() != QNetworkReply::NoError) {
        QMessageBox::warning(this, "Error", "Failed to fetch from Premiumize: " + reply->errorString());
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
    QJsonObject obj = doc.object();
    if (obj.contains("content")) {
        QJsonArray arr = obj["content"].toArray();
        for (int i = 0; i < arr.size(); ++i) {
            QJsonObject itemObj = arr[i].toObject();
            if (itemObj["type"].toString() == "file") {
                QString name = itemObj["name"].toString();
                QString link = itemObj["link"].toString();
                QListWidgetItem *li = new QListWidgetItem(name, m_listWidget);
                m_itemIds[li] = link;
            }
        }
    }
}

void PremiumizeDialog::importSelected()
{
    QList<QListWidgetItem*> selected = m_listWidget->selectedItems();
    for (QListWidgetItem *item : selected) {
        QString link = m_itemIds[item];
        QUrl url(link);
        KGet::addTransfer(url);
    }
    accept();
}

#include "moc_premiumizedialog.cpp"
