#include "tramepluie.h"
#include <stdio.h>

TramePluie::TramePluie(unsigned char* p_trame)
{
    for (int i = 0; i < 16; ++i) {
        Trame[i]= p_trame[i];
    }
}

string TramePluie::GetDate(){return  Date;}

int TramePluie::GetYesterDayRainfall(){return YesterDayRainfall;}

double TramePluie::GetTotalRainfall(){return  TotalRainfall;}

int TramePluie::GetCurrentRainfall(){return  CurrentRain;}

bool TramePluie::GetBattery(){return Battery;}

int TramePluie::GetChecksum(){return Checksum;}

bool TramePluie::ValiderTrame(){ //return true(1) si la trame est valide sinon return false(-1)
    unsigned char checksumVerif = 0;
    Checksum = Trame[15];
    for (int i = 0; i < 15; ++i) {
        checksumVerif += Trame[i];
    }
    if(Checksum == checksumVerif){
        return true;
    }else {
        return  false;
    }
}
int TramePluie::Decoder(){ //return 1 si trame valide sinon return -1
    t_uniBasicOctet ReceptacleOctet;
    if (ValiderTrame() == true && Trame[2] == 0x01){

        //Recuperation du bit de l'etat de la batterie via l'union
        ReceptacleOctet.Octet = Trame[3];
        Battery = ReceptacleOctet.OctetBattery.BatteryBit;

        //Recuperation des bits CurrentRain
        ReceptacleOctet.Octet = Trame[4];
        CurrentRain = ReceptacleOctet.OctetCommun.QuatrePremierBits +ReceptacleOctet.OctetCommun.QuatreDernierBits*10;
        ReceptacleOctet.Octet = Trame[5];
        CurrentRain += ReceptacleOctet.OctetCommun.QuatrePremierBits*100;

        //Recuperation des bits TotalRainfall
        ReceptacleOctet.Octet = Trame[5];
        TotalRainfall = ReceptacleOctet.OctetCommun.QuatreDernierBits*(0.1);
        ReceptacleOctet.Octet = Trame[6];
        TotalRainfall += ReceptacleOctet.OctetCommun.QuatrePremierBits + ReceptacleOctet.OctetCommun.QuatreDernierBits*10;
        ReceptacleOctet.Octet = Trame[7];
        TotalRainfall += ReceptacleOctet.OctetCommun.QuatrePremierBits*100 + ReceptacleOctet.OctetCommun.QuatreDernierBits*1000;
        TotalRainfall -= 0.5; // soustraire -0.5 car 0.5 est rajouté dans la trame

        //Recuperation des bits YesterdayRainfall
        ReceptacleOctet.Octet = Trame[8];
        YesterDayRainfall = ReceptacleOctet.OctetCommun.QuatrePremierBits + ReceptacleOctet.OctetCommun.QuatreDernierBits*10;
        ReceptacleOctet.Octet = Trame[9];
        YesterDayRainfall += ReceptacleOctet.OctetCommun.QuatrePremierBits*100 + ReceptacleOctet.OctetCommun.QuatreDernierBits*1000;

        //Recuperation des bits Hour/Date
        ReceptacleOctet.Octet = Trame[10];
        Minute = int(ReceptacleOctet.OctetCommun.QuatrePremierBits) + ReceptacleOctet.OctetCommun.QuatreDernierBits*10;
        ReceptacleOctet.Octet = Trame[11];
        Heure = ReceptacleOctet.OctetCommun.QuatrePremierBits + ReceptacleOctet.OctetCommun.QuatreDernierBits*10;
        ReceptacleOctet.Octet = Trame[12];
        Jour = ReceptacleOctet.OctetCommun.QuatrePremierBits + ReceptacleOctet.OctetCommun.QuatreDernierBits*10;
        ReceptacleOctet.Octet = Trame[13];
        Mois = ReceptacleOctet.OctetCommun.QuatrePremierBits + ReceptacleOctet.OctetCommun.QuatreDernierBits*10;
        ReceptacleOctet.Octet = Trame[14];
        An = ReceptacleOctet.OctetCommun.QuatrePremierBits + ReceptacleOctet.OctetCommun.QuatreDernierBits*10;

        Date = to_string(Jour)+"/"+to_string(Mois)+"/"+to_string(An)+"   "+to_string(Heure)+":"+to_string(Jour);

        return 1;
    }else {
        return -1;
    }
}


