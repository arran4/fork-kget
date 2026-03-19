#ifndef PUTIOFACTORY_H
#define PUTIOFACTORY_H

#include "core/plugin/transferfactory.h"

class PutIoFactory : public TransferFactory
{
    Q_OBJECT
public:
    PutIoFactory(QObject *parent, const QVariantList &args);
    ~PutIoFactory() override;

    const QList<QAction *> globalActions() override;

private Q_SLOTS:
    void slotOpenDialog();
};

#endif
