#include "premiumizefactory.h"
#include "premiumizedialog.h"
#include "kget_debug.h"

#include <QDebug>
#include <QIcon>
#include <QMessageBox>
#include <QAction>

K_PLUGIN_CLASS_WITH_JSON(PremiumizeFactory, "kget_premiumizefactory.json")

PremiumizeFactory::PremiumizeFactory(QObject *parent, const QVariantList &args)
    : TransferFactory(parent, args)
{
}

PremiumizeFactory::~PremiumizeFactory()
{
}

const QList<QAction *> PremiumizeFactory::globalActions()
{
    QList<QAction *> actions;
    QAction *action = new QAction(QIcon::fromTheme("download"), "Import from Premiumize...", this);
    action->setObjectName("premiumize_import");
    connect(action, &QAction::triggered, this, &PremiumizeFactory::slotOpenDialog);
    actions.append(action);
    return actions;
}

void PremiumizeFactory::slotOpenDialog()
{
    PremiumizeDialog *dlg = new PremiumizeDialog(nullptr);
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    dlg->show();
}

#include "premiumizefactory.moc"
#include "moc_premiumizefactory.cpp"
