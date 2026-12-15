//
// Generated file, do not edit! Created by nedtool 5.7 from veins/modules/application/geocast/GeocastMessage.msg.
//

// Disable warnings about unused variables, empty switch stmts, etc:
#ifdef _MSC_VER
#  pragma warning(disable:4101)
#  pragma warning(disable:4065)
#endif

#if defined(__clang__)
#  pragma clang diagnostic ignored "-Wshadow"
#  pragma clang diagnostic ignored "-Wconversion"
#  pragma clang diagnostic ignored "-Wunused-parameter"
#  pragma clang diagnostic ignored "-Wc++98-compat"
#  pragma clang diagnostic ignored "-Wunreachable-code-break"
#  pragma clang diagnostic ignored "-Wold-style-cast"
#elif defined(__GNUC__)
#  pragma GCC diagnostic ignored "-Wshadow"
#  pragma GCC diagnostic ignored "-Wconversion"
#  pragma GCC diagnostic ignored "-Wunused-parameter"
#  pragma GCC diagnostic ignored "-Wold-style-cast"
#  pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
#  pragma GCC diagnostic ignored "-Wfloat-conversion"
#endif

#include <iostream>
#include <sstream>
#include <memory>
#include "GeocastMessage_m.h"

namespace omnetpp {

// Template pack/unpack rules. They are declared *after* a1l type-specific pack functions for multiple reasons.
// They are in the omnetpp namespace, to allow them to be found by argument-dependent lookup via the cCommBuffer argument

// Packing/unpacking an std::vector
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::vector<T,A>& v)
{
    int n = v.size();
    doParsimPacking(buffer, n);
    for (int i = 0; i < n; i++)
        doParsimPacking(buffer, v[i]);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::vector<T,A>& v)
{
    int n;
    doParsimUnpacking(buffer, n);
    v.resize(n);
    for (int i = 0; i < n; i++)
        doParsimUnpacking(buffer, v[i]);
}

// Packing/unpacking an std::list
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::list<T,A>& l)
{
    doParsimPacking(buffer, (int)l.size());
    for (typename std::list<T,A>::const_iterator it = l.begin(); it != l.end(); ++it)
        doParsimPacking(buffer, (T&)*it);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::list<T,A>& l)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        l.push_back(T());
        doParsimUnpacking(buffer, l.back());
    }
}

// Packing/unpacking an std::set
template<typename T, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::set<T,Tr,A>& s)
{
    doParsimPacking(buffer, (int)s.size());
    for (typename std::set<T,Tr,A>::const_iterator it = s.begin(); it != s.end(); ++it)
        doParsimPacking(buffer, *it);
}

template<typename T, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::set<T,Tr,A>& s)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        T x;
        doParsimUnpacking(buffer, x);
        s.insert(x);
    }
}

// Packing/unpacking an std::map
template<typename K, typename V, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::map<K,V,Tr,A>& m)
{
    doParsimPacking(buffer, (int)m.size());
    for (typename std::map<K,V,Tr,A>::const_iterator it = m.begin(); it != m.end(); ++it) {
        doParsimPacking(buffer, it->first);
        doParsimPacking(buffer, it->second);
    }
}

template<typename K, typename V, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::map<K,V,Tr,A>& m)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        K k; V v;
        doParsimUnpacking(buffer, k);
        doParsimUnpacking(buffer, v);
        m[k] = v;
    }
}

// Default pack/unpack function for arrays
template<typename T>
void doParsimArrayPacking(omnetpp::cCommBuffer *b, const T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimPacking(b, t[i]);
}

template<typename T>
void doParsimArrayUnpacking(omnetpp::cCommBuffer *b, T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimUnpacking(b, t[i]);
}

