package org.car2x.veins.modules.application.baseline;

import org.car2x.veins.modules.application.ieee80211p.DemoBaseApplLayer;

simple BaselineApp extends DemoBaseApplLayer
{
    parameters:
        @class(veins::BaselineApp);
        bool isRSU = default(false);
        double sendInterval @unit(s) = default(30s);
        int densidadeConfigurada = default(50);
        double rsuX = default(2401.49);
        double rsuY = default(5483.65);
        string nomeRota = default("Rota_Desconhecida");
}