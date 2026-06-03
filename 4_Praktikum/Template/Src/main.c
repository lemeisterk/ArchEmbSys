//-------------------------------------------------------------------
#include "stm32l1xx.h"

//-------------------------------------------------------------------
#include "../Lib/lcd.h"

void delay(unsigned ms);

/* GPIO-Config
 * mode: 0 = input, 1 = output
 * pull: 0 = kein Widerstand, 1 = pull-up, 2 = pull-down
 * ot: 0 = push-pull, 1 = open drain
 * */
void gpioConfig(GPIO_TypeDef* port, uint8_t pin, uint8_t mode, uint8_t pull, uint8_t ot);

/* GPIO-Write
 * state: 0 = Low (aus), 1 = High (an)
 * */
void gpioWrite(GPIO_TypeDef* port, uint8_t pin, uint8_t state);

/* GPIO-Read
 * return 1, if Spannung da, return 0, if keine Spannung
 * */
uint8_t gpioRead(GPIO_TypeDef* port, uint8_t pin);

/* GPIO-Toggle
 * eine Funktion zum Umschalten eines Pins
 * */
void gpioToggle(GPIO_TypeDef* port, uint8_t pin);

/* Setup Timer 3
 * startet Timer 3
 */
void setup_timer_3(void);

/* Setup DAC
 *
 * */
void setup_Dac(void);

/* Setup Timer 4
 *
 * */
void setup_timer_4(void);

// Global Timer Variables
volatile int cnt = 0;
uint8_t timerRunning = 1;

// Global Knopf Variablesint
volatile int drehCnt = 0;
int drehLetzterCnt = -1;
uint8_t signalALetzterZustand = 0;
uint8_t knopfTasteLetzterZustand = 0;

//---------------------------MAIN----------------------------------------
int main(void)
{
  lcdInit();
  //lcdPrintf(0,0,20,"Hello World!" );
  lcdPrintf(0,0,20,__DATE__ );
  lcdPrintf(1,0,20,__TIME__ );

  // Clocks in jeweiligen Ports enable
  RCC -> AHBENR |= RCC_AHBENR_GPIOBEN;
  RCC -> AHBENR |= RCC_AHBENR_GPIOCEN;
  RCC -> AHBENR |= RCC_AHBENR_GPIOAEN;


  /*
  gpioConfig(Port, Pin, Mode, Pull, OType)*/

  // GPIO Port B 9
  // LED 1
  gpioConfig(GPIOB, 9, 1, 0, 0);

  // GPIO Port B 8
  // LED 2
  gpioConfig(GPIOB, 8, 1, 0, 0);

  // GPIO Port C 0
  // Taster S1
  gpioConfig(GPIOC, 0, 0, 1, 0); // 0 in ""ot" nur Platzhalter

  // GPIO Port C 1
  // Taster S2
  gpioConfig(GPIOC, 1, 0, 1, 0);

  // GPIO Port A
  // Drehknopf (Signal A)
  gpioConfig(GPIOA, 1, 0, 1, 0);

  //GPIO Port C
  // Taste S3
  gpioConfig(GPIOC, 6, 0, 1, 0);

  // Drehknopf (Signal B)
  gpioConfig(GPIOA, 8, 0, 1, 0);

  // Drehknopf (Taste)
  gpioConfig(GPIOA, 15, 0, 1, 0);

  // Timer starten
  setup_timer_3();
  //setup_timer_4();

  setup_Dac();

  /*-------------------Variablen--------------------*/
  // Timer
  //int cnt = 0;
  //uint8_t timerRunning = 1;

  // S2 Taste
  uint8_t s2LetzterZustand = 1; // Ruhezustand ist 1 wegen PullUp


  // Drehknopf

  /*int drehCnt = 0;
  int drehLetzterCnt = -1;
  uint8_t signalALetzterZustand = gpioRead(GPIOA, 1); // auch 1 wegen PullUp
  uint8_t knopfTasteLetzterZustand = gpioRead(GPIOA, 15);
*/

  float mv = (float)0xFFF/3000.0;

  while( 1 )
  {
	  // Aufgabe 2

	  // Taste S1
	  if(gpioRead(GPIOC, 0) == 0) // prüfen, ob das Bit für Pin 0 im IDR == 0 ist
	  {
		  gpioWrite(GPIOB, 9, 1); // LED an
	  }
	  else
	  {
		  gpioWrite(GPIOB, 9, 0); // LED aus
	  }

	  // Taste S2
	  uint8_t s2AktuellerZustand = gpioRead(GPIOC, 1);

	  if(s2AktuellerZustand == 0 && s2LetzterZustand == 1)
	  {
		  gpioToggle(GPIOB, 8);
	  }

	  //delay(50);

	  s2LetzterZustand = s2AktuellerZustand;


	  // Aufgabe 3
	  /*uint8_t signalAAktuellerZustand = gpioRead(GPIOA, 1);
	  uint8_t signalBAktuellerZustand = gpioRead(GPIOA, 8);
	  uint8_t knopfTasteAktuellerZustand = gpioRead(GPIOA, 15);

	  // Knopftaste Auswerten
	  /*if(knopfTasteAktuellerZustand == 0 && knopfTasteLetzterZustand == 1)
	  {
		  drehCnt = 0;
		  delay(50);
	  }
	  knopfTasteLetzterZustand = knopfTasteAktuellerZustand; // merken

	  // Drehung Auswerten
	  if(signalAAktuellerZustand != signalALetzterZustand)
	  {
		if(signalBAktuellerZustand == signalAAktuellerZustand) // wenn Sig A und Sig B gleiche aktuelle Zustände haben == Linksdrehung
		{
			drehCnt--;
		}
		else
		{
			drehCnt++; // ansonsten == Rechtsdrehung
		}

	  }
	  signalALetzterZustand = signalAAktuellerZustand;
	  */

	  //**********Aufgabe 4***********

	  /*
	   * Analogspannung = (Referenzspannung / (2^N - 1)) * Digitalwert
	   *
	   * 	   * */

	  int dacWert = drehCnt * mv;

	  DAC -> DHR12R1 = dacWert;

	  DAC -> SWTRIGR |= 1;


	  lcdPrintf( 3, 0, 20, "Dreh-Counter:%d    ", drehCnt);

	  drehLetzterCnt = drehCnt; // merke

	  //lcdPrintf(2, 0, 20, "Timer-Count:%d  ", cnt);
  }

}