// Default rule to prevent compiler from choosing base class' doParsimPacking() function
template<typename T>
void doParsimPacking(omnetpp::cCommBuffer *, const T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimPacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

template<typename T>
void doParsimUnpacking(omnetpp::cCommBuffer *, T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimUnpacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

}  // namespace omnetpp

namespace {
template <class T> inline
typename std::enable_if<std::is_polymorphic<T>::value && std::is_base_of<omnetpp::cObject,T>::value, void *>::type
toVoidPtr(T* t)
{
    return (void *)(static_cast<const omnetpp::cObject *>(t));
}

template <class T> inline
typename std::enable_if<std::is_polymorphic<T>::value && !std::is_base_of<omnetpp::cObject,T>::value, void *>::type
toVoidPtr(T* t)
{
    return (void *)dynamic_cast<const void *>(t);
}

template <class T> inline
typename std::enable_if<!std::is_polymorphic<T>::value, void *>::type
toVoidPtr(T* t)
{
    return (void *)static_cast<const void *>(t);
}

}

namespace veins {

// forward
template<typename T, typename A>
std::ostream& operator<<(std::ostream& out, const std::vector<T,A>& vec);

// Template rule to generate operator<< for shared_ptr<T>
template<typename T>
inline std::ostream& operator<<(std::ostream& out,const std::shared_ptr<T>& t) { return out << t.get(); }

// Template rule which fires if a struct or class doesn't have operator<<
template<typename T>
inline std::ostream& operator<<(std::ostream& out,const T&) {return out;}

// operator<< for std::vector<T>
template<typename T, typename A>
inline std::ostream& operator<<(std::ostream& out, const std::vector<T,A>& vec)
{
    out.put('{');
    for(typename std::vector<T,A>::const_iterator it = vec.begin(); it != vec.end(); ++it)
    {
        if (it != vec.begin()) {
            out.put(','); out.put(' ');
        }
        out << *it;
    }
    out.put('}');

    char buf[32];
    sprintf(buf, " (size=%u)", (unsigned int)vec.size());
    out.write(buf, strlen(buf));
    return out;
}

Register_Class(GeocastMessage)

GeocastMessage::GeocastMessage(const char *name, short kind) : ::veins::BaseFrame1609_4(name, kind)
{
}

GeocastMessage::GeocastMessage(const GeocastMessage& other) : ::veins::BaseFrame1609_4(other)
{
    copy(other);
}

GeocastMessage::~GeocastMessage()
{
}

GeocastMessage& GeocastMessage::operator=(const GeocastMessage& other)
{
    if (this == &other) return *this;
    ::veins::BaseFrame1609_4::operator=(other);
    copy(other);
    return *this;
}

void GeocastMessage::copy(const GeocastMessage& other)
{
    this->packetId = other.packetId;
    this->sourceId = other.sourceId;
    this->creationTime = other.creationTime;
    this->hopCount = other.hopCount;
    this->hopPath = other.hopPath;
    this->distanciaInicialRSU = other.distanciaInicialRSU;
    this->proximoSaltoAlvo = other.proximoSaltoAlvo;
    this->melhorDistanciaRSU = other.melhorDistanciaRSU;
    this->carryAcumulado = other.carryAcumulado;
    this->timestampInicioCarry = other.timestampInicioCarry;
}

void GeocastMessage::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::veins::BaseFrame1609_4::parsimPack(b);
    doParsimPacking(b,this->packetId);
    doParsimPacking(b,this->sourceId);
    doParsimPacking(b,this->creationTime);
    doParsimPacking(b,this->hopCount);
    doParsimPacking(b,this->hopPath);
    doParsimPacking(b,this->distanciaInicialRSU);
    doParsimPacking(b,this->proximoSaltoAlvo);
    doParsimPacking(b,this->melhorDistanciaRSU);
    doParsimPacking(b,this->carryAcumulado);
    doParsimPacking(b,this->timestampInicioCarry);
}

void GeocastMessage::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::veins::BaseFrame1609_4::parsimUnpack(b);
    doParsimUnpacking(b,this->packetId);
    doParsimUnpacking(b,this->sourceId);
    doParsimUnpacking(b,this->creationTime);
    doParsimUnpacking(b,this->hopCount);
    doParsimUnpacking(b,this->hopPath);
    doParsimUnpacking(b,this->distanciaInicialRSU);
    doParsimUnpacking(b,this->proximoSaltoAlvo);
    doParsimUnpacking(b,this->melhorDistanciaRSU);
    doParsimUnpacking(b,this->carryAcumulado);
    doParsimUnpacking(b,this->timestampInicioCarry);
}

