class Ventiladores {
  private:
    int _pinAzul;
    int _pinRojo;

    float _tempReferencia;
    float _tempActual;

    // Voltaje promedio del ventilador azul en operación normal (3V de 12V → 64/255 PWM)
    float _voltajeNormal;              // Modificable desde el constructor o setter
    int   _pwmNormal;                  // Valor PWM calculado a partir del voltaje

    bool _emergenciaActiva;
    bool _azulActivo;

    // Convierte voltaje (0-12V) a valor PWM (0-255)
    int voltajeAPWM(float voltaje) {
      int pwm = (int)((voltaje / 12.0) * 255.0);
      if (pwm < 0)   pwm = 0;
      if (pwm > 255) pwm = 255;
      return pwm;
    }

  public:
    // Constructor
    // pinAzul      → pin PWM del arduino (debe ser pin PWM: 3,5,6,9,10,11)
    // pinRojo      → pin digital de salida para activar circuito de emergencia
    // tempRef      → temperatura de referencia
    // voltajeNormal→ voltaje promedio de operación normal del ventilador azul (default 3V)
    Ventiladores(int pinAzul, int pinRojo, float tempRef, float voltajeNormal = 3.0) {
      _pinAzul        = pinAzul;
      _pinRojo        = pinRojo;
      _tempReferencia = tempRef;
      _voltajeNormal  = voltajeNormal;
      _pwmNormal      = voltajeAPWM(_voltajeNormal);

      _tempActual      = 0.0;
      _emergenciaActiva = false;
      _azulActivo       = false;

      pinMode(_pinAzul, OUTPUT);
      pinMode(_pinRojo, OUTPUT);

      analogWrite(_pinAzul,       _pwmNormal);  // Arranca en voltaje normal
      digitalWrite(_pinRojo, LOW);
    }

    // Debe llamarse en loop() con la temperatura actual y el estado del foco
    // focoApagado → true si el control incremental tiene tiempo_timer == 0 (sin disparo)
    void actualizar(float tempActual, bool focoApagado) {
      _tempActual = tempActual;

      // ─── VENTILADOR AZUL ─────────────────────────────────────────────────
      if (_tempActual >= _tempReferencia + 5.0) {
        // 5°C por encima → ventilador azul a 12V
        analogWrite(_pinAzul, 255);
        _azulActivo = true;
      } else if (_tempActual < _tempReferencia) {
        // Regresó a temperatura de referencia → vuelve a voltaje normal
        analogWrite(_pinAzul, _pwmNormal);
        _azulActivo = false;
      }
      // Entre tempRef y tempRef+5 → mantiene estado actual sin cambios bruscos

      // ─── VENTILADOR ROJO (EMERGENCIA) ────────────────────────────────────
      if (!_emergenciaActiva) {
        // Condiciones para ACTIVAR emergencia:
        // 1. Temperatura > referencia + 8°C
        // 2. Ventilador azul encendido al 100%
        // 3. Foco completamente apagado
        if (_tempActual >= _tempReferencia + 8.0 && _azulActivo && focoApagado) {
          digitalWrite(_pinRojo, HIGH);    // Activa circuito de emergencia
          _emergenciaActiva = true;
        }
      } else {
        // Condición para DESACTIVAR emergencia:
        // La temperatura regresó a la referencia
        if (_tempActual <= _tempReferencia) {
          digitalWrite(_pinRojo, LOW);     // Desactiva circuito de emergencia
          _emergenciaActiva = false;
        }
      }
    }

    // ─── Getters / Setters de diagnóstico ──────────────────────────────────
    bool  getEmergenciaActiva()           { return _emergenciaActiva; }
    bool  getAzulActivo()                 { return _azulActivo; }
    float getVoltajeNormal()              { return _voltajeNormal; }

    void  setVoltajeNormal(float voltaje) {
      _voltajeNormal = voltaje;
      _pwmNormal     = voltajeAPWM(voltaje);
      // Si no está en emergencia ni en alta temperatura, aplica de inmediato
      if (!_azulActivo) analogWrite(_pinAzul, _pwmNormal);
    }

    void setTempReferencia(float nuevaRef) { _tempReferencia = nuevaRef; }
    void setTempRef(float nuevaRef) {_tempReferencia = nuevaRef;}

};