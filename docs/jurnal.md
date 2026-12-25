# Jurnal Budget Gauge

## Decizie: Mediul de dezvoltare

- am ales extensia PlatformIO datorita nivelului de comoditate oferit de o platforma utilizata des
- alte variante ar fi: Arduino IDE si ESP-IDF, dar nu le-am incercat personal asa ca am decis sa raman cu PlatformIO in VS Code.

## Problema: Driverul lipsa

- la conectarea cu placa ESP32 in device manager laptopul vede cipul CP2102, insa nu are driverul pentru el (https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers?tab=downloads)
- CP2102 realizeaza comunicarea laptopului (USB) cu placa (UART)

## Decizie: Formatul jurnalului

- Pentru jurnal am ales un fisier Markdown pentru usurinta de a scrie repede o idee noua in aceeasi interfata de lucru, dar si pentru usurinta de a il pune pe github

## Problema: Upload Speed

- La prima testare a ledului GPIO 2 VS Code imi da eroare ("ERROR: A fatal error occurred: Failed to start stub flasher. There was no response.")
- Cauza probabila este viteza de upload, insa nu stiu daca din cauza cablului sau din cauza cipului CP2102
- rezolvarea consta in setarea unei upload_speed in platformio.ini pentru a micsora viteza de transmitere intrucat o parte din setup nu permite viteza de transmitere predefinita
- astfel am invatat despre Baud rate ce reprezinta numarul de biti pe secunda pe care placa si laptopul au convenit sa-l foloseasca, ceea ce ne permite sa alegem noi viteza de transmitere a informatiei

## Microampermetru

- am folosit 3 rezistente in serie pentru a controla intensitatea curentului electric transmis si pentru a nu depasi valoarea de 100µA pe care o pot reprezenta cu dispozitivul. Fara ele, singura rezistenta ar fi fost bobina, iar curentul ar fi depasit cu mult 100µA si putea arde bobina
- Pe langa 3 rezistoare, am folosit si un trimer ca sa reglez rezistenta. L-am pus intai la maxim, ca sa evit orice esuare catastrofala (fail-safe)
- probleme: La etapa de reglare a trimerului am realizat ca rezistentele fixe le-am conectat cu trimerul la pinii din margine astfel ca rotirea nu schimba valoarea, fiind nevoit de a conecta la pinul din mijloc in locul unui pin din margine. Bread boardul personal este prea mic pentru ESP32 si am folosit inca un rand de cabluri pentru conectare. Microampermetrul ales are borne filetate, nu am fost constient de acest fapt la achizitionare, astfel ca am folosit cabluri normale ce le-am rasucit in jurul bornelor pentru a obtine acelasi rezultat

## Am masurat:

- DAC GPIO 25 (la 255): 3.23V
- rezistente: 9.95kΩ + 9.96 kΩ + 5.01 kΩ + 10.57 kΩ(trimer maxim, inainte de calibrare) = 35.5 kΩ
- curent calculat: 91 µA (fara rezistenta bobinei). Acul a aratat la 88 µA inainte de calibrare
- dupa reglajul trimerului: 100 µA
- trimer reglaj final: 5,99 kΩ
- precizia acului e de ± 2.5 µA (clasa 2.5, scris pe cadran)
- rezistenta bobinei, estimata indirect: 1,2-1,4 kΩ

## Test liniaritate

- am testat circuitul pentru 0%, 25%, 50%, 75% si 100% din posibilitatea de reprezentare a acului pentru testarea preciziei
- valorile afisate: pentru 0% -> 0 µA, 25% -> 23 µA, 50% -> 48.5 µA, 75% ->75 µA, 100% ->100 µA
- in prima instanta am realizat impartire de tip int (25/100), constientizand ca am nevoie de numere fractionale am schimbat in "25. /100"
- concluzia: un pas DAC = 0.39 µA, iar precizia o limiteaza acul (± 2.5 µA)

## Problema: Overflow

- Ce am vazut: am testat circuitul cu diferite valori (exemplu: 150, -10) si am observat ca microampermetrul pentru 150 (ar fi trebuit sa fie la maxim) a ajuns la aproximativ 49µA.

- Cauza: numarul introdus este prelucrat cu formula (numar/100)\*255 (impartirea la 100 pentru procent si 255 pe valorile permise de DAC) iar dupa daca numarul depaseste dimensiunea de 8 biti sau daca este un numar negativ atunci sunt transmisi doar cei mai putin semnificativi 8 biti. Asa s-a comportat placa mea, insa standardul C++ nu garanteaza acest rezultat (comportament nedefinit)

- Cum am gasit-o: Am calculat rezultatul formulei si am observat ca nr depaseste limita de 255 ce inseamna ca numarul transmis este redus fortat la 8 biti

- Solutia: am implementat o regula de filtrare a datelor. Astfel ca numerele din afara intervalului [0, 100] afiseaza eroare si nu sunt transmise mai departe

- Ce am invatat: trebuie luate in considerare toate tipurile de inputuri inainte de a transmite datele mai departe

## Decizie: Unde se face calculul bugetului

