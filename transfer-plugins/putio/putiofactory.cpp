#include "putiofactory.h"
#include "putiodialog.h"
#include "kget_debug.h"

#include <QDebug>
#include <QIcon>
#include <QMessageBox>
#include <QAction>

K_PLUGIN_CLASS_WITH_JSON(PutIoFactory, "kget_putiofactory.json")

PutIoFactory::PutIoFactory(QObject *parent, const QVariantList &args)
    : TransferFactory(parent, args)
{
}

PutIoFactory::~PutIoFactory()
{
}

const QList<QAction *> PutIoFactory::globalActions()
{
    QList<QAction *> actions;
    QAction *action = new QAction(QIcon::fromTheme("download"), "Import from Put.io...", this);
    action->setObjectName("putio_import");
    connect(action, &QAction::triggered, this, &PutIoFactory::slotOpenDialog);
    actions.append(action);
    return actions;
}

void PutIoFactory::slotOpenDialog()
{
    PutIoDialog *dlg = new PutIoDialog(nullptr);
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    dlg->show();
}

#include "putiofactory.moc"
#include "moc_putiofactory.cpp"
