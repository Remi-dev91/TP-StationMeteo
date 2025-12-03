#ifndef TRAMEPLUIE_H
#define TRAMEPLUIE_H
#include <string>
#include <iostream>
using namespace std;

class TramePluie
{
private:
    unsigned char Trame[16];
    string Date;
    int YesterDayRainfall;
    double TotalRainfall;
    int CurrentRain;
    bool Battery;
    int Checksum;
    int Minute,Heure,Jour,Mois,An;

    typedef struct Octet3{
        unsigned char PremiersBitsNotUsed:6;
        unsigned char BatteryBit:1;
        unsigned char YesterdayOverBits:1;
    }t_stcOctet3;

    typedef struct BasicOctet{
        unsigned char QuatrePremierBits:4;
        unsigned char QuatreDernierBits:4;
    }t_stcBasicOctet;

    typedef union{
        t_stcOctet3 OctetBattery;
        t_stcBasicOctet OctetCommun;
        unsigned char Octet;
    }t_uniBasicOctet;

public:
    TramePluie(unsigned char* p_trame);
    bool ValiderTrame();
    int Decoder();

    string GetDate();

    int GetYesterDayRainfall();

    double GetTotalRainfall();

    int GetCurrentRainfall();

    bool GetBattery();

    int GetChecksum();
};

#endif // TRAMEPLUIE_H