int GeocastMessage::getPacketId() const
{
    return this->packetId;
}

void GeocastMessage::setPacketId(int packetId)
{
    this->packetId = packetId;
}

int GeocastMessage::getSourceId() const
{
    return this->sourceId;
}

void GeocastMessage::setSourceId(int sourceId)
{
    this->sourceId = sourceId;
}

omnetpp::simtime_t GeocastMessage::getCreationTime() const
{
    return this->creationTime;
}

void GeocastMessage::setCreationTime(omnetpp::simtime_t creationTime)
{
    this->creationTime = creationTime;
}

int GeocastMessage::getHopCount() const
{
    return this->hopCount;
}

void GeocastMessage::setHopCount(int hopCount)
{
    this->hopCount = hopCount;
}

const char * GeocastMessage::getHopPath() const
{
    return this->hopPath.c_str();
}

void GeocastMessage::setHopPath(const char * hopPath)
{
    this->hopPath = hopPath;
}

double GeocastMessage::getDistanciaInicialRSU() const
{
    return this->distanciaInicialRSU;
}

void GeocastMessage::setDistanciaInicialRSU(double distanciaInicialRSU)
{
    this->distanciaInicialRSU = distanciaInicialRSU;
}

const char * GeocastMessage::getProximoSaltoAlvo() const
{
    return this->proximoSaltoAlvo.c_str();
}

void GeocastMessage::setProximoSaltoAlvo(const char * proximoSaltoAlvo)
{
    this->proximoSaltoAlvo = proximoSaltoAlvo;
}

double GeocastMessage::getMelhorDistanciaRSU() const
{
    return this->melhorDistanciaRSU;
}

void GeocastMessage::setMelhorDistanciaRSU(double melhorDistanciaRSU)
{
    this->melhorDistanciaRSU = melhorDistanciaRSU;
}

omnetpp::simtime_t GeocastMessage::getCarryAcumulado() const
{
    return this->carryAcumulado;
}

void GeocastMessage::setCarryAcumulado(omnetpp::simtime_t carryAcumulado)
{
    this->carryAcumulado = carryAcumulado;
}

omnetpp::simtime_t GeocastMessage::getTimestampInicioCarry() const
{
    return this->timestampInicioCarry;
}

void GeocastMessage::setTimestampInicioCarry(omnetpp::simtime_t timestampInicioCarry)
{
    this->timestampInicioCarry = timestampInicioCarry;
}

class GeocastMessageDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertynames;
    enum FieldConstants {
        FIELD_packetId,
        FIELD_sourceId,
        FIELD_creationTime,
        FIELD_hopCount,
        FIELD_hopPath,
        FIELD_distanciaInicialRSU,
        FIELD_proximoSaltoAlvo,
        FIELD_melhorDistanciaRSU,
        FIELD_carryAcumulado,
        FIELD_timestampInicioCarry,
    };
  public:
    GeocastMessageDescriptor();
    virtual ~GeocastMessageDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyname) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyname) const override;
    virtual int getFieldArraySize(void *object, int field) const override;

    virtual const char *getFieldDynamicTypeString(void *object, int field, int i) const override;
    virtual std::string getFieldValueAsString(void *object, int field, int i) const override;
    virtual bool setFieldValueAsString(void *object, int field, int i, const char *value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual void *getFieldStructValuePointer(void *object, int field, int i) const override;
};

