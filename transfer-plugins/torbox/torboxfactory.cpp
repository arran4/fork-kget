#include "torboxfactory.h"
#include "torboxdialog.h"
#include "kget_debug.h"

#include <QDebug>
#include <QIcon>
#include <QMessageBox>
#include <QAction>

K_PLUGIN_CLASS_WITH_JSON(TorBoxFactory, "kget_torboxfactory.json")

TorBoxFactory::TorBoxFactory(QObject *parent, const QVariantList &args)
    : TransferFactory(parent, args)
{
}

TorBoxFactory::~TorBoxFactory()
{
}

const QList<QAction *> TorBoxFactory::globalActions()
{
    QList<QAction *> actions;
    QAction *action = new QAction(QIcon::fromTheme("download"), "Import from TorBox...", this);
    action->setObjectName("torbox_import");
    connect(action, &QAction::triggered, this, &TorBoxFactory::slotOpenDialog);
    actions.append(action);
    return actions;
}

void TorBoxFactory::slotOpenDialog()
{
    TorBoxDialog *dlg = new TorBoxDialog(nullptr);
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    dlg->show();
}

#include "torboxfactory.moc"
#include "moc_torboxfactory.cpp"
