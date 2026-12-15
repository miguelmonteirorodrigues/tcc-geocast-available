#include "veins/modules/application/baseline/BaselineApp.h"
#include "veins/modules/mobility/traci/TraCIScenarioManager.h"
#include <fstream>
#include <iomanip>
#include <set>
#include <map>

namespace veins {

Define_Module(BaselineApp);

int BaselineApp::totalGerados = 0;
int BaselineApp::totalRecebidosTorre = 0;
int BaselineApp::totalTransmissoes = 0;
double BaselineApp::somaDelayTotal = 0.0;

static std::set<int> g_pacotesEntreguesTorreBaseline;
static std::map<int, std::set<int>> g_pacotesVistosPorNoBaseline;
static std::map<int, std::set<int>> g_nosAlcancadosBaseline;

void BaselineApp::initialize(int stage) {
    DemoBaseApplLayer::initialize(stage);

    if (stage == 0) {
        isRSU = par("isRSU").boolValue();

        if (isRSU) {
            totalGerados = 0;
            totalRecebidosTorre = 0;
            totalTransmissoes = 0;
            somaDelayTotal = 0.0;
            g_pacotesEntreguesTorreBaseline.clear();
            g_pacotesVistosPorNoBaseline.clear();
            g_nosAlcancadosBaseline.clear();
        }
    }
    else if (stage == 1) {
        if (isRSU) {
            sendTimer = new cMessage("sendTimer");

            scheduleAt(simTime() + 60.0, sendTimer);
            EV_INFO << "[BASELINE] RSU configurada para disparos com intervalo de 30s." << std::endl;
        }
    }
}

void BaselineApp::handleSelfMsg(cMessage* msg) {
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
                            BaselineApp* app = dynamic_cast<BaselineApp*>(applModule);
                            if (app) {
                                app->iniciarDisparoBaseline();
                            }
                        }
                    }
                }
            }

            scheduleAt(simTime() + 60.0, sendTimer);
        }
    }
    else {
        DemoBaseApplLayer::handleSelfMsg(msg);
    }
}

void BaselineApp::iniciarDisparoBaseline() {
    Enter_Method_Silent();

    std::string rotaStr = par("nomeRota").stringValue();

    BaselineMessage* pkt = new BaselineMessage();
    populateWSM(pkt);

    int pktId = totalGerados++;
    pkt->setPacketId(pktId);
    pkt->setSourceId(myId);
    pkt->setCreationTime(simTime());
    pkt->setHopCount(0);

    g_pacotesVistosPorNoBaseline[pktId].insert(myId);

    std::string noOrigemStr = "node[" + std::to_string(myId) + "]";
    pkt->setHopPath(noOrigemStr.c_str());

    std::string filenameRotas = "rotas_percorridas_baseline.csv";
    bool arquivoExiste = std::ifstream(filenameRotas).good();
    std::ofstream file(filenameRotas, std::ios::app);
    if (file.is_open()) {
        if (!arquivoExiste) {
            file << "Tempos,Rota,Protocolo,ID_Mensagem,No_Atual,Caminho_Percorrido,Saltos,Evento,Carry_Delay_s,Tx_Delay_s\n";
        }
        file << std::fixed << std::setprecision(4)
             << simTime().dbl() << ",\"" << rotaStr << "\",Baseline,"
             << pktId << "," << noOrigemStr << ",\"" << noOrigemStr
             << "\",0,DISPARO_ORIGEM,0.0000,0.0000\n";
        file.close();
    }

    totalTransmissoes++;
    sendDown(pkt);
}

