# Jurnal Primul pas din proiect: testarea unui led prin cod

## Prima problema: interfata de vorbire dintre laptop si placa

- am ales extneisa PlatformIO datorita nivelului de comoditate oferit de o platforma utlizata des
- alte variante ar fi: Arduino IDE si ESP-IDF, dar nu le-am incercat personal asa ca am decis sa raman cu VS Code

## Problema driverului

- la conectarea cu placa ESP32 in device manager laptopul vede cipul CP2102, insa nu are driverul pentru el (https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers?tab=downloads)
- CP2102 realizeaza comunicarea laptopului (USB) cu placa (UART)

## Jurnal

- Pentru jurmal am ales un fisier Markdown pentru usurinta de a scrie repede o idee noua in aceeasi interfata de lucru, dar si pentru usurinta de a il pune pe github

  ## Upload Speed
  - La prima testare a ledului GPIO 2 VS Code imi da eroare ("ERROR: A fatal error occurred: Failed to start stub flasher. There was no response.")
  - Cauza probabila este viteza de upload, insa nu stiu daca din cauza cablului sau din cauza cipului CP2102
  - rezolvarea consta in setarea unei upload_speed n platformio.ini pentru a micsora viteza de transmitere intrucat o parte din setup nu permite viteza de transmitere predefinita
  - astfel am invatat despre Baud rate ce reprezinta numarul de biti pe secunda pe care placa si laptopul au convenit sa o foloseasca. Ce ne ajuta sa oferim noi viteza de transmitere a informatiei

## Microampermetru

- am folosit 3 rezistente in serie pentru a controla intensitatea curentului electric transmis si pentru a nu depasi valoarea de 100µA pe care o pot reprezenta cu dispozitivul. Fara ele, singura rezistenta ar fi fost bobina, iar curentul ar fi depasit cu mult 100µA si putea arde bobina
- Pe langa 3 rezistoare, am folosit si un trimer setat intai la maxim pentru regla exact la valoarea rezistentei necesare, setat intai la maxim pentru a evita orice esuare catastrofala (fail-safe)
- probleme: La etapa de reglare a trimerului am realizat ca rezistentele fixe le-am conectat cu trimerul la pinii din margine astfel ca rotirea nu schimba valoarea, fiind nevoit de a conecta la pinul din mijloc in locul unui pin din margine. Bread boardul personal este prea mic pentru ESP32 si am folosit inca un rand de cabluri pentru conectare. Microampermetrul ales are borne filetate, nu am fost constient de acest fapt la achizitionare, astfel ca am folosit cabluri normale ce le-am rasucit in jurul bornelor pentru a obtine acelasi rezultat

## Am masurat:

- DAC GPIO 25 (la 255): 3.23V
- rezistente: 9.95kΩ + 9.96 kΩ + 5.01 kΩ + 10.57 kΩ(trimer) = 35.5 kΩ
- curent calculat: 91 µA. Acul a aratat la 88 µA inainte de calibrare
- dupa reglajul trimerului: 100 µA
- precizia acului e de ± 2.5 µA (clasa 2.5, scris pe cadran)

## Test liniaritate

- am testat circuitul pentru 0%, 25%, 50%, 75% si 100% din posibiltatea de reprezentare a acului pentru testarea precizie
- valorile afisate: pentru 0% -> 0 µA, 25% -> 23 µA, 50% -> 48.5 µA, 75% ->75 µA, 100% ->100 µA
- in prima instanta am realizat impartire de tip int (25/100), constientizand ca am nevoie de numerefractionale am schimbat in "25. /100"
- concluzia: un pas DAC = 0.39 µA, iar precizia o limiteaza acul (± 2.5 µA)

## Problema: Overflow

- Ce am vazut: am testat circuitul cu diferite valori (exemplu: 150, -10) si am observat ca microampermetrul pentru 150 (ar fi trebuit sa sa fie la maxim) si a ajuns la aproximativ 49µA.

- Cauza: numarul introdus este prelucrat cu formula (numar/100)\*255 (impartirea la 100 pentru procent si 255 pe valorile permise de DAC) iar dupa daca numarul depaseste dimensiunea de 8 biti sau daca este un numar negativ atunci sunt transmisi doar cei mai putin semnificativi 8 biti. Asa s-a comportat placa mea, insa standardul C++ nu garanteaza acest rezultat (comportament nedefinit)

- Cum am gasit-o: Am calculat rezultatul formulei si am observat ca nr depaseste limita de 255 ce inseamna ca numarul transmis este redus fortat la 8 biti

- Solutia: am implementat o regula de filtrare a datelor. Astfel ca numerele din afara intervalului [0, 100] afiseaza eroare si nu sunt transmise mai departe

- Ce am invatat: trebuie luat in considerare toate tipurile de inputuri inainte de a trasmite datele mai departe

## Decizie: Unde se face calculul bugetului

- Ce am ales: am ales ca ESP32 sa tina bugetul, suma ramasa, scade platile, adauga veniturile si salveaza totul in flash. Iar dupa testare sa implementez calculul in afara placii (Backend), iar placa sa primeasca doar procentul gata calculat atunci. Trecerea aceasta va avea loc cand prototipul pe ESP32 ajunge la limitele lui, astfel ca vreau sa observ cat de deranjant va fi ca nu o sa pot observa unde se duc banii si doar o sa observ ca scade procentul si sa observ necesitatea anumitor functionalitati noi precum generarea unor rapoarte pe baza sumelor
- Alternative: sa aleg sa fac calculele doar pe ESP32 sau sa realizez din prima Backendul ca sa pot trimite doar procentul pe placa
- De ce: Vreau sa construiesc cat mai repede un prototip pe care sa il testez (fail fast) si sa vad ce merge si ce nu merge si ce trebuie schimbat
- Ce pierd: Timp - o sa fac un lucru de 2 ori cu alegerea mea, insa imi permite sa intru in testarea proiectului mult mai repede si pot vedea cat de mult ma acomodez cu varianta aceasta a proiectul si ce trebuie modificat in caz contrar

## Decizie: Formatul sumelor

- Ce am ales: un data input corect este un numar intreg sau numere zecimale separate printr-un singur caracter: '.' sau ','
- Alternative: sa ma rezum la numere intregi (insa majoritatea tranzactiilor au numere zecimale)
- De ce: am ales un format care imi respinge orice greseala de typing cu alte caractere de cat cele care le folosesc, insa asta nu ma opreste din a introduce un numar gresit
- Ce pierd: am sansa sa introduc numerele gresit (ex: in loc de 45,50 sa introduc 455,0)
