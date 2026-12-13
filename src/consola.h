#pragma once
/***************************************************************************
 *  CONSOLA WEB ( copia de Serial )
 *
 *  Poner  #include "consola.h"  DESPUÉS de los #include de cada archivo
 *  que use Serial. Todo Serial.print/println/printf pasa a la consola web
 *  ( /consola ) y sigue saliendo por el puerto serie real.
 *
 *  Un único objeto compartido por todos los archivos ( consolaObj() ).
 *  El buffer NO existe hasta que alguien abre /consola y se libera solo
 *  si nadie lo pide durante CONSOLA_CADUCA ms. Sin consola abierta, 0 bytes.
 ***************************************************************************/
#include <Arduino.h>

#define CONSOLA_TAM 2048        // Bytes De Histórico ( Solo Mientras Está Abierta )
#define CONSOLA_CADUCA 120000UL // ms Sin Peticiones Para Liberar El Buffer

class ConsolaWeb : public Print
{
public:
  decltype(Serial) &real = Serial; // El Serial De Verdad ( Antes Del #define De Abajo )
  char *buf = nullptr;
  volatile uint32_t total = 0; // Bytes Escritos Desde Que Se Activó
  uint32_t ultimoUso = 0;
  portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;

  void begin(unsigned long b) { real.begin(b); }
  void flush() { real.flush(); }
  int available() { return real.available(); }
  int read() { return real.read(); }
  void setTimeout(unsigned long t) { real.setTimeout(t); }

  // Reserva El Buffer ( Si No Existe ) Y Marca Uso. false = Sin RAM.
  bool activar()
  {
    ultimoUso = millis();
    if (buf)
      return true;
    if (ESP.getMaxAllocHeap() < CONSOLA_TAM + 8000)
      return false;
    char *nb = (char *)malloc(CONSOLA_TAM);
    if (!nb)
      return false;
    portENTER_CRITICAL(&mux);
    total = 0;
    buf = nb;
    portEXIT_CRITICAL(&mux);
    return true;
  }

  // Libera El Buffer Si Nadie Lo Usa Desde Hace CONSOLA_CADUCA ms
  void vigila()
  {
    if (buf && (uint32_t)(millis() - ultimoUso) > CONSOLA_CADUCA)
    {
      portENTER_CRITICAL(&mux);
      char *b = buf;
      buf = nullptr;
      total = 0;
      portEXIT_CRITICAL(&mux);
      free(b);
    }
  }

  size_t write(uint8_t c) override
  {
    portENTER_CRITICAL(&mux);
    if (buf)
    {
      buf[total % CONSOLA_TAM] = (char)c;
      total++;
    }
    portEXIT_CRITICAL(&mux);
    return real.write(c);
  }
  size_t write(const uint8_t *p, size_t n) override
  {
    portENTER_CRITICAL(&mux);
    if (buf)
    {
      for (size_t i = 0; i < n; i++)
        buf[(total + i) % CONSOLA_TAM] = (char)p[i];
      total += n;
    }
    portEXIT_CRITICAL(&mux);
    return real.write(p, n);
  }

  // Copia Hasta max Bytes Desde La Posición 'desde'. Devuelve Bytes Copiados Y La Nueva Posición.
  size_t leer(uint32_t desde, char *out, size_t max, uint32_t &nueva)
  {
    ultimoUso = millis();
    size_t n = 0;
    portENTER_CRITICAL(&mux);
    uint32_t t = total;
    if (buf)
    {
      if (desde > t)
        desde = t; // Cliente Adelantado ( Buffer Reiniciado )
      if (t - desde > CONSOLA_TAM)
        desde = t - CONSOLA_TAM; // Cliente Muy Atrasado
      n = t - desde;
      if (n > max)
        n = max;
      for (size_t i = 0; i < n; i++)
        out[i] = buf[(desde + i) % CONSOLA_TAM];
    }
    nueva = desde + n;
    portEXIT_CRITICAL(&mux);
    return n;
  }
};

// Objeto único compartido por todos los .cpp ( la variable estática de una
// función inline es la misma en todas las unidades de compilación ).
inline ConsolaWeb &consolaObj()
{
  static ConsolaWeb c;
  return c;
}

#define Consola (consolaObj())
#define Serial (consolaObj()) // A Partir De Aquí Todo Serial.xxx Pasa Por La Copia