Register_ClassDescriptor(GeocastMessageDescriptor)

GeocastMessageDescriptor::GeocastMessageDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(veins::GeocastMessage)), "veins::BaseFrame1609_4")
{
    propertynames = nullptr;
}

GeocastMessageDescriptor::~GeocastMessageDescriptor()
{
    delete[] propertynames;
}

bool GeocastMessageDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<GeocastMessage *>(obj)!=nullptr;
}

const char **GeocastMessageDescriptor::getPropertyNames() const
{
    if (!propertynames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
        const char **basenames = basedesc ? basedesc->getPropertyNames() : nullptr;
        propertynames = mergeLists(basenames, names);
    }
    return propertynames;
}

const char *GeocastMessageDescriptor::getProperty(const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? basedesc->getProperty(propertyname) : nullptr;
}

int GeocastMessageDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    return basedesc ? 10+basedesc->getFieldCount() : 10;
}

unsigned int GeocastMessageDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeFlags(field);
        field -= basedesc->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_packetId
        FD_ISEDITABLE,    // FIELD_sourceId
        FD_ISEDITABLE,    // FIELD_creationTime
        FD_ISEDITABLE,    // FIELD_hopCount
        FD_ISEDITABLE,    // FIELD_hopPath
        FD_ISEDITABLE,    // FIELD_distanciaInicialRSU
        FD_ISEDITABLE,    // FIELD_proximoSaltoAlvo
        FD_ISEDITABLE,    // FIELD_melhorDistanciaRSU
        FD_ISEDITABLE,    // FIELD_carryAcumulado
        FD_ISEDITABLE,    // FIELD_timestampInicioCarry
    };
    return (field >= 0 && field < 10) ? fieldTypeFlags[field] : 0;
}

const char *GeocastMessageDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldName(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldNames[] = {
        "packetId",
        "sourceId",
        "creationTime",
        "hopCount",
        "hopPath",
        "distanciaInicialRSU",
        "proximoSaltoAlvo",
        "melhorDistanciaRSU",
        "carryAcumulado",
        "timestampInicioCarry",
    };
    return (field >= 0 && field < 10) ? fieldNames[field] : nullptr;
}

int GeocastMessageDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    int base = basedesc ? basedesc->getFieldCount() : 0;
    if (fieldName[0] == 'p' && strcmp(fieldName, "packetId") == 0) return base+0;
    if (fieldName[0] == 's' && strcmp(fieldName, "sourceId") == 0) return base+1;
    if (fieldName[0] == 'c' && strcmp(fieldName, "creationTime") == 0) return base+2;
    if (fieldName[0] == 'h' && strcmp(fieldName, "hopCount") == 0) return base+3;
    if (fieldName[0] == 'h' && strcmp(fieldName, "hopPath") == 0) return base+4;
    if (fieldName[0] == 'd' && strcmp(fieldName, "distanciaInicialRSU") == 0) return base+5;
    if (fieldName[0] == 'p' && strcmp(fieldName, "proximoSaltoAlvo") == 0) return base+6;
    if (fieldName[0] == 'm' && strcmp(fieldName, "melhorDistanciaRSU") == 0) return base+7;
    if (fieldName[0] == 'c' && strcmp(fieldName, "carryAcumulado") == 0) return base+8;
    if (fieldName[0] == 't' && strcmp(fieldName, "timestampInicioCarry") == 0) return base+9;
    return basedesc ? basedesc->findField(fieldName) : -1;
}

const char *GeocastMessageDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldTypeString(field);
        field -= basedesc->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_packetId
        "int",    // FIELD_sourceId
        "omnetpp::simtime_t",    // FIELD_creationTime
        "int",    // FIELD_hopCount
        "string",    // FIELD_hopPath
        "double",    // FIELD_distanciaInicialRSU
        "string",    // FIELD_proximoSaltoAlvo
        "double",    // FIELD_melhorDistanciaRSU
        "omnetpp::simtime_t",    // FIELD_carryAcumulado
        "omnetpp::simtime_t",    // FIELD_timestampInicioCarry
    };
    return (field >= 0 && field < 10) ? fieldTypeStrings[field] : nullptr;
}

