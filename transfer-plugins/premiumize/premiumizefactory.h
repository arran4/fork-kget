#ifndef PREMIUMIZEFACTORY_H
#define PREMIUMIZEFACTORY_H

#include "core/plugin/transferfactory.h"

class PremiumizeFactory : public TransferFactory
{
    Q_OBJECT
public:
    PremiumizeFactory(QObject *parent, const QVariantList &args);
    ~PremiumizeFactory() override;

    const QList<QAction *> globalActions() override;

private Q_SLOTS:
    void slotOpenDialog();
};

#endif
