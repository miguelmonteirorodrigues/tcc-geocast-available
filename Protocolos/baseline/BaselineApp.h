#pragma once

#include "veins/modules/application/ieee80211p/DemoBaseApplLayer.h"
#include "veins/modules/application/baseline/BaselineMessage_m.h"

namespace veins {

class VEINS_API BaselineApp : public DemoBaseApplLayer {
public:
    virtual void initialize(int stage) override;
    virtual void finish() override;

protected:
    virtual void handleSelfMsg(cMessage* msg) override;
    virtual void onWSM(BaseFrame1609_4* frame) override;
    virtual void iniciarDisparoBaseline();

private:
    bool isRSU = false;
    cMessage* sendTimer = nullptr;
    static int totalGerados;
    static int totalRecebidosTorre;
    static int totalTransmissoes;
    static double somaDelayTotal;
};
}
