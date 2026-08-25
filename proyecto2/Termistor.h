class Termistor {
  private:
    int _pin;
    int valorADC;
    float voltaje;
    float x;

  public:
    // Constructor: recibe el pin analógico, inicializa el resto en 0
    Termistor(int pin) {
      _pin = pin;
      valorADC = 0;
      voltaje = 0.0;
      x = 0.0;
    }

    // Función que lee el sensor y retorna la temperatura linealizada
    float leerTemperatura() {
      valorADC = analogRead(_pin);              // Lee el ADC (0 - 1023)
      voltaje = (valorADC * 5.0) / 1023.0;     // Convierte a voltaje (0V - 5V)
      x = (4.591 - voltaje) / 0.0508;          // Linealización → temperatura
      return x;
    }
};