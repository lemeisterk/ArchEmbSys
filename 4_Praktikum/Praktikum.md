**Architektur eingebetteter Systeme**

# Praktikum

## 1 Mikrocontroller-Projekt

### Vorbereitung

Installieren Sie **einen** der folgenden Entwicklungsumgebungen:

#### 1. EmBitz

Nur Windows

Download von LEA: [EmBitz_2.50](https://lea.hochschule-bonn-rhein-sieg.de/ilias.php?baseClass=ilrepositorygui&cmdNode=yw:nq&cmdClass=ilObjFileGUI&cmd=sendfile&ref_id=1538788)

Herstellerseite: [www.embitz.org](https://www.embitz.org/)

#### 2. STM32CubeIDE

Window, Linux, iOS

Download von LEA: [STM32CubeIDE](https://lea.hochschule-bonn-rhein-sieg.de/ilias.php?baseClass=ilrepositorygui&cmdNode=yw:nq&cmdClass=ilObjFileGUI&cmd=sendfile&ref_id=1132355)

Herstellerseite: [www.st.com](https://www.st.com/)

#### 3. µVision

Nur Windows

Download von LEA: [uVision-5.38](https://lea.hochschule-bonn-rhein-sieg.de/ilias.php?baseClass=ilrepositorygui&cmdNode=yw:nq&cmdClass=ilObjFileGUI&cmd=sendfile&ref_id=1479405)

Herstellerseite: [www.keil.com](https://www.keil.com/) *(Registrierung erforderlich)*

**Hinweise:**

- Verwenden Sie als Zielverzeichnis NICHT das vorgeschlagene Verzeichnis, sondern `C:\Bin\Keil_v5`

- Ggf müssen Sie manuell den Treiber für ST-Link installieren. Dieser sollte im Verzeichnis der µVision Installation (`C:\Bin\Keil_v5`) verfügbar sein.

#### Weitere Treiber und Tools

Siehe [LEA-Tools](https://lea.hochschule-bonn-rhein-sieg.de/goto.php/fold/221164)

### Projekt starten, kompilieren und ausführen

- Gehen Sie in das Verzeichnis `...\ArchEmbSys\4_Praktikum\Template` und starten Sie das Projekt mit `_EmBitz.bat`, `_STMcubeIDE.bat` oder `_uVision.bat`

- Nach dem ersten Start beginnt die IDE ggf. mit dem Download weiterer Packete, die für dieses Projekt benötigt werden. Dies kann einige Zeit dauern.

- Führen Sie ein Build durch

- Schließen Sie das Board per USB an. 

- Laden und starten Sie das Programm über die IDE. Auf dem Display sollten jetzt "Hello World! sowie Datum und Uhrzeit des Compile-Zeitpunktes erscheinen.

### Aufgabe

Fügen Sie in`main()` eine Variable ein, die innerhalb der `while`-Schleife inkrementiert wird. Starten Sie nach der Übersetzung den Debugger und stellen Sie den Inhalt der Variable im Watch-Fenster dar.
Ändern Sie Ihr Programm so, dass die Variable etwa einmal pro Sekunde inkrementiert wird.

## 2 Function-Register

### 2.1 Function Register verwenden

Setzen Sie das Bit `GPIOBEN` im AHB Peripheral Clock Enable Register der Komponente Reset and Clock Control.

### 2.2 Zugriff auf Function Register und GPIO

Vorbereitung: Sie benötigen Kap 6.3.8 und Kap. 7.4 des Reference Manuals sowie das Manual des Experimentierboards

Eine LED soll leuchten, solange die Taste S1 gedrückt gehalten wird.
Eine weitere LED soll nach einem Tastendruck S2 leuchten und nach einem erneuten Tastendruck S2 erlöschen.
Definieren Sie dazu geeignete Funktionen, um beliebige Port-Pins konfigurieren, lesen und beschreiben zu können.

### 2.3 Einlesen des Drehknopfes und Anzeige eines Wertes auf dem LCD

Vorbereitung: Sie benötigen das Manual des Experimentierboards. 

Schreiben Sie ein Programm, das auf dem Display einen Wert anzeigt, der durch eine Drehung des Drehknpfes nach rechts inkrementiert bzw. durch eine Linksdrehung dekrementiert wird. Der angezeigte Wert soll auf 0 gesetzt werden, sobald der Drehknopfes gedrückt wurde

## 3 Timer

### 3.1 Timer konfigurieren und verwenden

Schreiben Sie ein „Stoppuhr“-Programm: Die Stoppuhr wird mit einem Tastendruck gestartet und mit erneutem Tastendruck angehalten. Die Laufzeit soll in Sekunden mit einer Auflösung von 0,1 s angezeigt werden.

### 3.2 Timer-Interrupt verwenden

Modifizieren Sie Ihre Lösung der Aufgabe 3.1 so, dass die Laufzeit der Stoppuhr in einer Timer-Interrupt Service Routine inkrementiert wird. Die Auflösung soll jetzt 0,001 s betragen

## 4 Analoge Schnittstellen

### 4.1 DAC konfigurieren und verwenden

Erzeugen Sie auf dem DAC-Kanal 1eine Spannung, die sich mit dem Drehknopf im Bereich 0-3V, Schrittweite: 0,1V einstellen lässt Kontrollieren Sie Ihre Lösung mit einem Multimeter. Verwenden Sie als Basis die Lösung der Aufgabe 2.3 (Drehknopf)

### 4.2 ADC konfigurieren und verwenden

Konfigurieren Sie den ADC so, dass der Kanal 2 eingelesen wird. Geben Sie den Wert als Spannung auf dem Display aus. Testen Sie Ihre Lösung, indem Sie den BNC-Anschluss von DAC1 mit ADC2 verbinden.

## 5 Serielle Schnittstelle

### 5.1 Datenübertragung über die Serielle Schnittstelle

Konfigurieren Sie die serielle Schnittstelle USART1 so, dass eine Verbindung mit einem Terminal-Programm (Host-PC) aufgebaut werden kann (9600 Baud, keine Parität, 1 Stopp-Bit). Implementieren Sie eine ISR zum Senden und Empfangen der Daten. Das Programm soll alle empfangenen Zeichen als ASCII-Zeichen und als Hexadezimalwert zurücksenden.
