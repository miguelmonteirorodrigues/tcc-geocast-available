import veins.modules.messages.BaseFrame1609_4;

namespace veins;

packet GeocastMessage extends BaseFrame1609_4 {
    int packetId = 0;
    int sourceId = 0;
    simtime_t creationTime = 0;
    int hopCount = 0;
    string hopPath = "";
    double distanciaInicialRSU = 0;
    string proximoSaltoAlvo = "";
    double melhorDistanciaRSU = 0.0;
    simtime_t carryAcumulado = 0;
    simtime_t timestampInicioCarry = 0;
}