void BaselineApp::onWSM(BaseFrame1609_4* frame) {
    BaselineMessage* pkt = dynamic_cast<BaselineMessage*>(frame);
    if (!pkt) return;

    int pktId = pkt->getPacketId();
    double tempoVidaTotal = (simTime() - pkt->getCreationTime()).dbl();

    if (tempoVidaTotal >= 300.0) {
        return;
    }

    std::string rotaStr = par("nomeRota").stringValue();
    std::string filenameRotas = "rotas_percorridas_baseline.csv";

    if (isRSU) {
        if (g_pacotesEntreguesTorreBaseline.insert(pktId).second) {
            totalRecebidosTorre++;
            somaDelayTotal += tempoVidaTotal;

            std::string caminhoFinal = std::string(pkt->getHopPath()) + " -> RSU";

            std::ofstream file(filenameRotas, std::ios::app);
            if (file.is_open()) {
                file << std::fixed << std::setprecision(4)
                     << simTime().dbl() << ",\"" << rotaStr << "\",Baseline,"
                     << pktId << ",RSU,\"" << caminhoFinal << "\","
                     << pkt->getHopCount() + 1 << ",ENTREGUE_RSU,0.0000,"
                     << tempoVidaTotal << "\n";
                file.close();
            }
        }
        return;
    }

    auto& nosQueReceberam = g_pacotesVistosPorNoBaseline[pktId];

    if (nosQueReceberam.insert(myId).second) {
        if (myId != pkt->getSourceId()) {
            g_nosAlcancadosBaseline[pktId].insert(myId);
        }

        std::string meuNomeStr = getParentModule()->getFullName();
        std::string novaTrajetoria = std::string(pkt->getHopPath()) + " -> " + meuNomeStr;

        BaselineMessage* pktEnvio = pkt->dup();
        pktEnvio->setHopPath(novaTrajetoria.c_str());
        pktEnvio->setHopCount(pktEnvio->getHopCount() + 1);

        int saltos = pktEnvio->getHopCount();
        totalTransmissoes++;

        std::ofstream file(filenameRotas, std::ios::app);
        if (file.is_open()) {
            file << std::fixed << std::setprecision(4)
                 << simTime().dbl() << ",\"" << rotaStr << "\",Baseline,"
                 << pktId << "," << meuNomeStr << ",\"" << novaTrajetoria << "\","
                 << saltos << ",RETRANSMISSAO_FLOODING,0.0000,"
                 << tempoVidaTotal << "\n";
            file.close();
        }

        simtime_t jitter = dblrand() * 0.004 + 0.001;
        sendDelayed(pktEnvio, jitter, "lowerLayerOut");
    }
}

void BaselineApp::finish() {
    if (isRSU) {
        std::string rotaStr = par("nomeRota").stringValue();
        int densidade = par("densidadeConfigurada");

        int somaOutrosNos = 0;
        for (int i = 0; i < totalGerados; ++i) {
            somaOutrosNos += g_nosAlcancadosBaseline[i].size();
        }
        double alcanceMedioOutrosVeiculos = (totalGerados > 0) ? (double)somaOutrosNos / totalGerados : 0.0;

        std::string filenameResumo = "resultados_baseline.csv";
        bool resumoExiste = std::ifstream(filenameResumo).good();

        std::ofstream fileResumo(filenameResumo, std::ios::app);
        if (fileResumo.is_open()) {
            if (!resumoExiste) {
                fileResumo << "Rota,Densidade,Total_Gerados,Total_Recebidos,PDR_Percent,Delay_Medio_s,Carry_Delay_Medio_s,Tx_Delay_Medio_s,Overhead,Alcance_Medio_Veiculos\n";
            }

            double pdr = (totalGerados > 0) ? ((double)totalRecebidosTorre / totalGerados) * 100.0 : 0.0;
            double delayMedio = (totalRecebidosTorre > 0) ? somaDelayTotal / totalRecebidosTorre : 0.0;
            double carryDelayMedio = 0.0;
            double txDelayMedio = delayMedio;

            fileResumo << std::fixed << std::setprecision(4)
                       << "\"" << rotaStr << "\"," << densidade << ","
                       << totalGerados << "," << totalRecebidosTorre << ","
                       << pdr << "," << delayMedio << "," << carryDelayMedio << "," << txDelayMedio << ",";

            if (totalRecebidosTorre > 0) {
                double overheadAdicional = (double)(totalTransmissoes - totalGerados) / totalRecebidosTorre;
                fileResumo << overheadAdicional;
            } else {
                fileResumo << "-1.0000";
            }

            fileResumo << "," << alcanceMedioOutrosVeiculos << "\n";
            fileResumo.close();
        }
    }
    DemoBaseApplLayer::finish();
}
}
