#ifndef DISPLAY_H
#define DISPLAY_H

#include <LiquidCrystal_I2C.h>

class Display {
  private:
    float _umbralLluvia;
    // Creamos el objeto LCD dentro de la clase para que sea ordenado
    LiquidCrystal_I2C _lcd; 

  public:
    // Constructor: usamos una "lista de inicialización" para el LCD
    Display(float umbralLluvi) : _lcd(0x27, 16, 2) {
      _umbralLluvia = umbralLluvi;
    }

    // El LCD necesita inicializarse en el setup()
    void inicializar() {
      _lcd.init();
      _lcd.backlight();
    }

    void mostrarPantallaPrincipal(float temperaturaActual, float tempRef, float h) {
      _lcd.setCursor(0, 0);
      _lcd.print("T:");
      _lcd.print(temperaturaActual, 1);
      _lcd.print("C TR:");
      _lcd.print(tempRef, 1);
      _lcd.print("C");

      _lcd.setCursor(0, 1);
      _lcd.print("H:");
      _lcd.print((int)h); // Casting a int para que no ocupe mucho espacio
      _lcd.print("% ");
      
      // Usamos la variable privada con guion bajo para no confundir
      if (h >= _umbralLluvia) {
        _lcd.print("| LLUEVE  ");
      } else {
        _lcd.print("| SOLEADO ");
      }
    }

    LiquidCrystal_I2C getlcd() { return _lcd; }
}; 

#endif