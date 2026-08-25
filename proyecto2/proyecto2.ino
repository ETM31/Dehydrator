#include <Wire.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>

#include "Termistor.h"
#include "Control_incremental.h"
#include "Ventiladores.h"
#include "Teclado.h" 
#include "Display.h"

// --- Configuración Teclado ---
byte pinesFilas[] = {13, 12, 11, 10}; 
byte pinesCols[]  = {8, 7, 6, 5};     

// Variables y Configuración
float umbralLluvia = 90.0;
float tempRef = 60.0;

// Instancia de la pantalla (ella creará su propio objeto LCD internamente)
Display pantalla(umbralLluvia);
LiquidCrystal_I2C lcd(0x27, 16, 2); // Objeto global para usar en funciones del main

Termistor sensadoTemp(A0);
Control_incremental control_inc(2, 3, tempRef);
Ventiladores vents(9, 4, tempRef);
Teclado teclado(pinesFilas, pinesCols);

#define DHTPIN 2 
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

float temperaturaActual = 0;
int h = 0;

void setup() {
  Serial.begin(9600);
  dht.begin();
  
  // Inicializamos la pantalla a través de su clase
  pantalla.inicializar();
  
  // Si tu clase Display tiene un getter para el LCD, lo vinculamos
  // Esto permite que el 'lcd' del main sea el mismo que usa la clase
  lcd = pantalla.getlcd(); 
  
  delay(1000);
}

void loop() {
  // 1. Lectura de Sensores
  temperaturaActual = sensadoTemp.leerTemperatura();
  float humedadLeida = dht.readHumidity();
  
  // Validar que la lectura del DHT sea correcta antes de asignar
  if (!isnan(humedadLeida)) {
    h = (int)humedadLeida;
  }

  // 2. Revisar Teclado (Interacción de Usuario)
  char tecla = teclado.leerTecla();
  if (tecla == 'A') {
    configurarNuevaTempRef();
  }

  // 3. Lógica de Control (Lazo Cerrado)
  control_inc.calcularTimer(temperaturaActual);
  control_inc.actualizar();

  // Determinamos estado del actuador para la refrigeración
  bool focoApagado = (control_inc.getTiempoTimer() == 0.0);
  vents.actualizar(temperaturaActual, focoApagado);

  // 4. Actualización de Interfaz
  pantalla.mostrarPantallaPrincipal(temperaturaActual, tempRef, h);
}

// --- Función para el menú de configuración ---
void configurarNuevaTempRef() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Nueva Temp Ref:");
  lcd.setCursor(0, 1);
  lcd.print("-> ");

  // leerCadena bloquea el loop hasta presionar '#' o '*'
  String entrada = teclado.leerCadena(4); 
  
  if (entrada.length() > 0) {
    float nuevaRef = entrada.toFloat();
    
    // Validación de seguridad para el foco/resistencia
    if (nuevaRef >= 20.0 && nuevaRef <= 100.0) {
      tempRef = nuevaRef;
      
      // Sincronización: Avisamos a los actuadores del cambio
      control_inc.setTempRef(tempRef); 
      vents.setTempRef(tempRef);

      lcd.clear();
      lcd.print("TR Actualizada!");
      lcd.setCursor(0, 1);
      lcd.print("Valor: " + String(tempRef, 1));
    } else {
      lcd.clear();
      lcd.print("Error: Rango");
      lcd.setCursor(0, 1);
      lcd.print("20C - 100C");
    }
  } else {
    lcd.clear();
    lcd.print("Cancelado");
  }
  
  delay(1500);
  lcd.clear();
}