const char **GeocastMessageDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldPropertyNames(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *GeocastMessageDescriptor::getFieldProperty(int field, const char *propertyname) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldProperty(field, propertyname);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int GeocastMessageDescriptor::getFieldArraySize(void *object, int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldArraySize(object, field);
        field -= basedesc->getFieldCount();
    }
    GeocastMessage *pp = (GeocastMessage *)object; (void)pp;
    switch (field) {
        default: return 0;
    }
}

const char *GeocastMessageDescriptor::getFieldDynamicTypeString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldDynamicTypeString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    GeocastMessage *pp = (GeocastMessage *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string GeocastMessageDescriptor::getFieldValueAsString(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldValueAsString(object,field,i);
        field -= basedesc->getFieldCount();
    }
    GeocastMessage *pp = (GeocastMessage *)object; (void)pp;
    switch (field) {
        case FIELD_packetId: return long2string(pp->getPacketId());
        case FIELD_sourceId: return long2string(pp->getSourceId());
        case FIELD_creationTime: return simtime2string(pp->getCreationTime());
        case FIELD_hopCount: return long2string(pp->getHopCount());
        case FIELD_hopPath: return oppstring2string(pp->getHopPath());
        case FIELD_distanciaInicialRSU: return double2string(pp->getDistanciaInicialRSU());
        case FIELD_proximoSaltoAlvo: return oppstring2string(pp->getProximoSaltoAlvo());
        case FIELD_melhorDistanciaRSU: return double2string(pp->getMelhorDistanciaRSU());
        case FIELD_carryAcumulado: return simtime2string(pp->getCarryAcumulado());
        case FIELD_timestampInicioCarry: return simtime2string(pp->getTimestampInicioCarry());
        default: return "";
    }
}

bool GeocastMessageDescriptor::setFieldValueAsString(void *object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->setFieldValueAsString(object,field,i,value);
        field -= basedesc->getFieldCount();
    }
    GeocastMessage *pp = (GeocastMessage *)object; (void)pp;
    switch (field) {
        case FIELD_packetId: pp->setPacketId(string2long(value)); return true;
        case FIELD_sourceId: pp->setSourceId(string2long(value)); return true;
        case FIELD_creationTime: pp->setCreationTime(string2simtime(value)); return true;
        case FIELD_hopCount: pp->setHopCount(string2long(value)); return true;
        case FIELD_hopPath: pp->setHopPath((value)); return true;
        case FIELD_distanciaInicialRSU: pp->setDistanciaInicialRSU(string2double(value)); return true;
        case FIELD_proximoSaltoAlvo: pp->setProximoSaltoAlvo((value)); return true;
        case FIELD_melhorDistanciaRSU: pp->setMelhorDistanciaRSU(string2double(value)); return true;
        case FIELD_carryAcumulado: pp->setCarryAcumulado(string2simtime(value)); return true;
        case FIELD_timestampInicioCarry: pp->setTimestampInicioCarry(string2simtime(value)); return true;
        default: return false;
    }
}

const char *GeocastMessageDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructName(field);
        field -= basedesc->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

void *GeocastMessageDescriptor::getFieldStructValuePointer(void *object, int field, int i) const
{
    omnetpp::cClassDescriptor *basedesc = getBaseClassDescriptor();
    if (basedesc) {
        if (field < basedesc->getFieldCount())
            return basedesc->getFieldStructValuePointer(object, field, i);
        field -= basedesc->getFieldCount();
    }
    GeocastMessage *pp = (GeocastMessage *)object; (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

} // namespace veins

