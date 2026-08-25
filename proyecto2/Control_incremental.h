class Control_incremental {
  private:
    int _pinEntrada;
    int _pinSalida;
    float _tempReferencia;

    const float PERIODO = 0.0083333;   // 1/120 Hz → medio ciclo de 60Hz

    float _tempActual;
    float _tiempo_timer;               // Tiempo calculado (0 a PERIODO)

    unsigned long _tiempoInicio;       // Marca de tiempo en microsegundos
    bool _esperandoDisparo;            // Indica si está contando el timer

  public:
    // Constructor
    Control_incremental(int pinEntrada, int pinSalida, float tempReferencia) {
      _pinEntrada     = pinEntrada;
      _pinSalida      = pinSalida;
      _tempReferencia = tempReferencia;

      _tempActual      = 0.0;
      _tiempo_timer    = 0.0;
      _tiempoInicio    = 0;
      _esperandoDisparo = false;

      pinMode(_pinEntrada, INPUT);
      pinMode(_pinSalida,  OUTPUT);
      digitalWrite(_pinSalida, LOW);
    }

    // Calcula el tiempo_timer según la temperatura actual
    // Mientras más lejos esté de la referencia → tiempo más corto (menos disparo)
    // Mientras más cerca esté                  → tiempo más cercano al PERIODO
    void calcularTimer(float tempActual) {
      _tempActual = tempActual;

      if (_tempActual >= _tempReferencia) {
        // Temperatura alcanzada o superada → disparo al límite del periodo
        _tiempo_timer = PERIODO;
      } else {
        // Proporción lineal: qué tan cerca está la temperatura actual de la referencia
        // Se asume que el rango mínimo útil es 0°C (puedes ajustarlo)
        float proporcion = _tempActual / _tempReferencia;

        // Clamp entre 0 y 1 por seguridad
        if (proporcion < 0.0) proporcion = 0.0;
        if (proporcion > 1.0) proporcion = 1.0;

        _tiempo_timer = proporcion * PERIODO;
      }
    }

    // Debe llamarse continuamente en loop()
    // Detecta el flanco de subida en pinEntrada y gestiona el disparo
    void actualizar() {
      static bool estadoAnterior = LOW;
      bool estadoActual = digitalRead(_pinEntrada);

      // Detecta flanco de subida (cruce por cero → inicio de semiciclo)
      if (estadoActual == HIGH && estadoAnterior == LOW) {
        if (_tiempo_timer == 0.0) {
          // Sin disparo: temperatura muy baja
          digitalWrite(_pinSalida, LOW);
          _esperandoDisparo = false;
        } else {
          // Inicia la cuenta del timer
          _tiempoInicio     = micros();
          _esperandoDisparo = true;
          digitalWrite(_pinSalida, LOW);
        }
      }

      // Si está contando, verifica si ya se cumplió el tiempo_timer
      if (_esperandoDisparo) {
        unsigned long ahora   = micros();
        unsigned long elapsed = ahora - _tiempoInicio;
        unsigned long timerUs = (unsigned long)(_tiempo_timer * 1e6); // a microsegundos

        if (elapsed >= timerUs) {
          digitalWrite(_pinSalida, HIGH);   // Disparo → manda el 1 lógico
          _esperandoDisparo = false;
        }
      }

      estadoAnterior = estadoActual;
    }

    // Getters de diagnóstico (opcionales)
    float getTiempoTimer()    { return _tiempo_timer; }
    float getTempReferencia() { return _tempReferencia; }
    void  setTempReferencia(float nuevaRef) { _tempReferencia = nuevaRef; }
    void setTempRef(float nuevaRef) {_tempReferencia = nuevaRef;}
};