- Ce am ales: am ales ca ESP32 sa tina bugetul si suma ramasa, sa scada platile si sa salveaze totul in flash. Iar dupa testare sa implementez calculul in afara placii (Backend), iar placa sa primeasca doar procentul gata calculat atunci. Trecerea aceasta va avea loc cand prototipul pe ESP32 ajunge la limitele lui, astfel ca vreau sa observ cat de deranjant va fi ca nu o sa pot observa unde se duc banii si doar o sa observ ca scade procentul si sa observ necesitatea anumitor functionalitati noi precum generarea unor rapoarte pe baza sumelor
- Alternative: sa aleg sa fac calculele doar pe ESP32, fara backend, sau sa realizez din prima Backendul ca sa pot trimite doar procentul pe placa
- De ce: Vreau sa construiesc cat mai repede un prototip pe care sa il testez (fail fast) si sa vad ce merge si ce nu merge si ce trebuie schimbat
- Ce pierd: Timp - o sa fac un lucru de 2 ori cu alegerea mea, insa imi permite sa intru in testarea proiectului mult mai repede si pot vedea cat de mult ma acomodez cu varianta aceasta a proiectului si ce trebuie modificat in caz contrar

## Decizie: Formatul sumelor

- Ce am ales: un data input corect este un numar intreg sau un numar zecimal cu un singur separator: `.` sau `,`.
- Alternative: sa ma rezum la numere intregi (insa majoritatea tranzactiilor au numere zecimale)
- De ce: am ales un format care imi respinge orice greseala de typing cu alte caractere decat cele care le folosesc, insa asta nu ma opreste din a introduce un numar gresit
- Ce pierd: am sansa sa introduc numerele gresit (ex: in loc de `45,50` sa introduc `455,0`)

## Decizie: Introducerea sumelor

- ce am ales: introduc sumele manual, seara, de pe telefon
- alternative: automatizarea prin extrase de cont
- De ce: am ales varianta cea mai usor de implementat pentru versiunea 1 a proiectului
- Ce pierd: am sansa sa uit sa introduc tranzactiile

## Decizie: Structura repository-ului (monorepo)

- ce am ales: un singur repo, cu folderele docs si firmware
- alternative: cate un repo pentru fiecare parte (firmware si backend)
- De ce: Vreau sa implementez si un backend, iar o schimbare care modifica atat firmware-ul cat si backend se poate face cu un singur commit. In plus, este mult mai usor de vizualizat intreg proiectul
- Ce pierd: Nu pot avea vizibilitate separata pentru backend

## Decizie: Reprezentarea sumelor in memorie

- ce am ales: toate sumele le stochez ca numar intreg de bani (ex: 45,50 = 4550)
- alternative: stocarea ca numar zecimal(double)
- De ce: la operatiile double se pierde precizie. Infima intr-adevar, insa se aduna cu fiecare tranzactie
- Ce pierd: trebuie sa imi fac propriile functii de conversie a numarului

## Decizie: Buget lunar fix, independent de venit

- ce am ales: bugetul il setez eu, la inceput de luna
- alternative: bugetul creste cu fiecare venit
- De ce: vreau sa stabilesc exact cat cheltui, astfel sa pot si economisi lunar
- Ce pierd: dispozitivul nu stie raportul intre cat cheltui si cat castig

## Decizie: Comunicarea telefonului cu ESP32 in retea locala

- ce am ales: sa folosesc acelasi Wi-Fi pentru a comunica cu placa
- alternative: server pe internet (backend)/ placa creeaza propriul Wi-Fi
- De ce: nu am nevoie de backend ca sa am ceva care merge
- Ce pierd: pot sa comunic doar cat timp sunt conectat pe acelasi Wi-Fi

## Decizie: Tratarea depasirii bugetului

- ce am ales: plata se accepta, acul ramane pe 0. Restul devine negativ
- alternative: sa il opresc la 0/ plata refuzata
- De ce: Cu varianta aleasa pot afla cat am depasit
- Ce pierd: Vizibilitatea. Astfel ca pe ac nu deosebesc bugetul terminat de bugetul depasit

## Problema: Caractere corupte in Serial Monitor

- ce am vazut: uneori, la inceputul unui raspuns de la placa, apar caractere ciudate in locul primelor litere, exact 64 de caractere
- cauza: necunoscuta
- ce am aflat: 64 de octeti este marimea maxima a unui pachet USB, deci suspectez drumul: cablu - port - CP2102. Upload-ul a picat de 2 ori si a mers la reincercare, pe acelasi port, deci problema e intermitenta.
- solutia: cand reapare, schimb pe rand cablul, apoi portul

## Problema: Pierderea datelor la deconectare

- Ce am vazut: Dupa scoaterea cablului, suma ramasa a revenit la valoarea initiala din cod, adica bugetul intreg de 1000 de lei.
- Cauza: variabilele stau in RAM, care se goleste
- Cum am gasit-o: Am facut un test: dupa o tranzactie de 45,50, am scos cablul, l-am pus la loc si am mai adaugat o tranzactie de 100. Acul a ajuns la 90 in loc de ~85, deci placa pornise iar de la bugetul intreg de 1000 de lei.
- Solutia: `Preferences`, salvarea in flash

## Decizie: Setarea bugetului porneste o luna noua

- ce am ales: la fiecare setare a bugetului se considera ca se incepe o noua luna, astfel ca reseteaza si `Remaining budget` tot la bugetul setat
- alternative: suma ramasa (sau depasirea) se adauga la noul buget
- De ce: mai simplu de urmarit. Daca depasesc, nu vreau sa mi se scada automat din bugetul lunii viitoare, pentru ca m-ar putea incurca daca nu sunt atent
- Ce pierd: o schimbare la mijlocul lunii sterge ce am cheltuit

## Decizie: Adresa placii pe telefon

- Ce am ales: am ales sa folosesc un nume fix, `budget.local`, pe laptop pentru convenienta folosirii rapide. Pe telefon momentan inca am nevoie de IP
- Alternative: rezervare in router / IP fix in cod
- De ce: in prezent este cea mai buna proportie timp-eficienta
- Ce pierd: pe telefon trebuie sa caut noul IP in serial monitor de fiecare data cand se schimba
