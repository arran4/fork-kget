#ifndef TORBOXDIALOG_H
#define TORBOXDIALOG_H

#include <QDialog>
#include <QListWidget>
#include <QPushButton>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QCheckBox>
#include <QLineEdit>
#include <QLabel>

class TorBoxDialog : public QDialog
{
    Q_OBJECT
public:
    explicit TorBoxDialog(QWidget *parent = nullptr);

private Q_SLOTS:
    void importSelected();
    void refreshList();
    void onReplyFinished(QNetworkReply *reply);

private:
    QListWidget *m_listWidget;
    QPushButton *m_importButton;
    QPushButton *m_refreshButton;
    QCheckBox *m_deleteCheckbox;
    QLineEdit *m_apiKeyEdit;
    QNetworkAccessManager *m_nam;

    QMap<QListWidgetItem*, int> m_itemIds;
};

#endif
