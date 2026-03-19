#ifndef TORBOXFACTORY_H
#define TORBOXFACTORY_H

#include "core/plugin/transferfactory.h"

class TorBoxFactory : public TransferFactory
{
    Q_OBJECT
public:
    TorBoxFactory(QObject *parent, const QVariantList &args);
    ~TorBoxFactory() override;

    const QList<QAction *> globalActions() override;

private Q_SLOTS:
    void slotOpenDialog();
};

#endif
