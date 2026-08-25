#include <Keypad.h>

class Teclado{
  private:
    const static byte FILAS = 4;
    const static byte COLS  = 4;

    char _teclas[FILAS][COLS] = {
      {'1', '2', '3', 'A'},
      {'4', '5', '6', 'B'},
      {'7', '8', '9', 'C'},
      {'*', '0', '#', 'D'}
    };

    byte _pinesFilas[FILAS];
    byte _pinesCols[COLS];

    Keypad* _keypad;

  public:
    // Constructor
    // pinesFilas[] → 4 pines conectados a las filas del teclado
    // pinesCols[]  → 4 pines conectados a las columnas del teclado
    Teclado(byte pinesFilas[FILAS], byte pinesCols[COLS]) {
      for (int i = 0; i < FILAS; i++) _pinesFilas[i] = pinesFilas[i];
      for (int i = 0; i < COLS;  i++) _pinesCols[i]  = pinesCols[i];

      _keypad = new Keypad(makeKeymap(_teclas), _pinesFilas, _pinesCols, FILAS, COLS);
    }

    // Destructor
    ~Teclado() {
      delete _keypad;
    }

    // Retorna el carácter presionado, o '\0' si no hay ninguna tecla
    char leerTecla() {
      return _keypad->getKey();
    }

    // Retorna true si una tecla específica está siendo presionada
    bool teclaPresionada(char tecla) {
      return leerTecla() == tecla;
    }

    // Lee una cadena numérica hasta presionar '#' como confirmación
    // y '*' como borrar último carácter
    // maxLen → longitud máxima del string
    String leerCadena(int maxLen = 10) {
      String entrada = "";

      while (true) {
        char tecla = _keypad->getKey();

        if (tecla) {
          if (tecla == '#') {
            // Confirmar entrada
            break;
          } else if (tecla == '*') {
            // Borrar último carácter
            if (entrada.length() > 0)
              entrada.remove(entrada.length() - 1);
          } else if ((int)entrada.length() < maxLen) {
            entrada += tecla;
          }
        }
      }

      return entrada;
    }
};