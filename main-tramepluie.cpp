#include <QCoreApplication>
#include "tramepluie.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    unsigned char TrameTest[16];

    TrameTest[0]=0xFF;
    TrameTest[1]=0xFF;
    TrameTest[2]=0x01;
    TrameTest[3]=0x40;
    TrameTest[4]=0x25;
    TrameTest[5]=0x50;
    TrameTest[6]=0x99;
    TrameTest[7]=0x00;
    TrameTest[8]=0x01;
    TrameTest[9]=0x00;
    TrameTest[10]=0x58;
    TrameTest[11]=0x17;
    TrameTest[12]=0x19;
    TrameTest[13]=0x09;
    TrameTest[14]=0x25;
    TrameTest[15]=0x04;

    TramePluie trame1(TrameTest);

    trame1.Decoder();
    cout << "-----------------------------------------"<<endl;
    cout << "Etat de la batterie : " << trame1.GetBattery() << endl;
    cout << "Precipitations actuelles (mm/hr) : " << trame1.GetCurrentRainfall() << endl;
    cout << "Precipitations totales (mm) : " << trame1.GetTotalRainfall() << endl;
    cout << "Precipitations d hier (mm) : " << trame1.GetYesterDayRainfall() << endl;
    cout << "Date : " << trame1.GetDate() << endl;
    cout << "-----------------------------------------"<<endl;
    return a.exec();
}
