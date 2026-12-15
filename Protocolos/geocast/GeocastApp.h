#pragma once

#include <set>
#include <string>
#include <map>
#include "veins/modules/application/ieee80211p/DemoBaseApplLayer.h"
#include "veins/modules/application/geocast/GeocastMessage_m.h"
#include "veins/modules/mobility/traci/TraCIMobility.h"

namespace veins {

class GeocastApp : public DemoBaseApplLayer {
  public:
    void iniciarDisparoGeocast();
    void tentarRepassarMensagem();

  protected:
    virtual void initialize(int stage) override;
    virtual void onWSM(BaseFrame1609_4* frame) override;
    virtual void handleSelfMsg(cMessage* msg) override;
    virtual void finish() override;

    bool isRSU = false;
    double rsuX = 2401.49;
    double rsuY = 5483.65;

    cMessage* sendTimer = nullptr;
    cMessage* carryTimer = nullptr;
    std::map<int, GeocastMessage*> bufferMensagens;

    static int totalGerados;
    static int totalRecebidosTorre;
    static int totalTransmissoes;
    static double somaDelayTotal;
    static double somaCarryDelay;
};

} // namespace veins
