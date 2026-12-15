#include "veins/modules/application/geocast/GeocastApp.h"
#include "veins/modules/mobility/traci/TraCIScenarioManager.h"
#include <fstream>
#include <iomanip>
#include <set>
#include <map>
#include <cmath>

namespace veins {

Define_Module(GeocastApp);

int GeocastApp::totalGerados = 0;
int GeocastApp::totalRecebidosTorre = 0;
int GeocastApp::totalTransmissoes = 0;
double GeocastApp::somaDelayTotal = 0.0;
double GeocastApp::somaCarryDelay = 0.0;

static std::set<int> g_pacotesEntreguesTorre;
static std::map<int, std::set<int>> g_nosAlcancadosGeocast;

void GeocastApp::initialize(int stage) {
    DemoBaseApplLayer::initialize(stage);

    if (stage == 0) {
        isRSU = par("isRSU").boolValue();

        if (isRSU) {
            totalGerados = 0;
            totalRecebidosTorre = 0;
            totalTransmissoes = 0;
            somaDelayTotal = 0.0;
            somaCarryDelay = 0.0;
            g_pacotesEntreguesTorre.clear();
            g_nosAlcancadosGeocast.clear();
        }
        bufferMensagens.clear();
    }
    else if (stage == 1) {
        rsuX = par("rsuX").doubleValue();
        rsuY = par("rsuY").doubleValue();

        if (isRSU) {
            sendTimer = new cMessage("sendTimer");
            scheduleAt(simTime() + 60.0, sendTimer);
            EV_INFO << "[GEOCAST] RSU configurada para sortear veículos emissores a cada 30s." << std::endl;
        } else {
            carryTimer = new cMessage("carryTimer");
            scheduleAt(simTime() + 5.0 + (uniform(0, 100) / 100.0), carryTimer);
        }
    }
}

void GeocastApp::handleSelfMsg(cMessage* msg) {
    if (msg == sendTimer && isRSU) {
        if (totalGerados < 25) {
            TraCIScenarioManager* manager = TraCIScenarioManagerAccess().get();
            if (manager && manager->isConnected()) {
                const auto& hosts = manager->getManagedHosts();
                if (!hosts.empty()) {
                    int idxAleatorio = intuniform(0, hosts.size() - 1);
                    auto it = hosts.begin();
                    std::advance(it, idxAleatorio);

                    cModule* vehicleHost = it->second;
                    if (vehicleHost) {
                        cModule* applModule = vehicleHost->getSubmodule("appl");
                        if (applModule) {
                            GeocastApp* app = dynamic_cast<GeocastApp*>(applModule);
                            if (app) app->iniciarDisparoGeocast();
                        }
                    }
                }
            }
            scheduleAt(simTime() + 60.0, sendTimer);
        }
    }
    else if (msg == carryTimer && !isRSU) {
        if (!bufferMensagens.empty()) {
            tentarRepassarMensagem();
        }
        scheduleAt(simTime() + 5.0, carryTimer);
    }
    else {
        DemoBaseApplLayer::handleSelfMsg(msg);
    }
}

void GeocastApp::iniciarDisparoGeocast() {
    Enter_Method_Silent();

    std::string rotaStr = par("nomeRota").stringValue();
    if (rotaStr.empty()) rotaStr = "Rota_Desconhecida";

    GeocastMessage* pkt = new GeocastMessage();
    populateWSM(pkt);

    int pktId = totalGerados++;
    pkt->setPacketId(pktId);
    pkt->setSourceId(myId);
    pkt->setCreationTime(simTime());
    pkt->setHopCount(0);
    pkt->setCarryAcumulado(0);
    pkt->setTimestampInicioCarry(simTime());

    g_nosAlcancadosGeocast[pktId].insert(myId);

    double distInicial = curPosition.distance(Coord(rsuX, rsuY));
    pkt->setDistanciaInicialRSU(distInicial);
    pkt->setMelhorDistanciaRSU(distInicial);

    std::string noOrigemStr = "node[" + std::to_string(myId) + "]";
    pkt->setHopPath(noOrigemStr.c_str());

    bufferMensagens[pktId] = pkt;

    std::string filenameRotas = "rotas_percorridas_geocast.csv";
    bool arquivoExiste = std::ifstream(filenameRotas).good();
    std::ofstream file(filenameRotas, std::ios::app);
    if (file.is_open()) {
        if (!arquivoExiste) file << "Tempos,Rota,Protocolo,ID_Mensagem,No_Atual,Caminho_Percorrido,Saltos,Evento,Distancia_Inicial_m,Carry_Delay_s,Tx_Delay_s\n";
        file << std::fixed << std::setprecision(4)
             << simTime().dbl() << ",\"" << rotaStr << "\",Geocast,"
             << pktId << "," << noOrigemStr << ",\"" << noOrigemStr
             << "\",0,DISPARO_ORIGEM," << distInicial << ",0.0000,0.0000\n";
        file.close();
    }
}

void GeocastApp::tentarRepassarMensagem() {
    if (bufferMensagens.empty()) return;

    std::string rotaStr = par("nomeRota").stringValue();
    if (rotaStr.empty()) rotaStr = "Rota_Desconhecida";
    std::string filenameRotas = "rotas_percorridas_geocast.csv";
    std::string meuNoStr = "node[" + std::to_string(myId) + "]";

    TraCIScenarioManager* manager = TraCIScenarioManagerAccess().get();
    bool managerConectado = (manager && manager->isConnected());

    Coord posMinha = mobility->getPositionAt(simTime());
    Coord posRSU(rsuX, rsuY);
    double distMinhaRSU = posMinha.distance(posRSU);

    for (auto it = bufferMensagens.begin(); it != bufferMensagens.end(); ) {
        GeocastMessage* pktRetido = it->second;
        double tempoVidaTotal = (simTime() - pktRetido->getCreationTime()).dbl();

        if (tempoVidaTotal >= 300.0) {
            simtime_t tempoNesteNo = simTime() - pktRetido->getTimestampInicioCarry();
            simtime_t carryTotalMomento = pktRetido->getCarryAcumulado() + tempoNesteNo;
            double txDelay = tempoVidaTotal - carryTotalMomento.dbl();
            if (txDelay < 0) txDelay = 0;

            std::ofstream file(filenameRotas, std::ios::app);
            if (file.is_open()) {
                std::string caminhoFalha = std::string(pktRetido->getHopPath()) + " -> [FALHA_TIMEOUT]";
                file << std::fixed << std::setprecision(4)
                     << simTime().dbl() << ",\"" << rotaStr << "\",Geocast,"
                     << pktRetido->getPacketId() << "," << meuNoStr << ",\"" << caminhoFalha << "\","
                     << pktRetido->getHopCount() << ",FALHA_TIMEOUT,"
                     << pktRetido->getDistanciaInicialRSU() << ","
                     << carryTotalMomento.dbl() << "," << txDelay << "\n";
                file.close();
            }

            delete pktRetido;
            it = bufferMensagens.erase(it);
            continue;
        }

        if (!managerConectado) {
            it++;
            continue;
        }

        std::string destinoAlvo = "";
        double menorDistanciaEncontrada = pktRetido->getMelhorDistanciaRSU();

        if (distMinhaRSU <= 150.0) {
            destinoAlvo = "RSU";
        } else {
            for (const auto& item : manager->getManagedHosts()) {
                cModule* outroVeiculo = item.second;
                if (!outroVeiculo || outroVeiculo == getParentModule()) continue;

                cModule* appOutro = outroVeiculo->getSubmodule("appl");
                if (!appOutro || dynamic_cast<GeocastApp*>(appOutro) == nullptr) continue;

                cModule* mobMod = outroVeiculo->getSubmodule("veinsmobility");
                if (!mobMod) mobMod = outroVeiculo->getSubmodule("mobility");
                if (!mobMod) continue;
                TraCIMobility* mobOutro = dynamic_cast<TraCIMobility*>(mobMod);
                if (!mobOutro) continue;

                Coord posOutro = mobOutro->getPositionAt(simTime());
                double distEntreNos = posMinha.distance(posOutro);

                if (distEntreNos <= 150.0) {
                    double distOutroRSU = posOutro.distance(posRSU);
                    if (distOutroRSU < menorDistanciaEncontrada) {
                        menorDistanciaEncontrada = distOutroRSU;
                        destinoAlvo = outroVeiculo->getFullName();
                    }
                }
            }
        }

        if (!destinoAlvo.empty()) {
            GeocastMessage* pktEnvio = pktRetido->dup();
            populateWSM(pktEnvio);
            pktEnvio->setProximoSaltoAlvo(destinoAlvo.c_str());

            simtime_t tempoNesteNo = simTime() - pktRetido->getTimestampInicioCarry();
            pktEnvio->setCarryAcumulado(pktRetido->getCarryAcumulado() + tempoNesteNo);

            totalTransmissoes++;
            sendDown(pktEnvio);

            if (destinoAlvo != "RSU") {
                delete pktRetido;
                it = bufferMensagens.erase(it);
                continue;
            }
        }
        it++;
    }
}

void GeocastApp::onWSM(BaseFrame1609_4* frame) {
    GeocastMessage* pkt = dynamic_cast<GeocastMessage*>(frame);
    if (!pkt) return;

    int pktId = pkt->getPacketId();

    if (!isRSU) g_nosAlcancadosGeocast[pktId].insert(myId);

    std::string meuNomeStr = isRSU ? "RSU" : getParentModule()->getFullName();
    std::string alvoPretendido = pkt->getProximoSaltoAlvo();

    if (alvoPretendido != meuNomeStr) return;

    std::string rotaStr = par("nomeRota").stringValue();
    if (rotaStr.empty()) rotaStr = "Rota_Desconhecida";
    std::string filenameRotas = "rotas_percorridas_geocast.csv";

    double tempoVidaTotal = (simTime() - pkt->getCreationTime()).dbl();
    std::string caminhoHistorico = pkt->getHopPath();

    if (isRSU) {
        if (g_pacotesEntreguesTorre.insert(pktId).second) {
            totalRecebidosTorre++;
            somaDelayTotal += tempoVidaTotal;

            simtime_t carryRealTotal = pkt->getCarryAcumulado();
            somaCarryDelay += carryRealTotal.dbl();

            std::string caminhoFinal = caminhoHistorico + " -> RSU";
            std::ofstream file(filenameRotas, std::ios::app);
            if (file.is_open()) {
                file << std::fixed << std::setprecision(4)
                     << simTime().dbl() << ",\"" << rotaStr << "\",Geocast,"
                     << pktId << ",RSU,\"" << caminhoFinal << "\","
                     << pkt->getHopCount() + 1 << ",ENTREGUE_RSU,"
                     << pkt->getDistanciaInicialRSU() << ","
                     << carryRealTotal.dbl() << ","
                     << (tempoVidaTotal - carryRealTotal.dbl()) << "\n";
                file.close();
            }
        }
        return;
    }

    std::string novaTrajetoria = caminhoHistorico + " -> " + meuNomeStr;
    GeocastMessage* novaMsg = pkt->dup();
    novaMsg->setHopPath(novaTrajetoria.c_str());
    novaMsg->setHopCount(novaMsg->getHopCount() + 1);

    novaMsg->setTimestampInicioCarry(simTime());

    if (bufferMensagens.find(pktId) != bufferMensagens.end()) {
        delete bufferMensagens[pktId];
    }
    bufferMensagens[pktId] = novaMsg;

    double carryAtualDbl = novaMsg->getCarryAcumulado().dbl();
    double txDelayAtual = tempoVidaTotal - carryAtualDbl;
    if (txDelayAtual < 0) txDelayAtual = 0;

    std::ofstream file(filenameRotas, std::ios::app);
    if (file.is_open()) {
        file << std::fixed << std::setprecision(4)
             << simTime().dbl() << ",\"" << rotaStr << "\",Geocast,"
             << novaMsg->getPacketId() << "," << meuNomeStr << ",\"" << novaTrajetoria << "\","
             << novaMsg->getHopCount() << ",RETRANSMISSAO,"
             << novaMsg->getDistanciaInicialRSU() << ","
             << carryAtualDbl << "," << txDelayAtual << "\n";
        file.close();
    }
}

void GeocastApp::finish() {
    if (isRSU) {
        std::string rotaStr = par("nomeRota").stringValue();
        if (rotaStr.empty()) rotaStr = "Rota_Desconhecida";
        int densidade = par("densidadeConfigurada");

        int somaNosAlcancados = 0;
        int totalMsgsMapeadas = 0;
        for (const auto& parMap : g_nosAlcancadosGeocast) {
            somaNosAlcancados += parMap.second.size();
            totalMsgsMapeadas++;
        }
        double alcanceMedioVeiculos = (totalMsgsMapeadas > 0) ? (double)somaNosAlcancados / totalMsgsMapeadas : 0.0;

        std::string filenameResumo = "resultados_geocast.csv";
        bool resumoExiste = std::ifstream(filenameResumo).good();

        std::ofstream fileResumo(filenameResumo, std::ios::app);
        if (fileResumo.is_open()) {
            if (!resumoExiste) {
                fileResumo << "Rota,Densidade,Total_Gerados,Total_Recebidos,PDR_Percent,Delay_Medio_s,Carry_Delay_Medio_s,Tx_Delay_Medio_s,Overhead,Alcance_Medio_Veiculos\n";
            }

            double pdr = (totalGerados > 0) ? ((double)totalRecebidosTorre / totalGerados) * 100.0 : 0.0;
            double delayMedio = (totalRecebidosTorre > 0) ? somaDelayTotal / totalRecebidosTorre : 0.0;
            double carryDelayMedio = (totalRecebidosTorre > 0) ? somaCarryDelay / totalRecebidosTorre : 0.0;
            double txDelayMedio = delayMedio - carryDelayMedio;
            if (txDelayMedio < 0) txDelayMedio = 0.0;

            double overhead = (totalRecebidosTorre > 0) ? (double)totalTransmissoes / totalRecebidosTorre : -1.0;

            fileResumo << std::fixed << std::setprecision(4)
                       << "\"" << rotaStr << "\"," << densidade << ","
                       << totalGerados << "," << totalRecebidosTorre << ","
                       << pdr << "," << delayMedio << "," << carryDelayMedio << ","
                       << txDelayMedio << "," << overhead << "," << alcanceMedioVeiculos << "\n";

            fileResumo.close();
        }

        totalGerados = 0;
        totalRecebidosTorre = 0;
        totalTransmissoes = 0;
        somaDelayTotal = 0.0;
        somaCarryDelay = 0.0;
        g_pacotesEntreguesTorre.clear();
        g_nosAlcancadosGeocast.clear();
    }

    if (carryTimer) {
        if (carryTimer->isScheduled()) cancelEvent(carryTimer);
        delete carryTimer;
        carryTimer = nullptr;
    }

    for (auto& parMap : bufferMensagens) {
        delete parMap.second;
    }
    bufferMensagens.clear();

    DemoBaseApplLayer::finish();
}
}