// GPIO-Config
void gpioConfig(GPIO_TypeDef* port, uint8_t pin, uint8_t mode, uint8_t pull, uint8_t ot)
{
	port -> MODER &= ~(3 << (pin * 2)); // Sicherung! Die 2 Bits in dem Pin erstmal löschen
	port -> MODER |= (mode << (pin * 2));

	port -> PUPDR &= ~(3 << (pin * 2));
	port -> PUPDR |= (pull << (pin * 2));

	port -> OTYPER &= ~(1 << pin);
	port -> OTYPER |= (ot << pin);
}

// GPIO-Write
void gpioWrite(GPIO_TypeDef* port, uint8_t pin, uint8_t state)
{
	if(state == 1)
	{
		port -> ODR |= (1 << pin); // Pin auf 1 setzen z.b LED an
	}
	else
	{
		port -> ODR &= ~(1 << pin); // Pin auf 0 setzen z.b LED aus
	}
}

// GPIO-Read
uint8_t gpioRead(GPIO_TypeDef* port, uint8_t pin)
{
	// Pin isolieren
	if((port -> IDR & (1 << pin)) != 0)
	{
		return 1; // 1 zurück, wenn Spannung da ist
	}
	else
	{
		return 0; // 0 zurück, wenn Spannung nicht da ist
	}
}

// GPIO-Toggle
void gpioToggle(GPIO_TypeDef* port, uint8_t pin)
{
	port -> ODR ^= (1 << pin); // XOR schaltet den Pin um
}

// Timer Functions
// TIMER 3
void setup_timer_3(void)
{
	RCC -> APB1ENR |= RCC_APB1ENR_TIM3EN;

	TIM3 -> PSC = 32000; // Frequenzteiler
	TIM3 -> ARR = 1; // Auto Reload Reg (Limit)

	TIM3 -> DIER |= (1 << 0); // UIE-Bit setzen

	NVIC_EnableIRQ(TIM3_IRQn); // Timer-Interrupt in NVIC-Controller freischalten

	TIM3 -> CR1 |= TIM_CR1_CEN; // Control Reg 1 (Timer starten)
}

// TIMER 4
void setup_timer_4(void)
{
	RCC -> APB1ENR |= RCC_APB1ENR_TIM4EN;

	TIM4 -> PSC = 32000;
	TIM4 -> ARR = 1;

	TIM4 -> DIER |= (1 << 0);

	NVIC_EnableIRQ(TIM4_IRQn);

	TIM4 -> CR1 |= TIM_CR1_CEN;

}

void setup_Dac(void)
{
	gpioConfig(GPIOA, 4, 3, 0, 0); // PA4 (DAC1);

	RCC -> APB1ENR |= RCC_APB1ENR_DACEN; // Clock für den Dac enable

	DAC -> CR |= DAC_CR_EN1; // DAC Channel 1 enable

	DAC -> CR |= (7 << 3);


}

void TIM3_IRQHandler(void)
{
	if (TIM3->SR & (1 << 0))
	{
		TIM3->SR &= ~(1 << 0);

		// Aktion
		//gpioToggle(GPIOB, 9);

		if(gpioRead(GPIOC, 6) == 0)
		{
		 cnt++;
		}

		uint8_t signalAAktuellerZustand = gpioRead(GPIOA, 1);
		uint8_t signalBAktuellerZustand = gpioRead(GPIOA, 8);
		uint8_t knopfTasteAktuellerZustand = gpioRead(GPIOA, 15);


		// Knopftaste Auswerten
		if (knopfTasteAktuellerZustand == 0 && knopfTasteLetzterZustand == 1)
		{
			drehCnt = 0;
		}
		knopfTasteLetzterZustand = knopfTasteAktuellerZustand; // merken

		// Drehung Auswerten
		if (signalAAktuellerZustand != signalALetzterZustand)
		{
			if (signalBAktuellerZustand == signalAAktuellerZustand) // wenn Sig A und Sig B gleiche aktuelle Zustände haben == Linksdrehung
			{
				drehCnt--;
			}
			else
			{
				drehCnt++; // ansonsten == Rechtsdrehung
			}

		}
		signalALetzterZustand = signalAAktuellerZustand;


	}
}

// delay
void delay(unsigned ms)
{
	while( ms-- > 0){

		for(volatile unsigned i = 0; i < 1000; i++){

			asm("NOP");
		}
	}
}
