//Sticky Tiempo V1.0.2 - TACTIL - Detalle max info Open-Meteo + Gestos
// Base V1.0.1 + tactil GT911 (astro V9) - 6 idiomas
// Tap en EXTERIOR y 3 dias -> detalle con borde fino, 2 columnas con icono
// Swipe izq/der navega entre detalles, tap vuelve a resumen
// Open-Meteo ampliado a todos los datos posibles

#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <FS.h>
#include <SdFat.h>
// SdFat para exFAT 64GB (como CrossPoint)
SdFs sdFat;
FsFile dirFile;
bool usandoSdFat = false;
#define USE_PARTIAL_EPAPER
#include <Seeed_GFX.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <time.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <Preferences.h>
#pragma once
#include <Arduino.h>

// tiempo - naturaleza.png 80x80
const unsigned char icon_tiempo_80x80[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1e, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3f, 0x80, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7f, 0x80, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x0f, 0x80, 0x00, 0x00, 0x7e, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x0f, 0xe0, 0x7f, 0x81, 0xfc, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x0f, 0xc1, 0xff, 0xf0, 0xfc, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x0f, 0x87, 0xff, 0xfc, 0x7c, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x07, 0x1f, 0xff, 0xfe, 0x3c, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x06, 0x3f, 0xff, 0xff, 0x18, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x04, 0x7f, 0xff, 0xff, 0x88, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xc0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xe0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x01, 0xff, 0xff, 0xff, 0xe0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x01, 0xff, 0xff, 0xff, 0xf0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x03, 0xff, 0xff, 0xff, 0xf0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x03, 0xff, 0xff, 0xff, 0xf0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x23, 0xff, 0xff, 0xff, 0xf9, 0x80,
  0x00, 0x00, 0x00, 0x00, 0xe7, 0xff, 0xff, 0xff, 0xf9, 0xc0,
  0x00, 0x00, 0x00, 0x00, 0xe7, 0xff, 0xff, 0xff, 0xf9, 0xf0,
  0x00, 0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xff, 0xf9, 0xf8,
  0x00, 0x00, 0x00, 0x1f, 0x81, 0xff, 0xff, 0xff, 0xf9, 0xf8,
  0x00, 0x00, 0x01, 0xff, 0xf8, 0x7f, 0xff, 0xff, 0xf9, 0xf0,
  0x00, 0x00, 0x0f, 0xff, 0xfe, 0x1f, 0xff, 0xff, 0xf9, 0xc0,
  0x00, 0x00, 0x3f, 0xff, 0xff, 0x8f, 0xff, 0xff, 0xf9, 0x80,
  0x00, 0x00, 0x7f, 0xff, 0xff, 0xc7, 0xff, 0xff, 0xf0, 0x00,
  0x00, 0x00, 0xff, 0xff, 0xff, 0xf3, 0xff, 0xff, 0xf0, 0x00,
  0x00, 0x01, 0xff, 0xff, 0xff, 0xf9, 0xff, 0xff, 0xf0, 0x00,
  0x00, 0x03, 0xff, 0xff, 0xff, 0xfc, 0xff, 0xff, 0xe0, 0x00,
  0x00, 0x07, 0xff, 0xff, 0xff, 0xfe, 0x7f, 0xff, 0xc0, 0x00,
  0x00, 0x0f, 0xff, 0xff, 0xff, 0xfe, 0x3f, 0xff, 0xc0, 0x00,
  0x00, 0x0f, 0xff, 0xff, 0xff, 0xff, 0x3f, 0xff, 0x88, 0x00,
  0x00, 0x1f, 0xff, 0xff, 0xff, 0xff, 0x9f, 0xff, 0x18, 0x00,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xff, 0x9f, 0xfe, 0x3c, 0x00,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xff, 0x8f, 0xf8, 0x7c, 0x00,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xff, 0xcf, 0xe0, 0xfc, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xcf, 0x01, 0xfc, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xc0, 0x00, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xe0, 0x00, 0x00, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xe0, 0x78, 0x00, 0x00,
  0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xe3, 0xff, 0x00, 0x00,
  0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xef, 0xff, 0xc0, 0x00,
  0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xe0, 0x00,
  0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xf0, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xf8, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfc, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfc, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x03, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x07, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x0f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x1f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x1f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x3f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x3f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x3f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfc, 0x00,
  0x3f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfc, 0x00,
  0x3f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xf8, 0x00,
  0x1f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xf0, 0x00,
  0x1f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xe0, 0x00,
  0x0f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xc0, 0x00,
  0x07, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x80, 0x00,
  0x01, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfc, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
#define ICON_TIEMPO_80X80_W 80
#define ICON_TIEMPO_80X80_H 80

const unsigned char icon_astro_80x80[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0xE0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x07, 0xFF, 0xFC, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x1F, 0xFF, 0xFF, 0x80, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7F, 0xFF, 0xFF, 0xC0, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x80, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x03, 0xFF, 0xFF, 0xF0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x0F, 0xFF, 0xFC, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x1F, 0xFF, 0xF0, 0x04, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3F, 0xFF, 0xE0, 0x1E, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3F, 0xFF, 0xC0, 0x1E, 0x00, 0x00, 0x00,
  0x00, 0x01, 0xC0, 0x7F, 0xFF, 0x80, 0x3F, 0x01, 0xC0, 0x00,
  0x00, 0x0E, 0x00, 0xFF, 0xFF, 0x0F, 0xFF, 0x00, 0x70, 0x00,
  0x00, 0x38, 0x00, 0xFF, 0xFE, 0x0F, 0xFF, 0x00, 0x1C, 0x00,
  0x00, 0x70, 0x01, 0xFF, 0xFE, 0x0F, 0xFF, 0xE0, 0x0E, 0x00,
  0x00, 0xE0, 0x01, 0xFF, 0xFC, 0x07, 0xFF, 0xF0, 0x03, 0x00,
  0x01, 0xC0, 0x03, 0xFF, 0xFC, 0x07, 0xFF, 0xF8, 0x01, 0x80,
  0x03, 0x80, 0x03, 0xFF, 0xF8, 0x03, 0xFF, 0xF0, 0x01, 0xC0,
  0x03, 0x00, 0x03, 0xFF, 0xF8, 0x03, 0xFF, 0xE0, 0x00, 0xC0,
  0x03, 0x00, 0x07, 0xFF, 0xF8, 0x07, 0xFF, 0x80, 0x00, 0xC0,
  0x03, 0x00, 0x07, 0xFF, 0xF8, 0x07, 0xFF, 0x00, 0x00, 0xC0,
  0x03, 0x80, 0x07, 0xFF, 0xF0, 0x07, 0xFF, 0x00, 0x01, 0xC0,
  0x01, 0xC0, 0x07, 0xFF, 0xF0, 0x07, 0xFF, 0x00, 0x03, 0xC0,
  0x01, 0xE0, 0x07, 0xFF, 0xF0, 0x07, 0x9F, 0x00, 0x07, 0x80,
  0x00, 0xF8, 0x07, 0xFF, 0xF0, 0x00, 0x0F, 0x00, 0x0F, 0x00,
  0x00, 0x7E, 0x07, 0xFF, 0xF0, 0x00, 0x02, 0x00, 0x7E, 0x00,
  0x00, 0x3F, 0xC7, 0xFF, 0xF0, 0x00, 0x00, 0x01, 0xFC, 0x00,
  0x00, 0x0F, 0xFF, 0xFF, 0xF8, 0x00, 0x00, 0x1F, 0xF0, 0x00,
  0x00, 0x03, 0xFF, 0xFF, 0xF8, 0x00, 0x03, 0xFF, 0xC0, 0x00,
  0x00, 0x00, 0xFF, 0xFF, 0xFC, 0x3F, 0xFF, 0xFF, 0x00, 0x00,
  0x00, 0x00, 0x1F, 0xFF, 0xFF, 0xFF, 0xFF, 0xF8, 0x00, 0x00,
  0x00, 0x00, 0x03, 0xFF, 0xFF, 0xFF, 0xFF, 0x80, 0x00, 0x00,
  0x00, 0x00, 0x03, 0xFF, 0xFF, 0xFF, 0xF0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x43, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0xE1, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x07, 0xE1, 0xFF, 0xFF, 0x80, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x07, 0xF8, 0xFF, 0xFF, 0xC0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x03, 0xFC, 0xFF, 0xFF, 0xE0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x03, 0xF8, 0x7F, 0xFF, 0xF8, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x07, 0xE0, 0x7F, 0xFF, 0xFC, 0x00, 0x01, 0x80, 0x00,
  0x00, 0x07, 0xE0, 0x3F, 0xFF, 0xFF, 0x00, 0x0F, 0x80, 0x00,
  0x00, 0x00, 0x60, 0x1F, 0xFF, 0xFF, 0xF0, 0xFF, 0x80, 0x00,
  0x00, 0x00, 0x00, 0x0F, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xFF, 0xFF, 0xFF, 0xFE, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x03, 0xFF, 0xFF, 0xFF, 0xFC, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x01, 0xFF, 0xFF, 0xFF, 0xF8, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7F, 0xFF, 0xFF, 0xE0, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3F, 0xFF, 0xFF, 0xC0, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x07, 0xFF, 0xFE, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xF0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
#define ICON_TIEMPO_80X80_W 80
#define ICON_TIEMPO_80X80_H 80


// actualizar - actualizar.png 80x80
const unsigned char icon_actualizar_80x80[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x7F, 0xFC, 0x00, 0x00, 0x0F, 0x00, 0x00, 0x00,
  0x00, 0x07, 0xFF, 0xFF, 0xE0, 0x00, 0x1F, 0x80, 0x00, 0x00, 0x00, 0x3F,
  0xFF, 0xFF, 0xFC, 0x00, 0x1F, 0x80, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF,
  0xFF, 0x00, 0x1F, 0x80, 0x00, 0x00, 0x03, 0xFF, 0xFF, 0xFF, 0xFF, 0xC0,
  0x1F, 0x80, 0x00, 0x00, 0x0F, 0xFF, 0xFF, 0xFF, 0xFF, 0xF0, 0x1F, 0x80,
  0x00, 0x00, 0x3F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFC, 0x1F, 0x80, 0x00, 0x00,
  0x7F, 0xFF, 0x80, 0x01, 0xFF, 0xFE, 0x1F, 0x80, 0x00, 0x01, 0xFF, 0xF8,
  0x00, 0x00, 0x1F, 0xFF, 0x9F, 0x80, 0x00, 0x03, 0xFF, 0xE0, 0x00, 0x00,
  0x07, 0xFF, 0xDF, 0x80, 0x00, 0x07, 0xFF, 0x80, 0x00, 0x00, 0x01, 0xFF,
  0xFF, 0x80, 0x00, 0x0F, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x7F, 0xFF, 0x80,
  0x00, 0x1F, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xFF, 0x80, 0x00, 0x3F,
  0xF0, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xFF, 0x80, 0x00, 0x7F, 0xE0, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xFF, 0x80, 0x00, 0xFF, 0x80, 0x00, 0x00, 0x00,
  0x00, 0x01, 0xFF, 0x80, 0x00, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,
  0xFF, 0x80, 0x01, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xFF, 0xFF, 0x80,
  0x03, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xFF, 0xFF, 0x80, 0x03, 0xFC,
  0x00, 0x00, 0x00, 0x00, 0x3F, 0xFF, 0xFF, 0x80, 0x07, 0xF8, 0x00, 0x00,
  0x00, 0x00, 0x3F, 0xFF, 0xFF, 0x00, 0x07, 0xF0, 0x00, 0x00, 0x00, 0x00,
  0x3F, 0xFF, 0xFF, 0x00, 0x0F, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xFF,
  0xFC, 0x00, 0x0F, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x1F, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xC0,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xC0, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x7F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x7F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFE, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7C, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x1C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3E,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x7F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFE,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFE, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFE, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x01, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xFC,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xF8, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xF8, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x07, 0xF0, 0x00, 0x3F, 0xFF, 0xF8, 0x00, 0x00,
  0x00, 0x00, 0x0F, 0xF0, 0x00, 0xFF, 0xFF, 0xFC, 0x00, 0x00, 0x00, 0x00,
  0x0F, 0xE0, 0x00, 0xFF, 0xFF, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xE0,
  0x01, 0xFF, 0xFF, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xC0, 0x01, 0xFF,
  0xFF, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x7F, 0xC0, 0x01, 0xFF, 0xFF, 0xF8,
  0x00, 0x00, 0x00, 0x00, 0x7F, 0x80, 0x01, 0xFF, 0x80, 0x00, 0x00, 0x00,
  0x00, 0x00, 0xFF, 0x00, 0x01, 0xFF, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01,
  0xFF, 0x00, 0x01, 0xFF, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x07, 0xFE, 0x00,
  0x01, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xFC, 0x00, 0x01, 0xFF,
  0xF8, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xF8, 0x00, 0x01, 0xFF, 0xFE, 0x00,
  0x00, 0x00, 0x00, 0x7F, 0xF0, 0x00, 0x01, 0xFF, 0xFF, 0x80, 0x00, 0x00,
  0x00, 0xFF, 0xE0, 0x00, 0x01, 0xFB, 0xFF, 0xE0, 0x00, 0x00, 0x07, 0xFF,
  0xC0, 0x00, 0x01, 0xF9, 0xFF, 0xF8, 0x00, 0x00, 0x1F, 0xFF, 0x80, 0x00,
  0x01, 0xF8, 0x7F, 0xFF, 0x80, 0x01, 0xFF, 0xFE, 0x00, 0x00, 0x01, 0xF8,
  0x3F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFC, 0x00, 0x00, 0x01, 0xF8, 0x0F, 0xFF,
  0xFF, 0xFF, 0xFF, 0xF0, 0x00, 0x00, 0x01, 0xF8, 0x03, 0xFF, 0xFF, 0xFF,
  0xFF, 0xC0, 0x00, 0x00, 0x01, 0xF8, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x00,
  0x00, 0x00, 0x01, 0xF8, 0x00, 0x3F, 0xFF, 0xFF, 0xFC, 0x00, 0x00, 0x00,
  0x01, 0xF8, 0x00, 0x07, 0xFF, 0xFF, 0xE0, 0x00, 0x00, 0x00, 0x00, 0xF0,
  0x00, 0x00, 0x3F, 0xFE, 0x00, 0x00, 0x00, 0x00,
};
#define ICON_ACTUALIZAR_80X80_W 80
#define ICON_ACTUALIZAR_80X80_H 80

// buscar - busqueda.png 80x80
const unsigned char icon_buscar_80x80[] PROGMEM = {
  0x00, 0x00, 0x00, 0x1F, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x01, 0xFF, 0xFF, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xFF,
  0xFF, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xFF, 0xFF, 0xFF,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xC0, 0x00,
  0x00, 0x00, 0x00, 0x01, 0xFF, 0xFF, 0xFF, 0xFF, 0xF0, 0x00, 0x00, 0x00,
  0x00, 0x07, 0xFF, 0xFF, 0xFF, 0xFF, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x0F,
  0xFF, 0xE0, 0x00, 0xFF, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xFF, 0x00,
  0x00, 0x1F, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xF8, 0x00, 0x00, 0x07,
  0xFF, 0x80, 0x00, 0x00, 0x00, 0x7F, 0xF0, 0x00, 0x00, 0x01, 0xFF, 0xC0,
  0x00, 0x00, 0x00, 0xFF, 0xC0, 0x00, 0x00, 0x00, 0x7F, 0xE0, 0x00, 0x00,
  0x01, 0xFF, 0x80, 0x00, 0x00, 0x00, 0x3F, 0xE0, 0x00, 0x00, 0x03, 0xFF,
  0x00, 0x00, 0x00, 0x00, 0x1F, 0xF0, 0x00, 0x00, 0x03, 0xFC, 0x00, 0x00,
  0x00, 0x00, 0x0F, 0xF8, 0x00, 0x00, 0x07, 0xFC, 0x00, 0x00, 0x00, 0x00,
  0x07, 0xFC, 0x00, 0x00, 0x0F, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x03, 0xFC,
  0x00, 0x00, 0x0F, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFE, 0x00, 0x00,
  0x1F, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFE, 0x00, 0x00, 0x1F, 0xE0,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x3F, 0xC0, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7F, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x7F, 0x80, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3F,
  0x80, 0x00, 0x7F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x80, 0x00,
  0x7F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x7F, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xC0, 0x00, 0x7F, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x1F, 0xC0, 0x00, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x1F, 0xC0, 0x00, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F,
  0xC0, 0x00, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xC0, 0x00,
  0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xE0, 0x00, 0xFE, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xE0, 0x00, 0xFE, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x0F, 0xE0, 0x00, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x0F, 0xE0, 0x00, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F,
  0xE0, 0x00, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xE0, 0x00,
  0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xE0, 0x00, 0xFE, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xC0, 0x00, 0xFE, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x1F, 0xC0, 0x00, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x1F, 0xC0, 0x00, 0x7F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F,
  0xC0, 0x00, 0x7F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xC0, 0x00,
  0x7F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x3F, 0x80,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x3F, 0x80, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x3F, 0xC0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x7F, 0x00, 0x00, 0x1F, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F,
  0x00, 0x00, 0x1F, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFE, 0x00, 0x00,
  0x0F, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFE, 0x00, 0x00, 0x0F, 0xF0,
  0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x07, 0xF8, 0x00, 0x00,
  0x00, 0x00, 0x03, 0xFC, 0x00, 0x00, 0x07, 0xFC, 0x00, 0x00, 0x00, 0x00,
  0x07, 0xF8, 0x00, 0x00, 0x03, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xF8,
  0x00, 0x00, 0x01, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xF0, 0x00, 0x00,
  0x00, 0xFF, 0x80, 0x00, 0x00, 0x00, 0x3F, 0xE0, 0x00, 0x00, 0x00, 0xFF,
  0xE0, 0x00, 0x00, 0x00, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0x7F, 0xF0, 0x00,
  0x00, 0x01, 0xFF, 0xF8, 0x00, 0x00, 0x00, 0x3F, 0xFC, 0x00, 0x00, 0x07,
  0xFF, 0xFC, 0x00, 0x00, 0x00, 0x1F, 0xFF, 0x80, 0x00, 0x3F, 0xFF, 0xFE,
  0x00, 0x00, 0x00, 0x07, 0xFF, 0xF0, 0x03, 0xFF, 0xFD, 0xFF, 0x00, 0x00,
  0x00, 0x03, 0xFF, 0xFF, 0xFF, 0xFF, 0xF8, 0xFF, 0x80, 0x00, 0x00, 0x01,
  0xFF, 0xFF, 0xFF, 0xFF, 0xE0, 0x7F, 0xC0, 0x00, 0x00, 0x00, 0x7F, 0xFF,
  0xFF, 0xFF, 0x80, 0x3F, 0xE0, 0x00, 0x00, 0x00, 0x1F, 0xFF, 0xFF, 0xFE,
  0x00, 0x1F, 0xF0, 0x00, 0x00, 0x00, 0x07, 0xFF, 0xFF, 0xF8, 0x00, 0x0F,
  0xF8, 0x00, 0x00, 0x00, 0x00, 0x7F, 0xFF, 0xC0, 0x00, 0x07, 0xFC, 0x00,
  0x00, 0x00, 0x00, 0x03, 0xF8, 0x00, 0x00, 0x03, 0xFE, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0xFF, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x7F, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x3F, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xF0,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xF8, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xFC, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x03, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x01, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1C,
};
#define ICON_BUSCAR_80X80_W 80
#define ICON_BUSCAR_80X80_H 80

// sd - tarjeta-sd.png 80x80
const unsigned char icon_sd_80x80[] PROGMEM = {
  0x00, 0x00, 0x00, 0x03, 0xFF, 0xFF, 0xFF, 0xFE, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x0F, 0xFF, 0xFF, 0xFF, 0xFF, 0x80, 0x00, 0x00, 0x00, 0x00, 0x3F,
  0xFF, 0xFF, 0xFF, 0xFF, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x7F, 0xFF, 0xFF,
  0xFF, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xF0, 0x00, 0x00, 0x00, 0x01, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF8, 0x00,
  0x00, 0x00, 0x03, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF8, 0x00, 0x00, 0x00,
  0x07, 0xFE, 0x00, 0x00, 0x00, 0x03, 0xFC, 0x00, 0x00, 0x00, 0x0F, 0xFC,
  0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x00, 0x1F, 0xF8, 0x00, 0x00,
  0x00, 0x01, 0xFC, 0x00, 0x00, 0x00, 0x3F, 0xF0, 0x00, 0x00, 0x00, 0x01,
  0xFC, 0x00, 0x00, 0x00, 0x7F, 0xE0, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00,
  0x00, 0x00, 0xFF, 0xC0, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x01,
  0xFF, 0x80, 0x70, 0xFC, 0x3F, 0x01, 0xFC, 0x00, 0x00, 0x03, 0xFF, 0x00,
  0xF8, 0xFE, 0x3F, 0x81, 0xFC, 0x00, 0x00, 0x07, 0xFE, 0x01, 0xF8, 0xFE,
  0x3F, 0x81, 0xFC, 0x00, 0x00, 0x0F, 0xFC, 0x03, 0xF8, 0xFE, 0x3F, 0x81,
  0xFC, 0x00, 0x00, 0x0F, 0xF8, 0x03, 0xF8, 0xFE, 0x3F, 0x81, 0xFC, 0x00,
  0x00, 0x1F, 0xF0, 0x03, 0xF8, 0xFE, 0x3F, 0x81, 0xFC, 0x00, 0x00, 0x1F,
  0xE0, 0x03, 0xF8, 0xFE, 0x3F, 0x81, 0xFC, 0x00, 0x00, 0x1F, 0xC0, 0x03,
  0xF8, 0xFE, 0x3F, 0x81, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x03, 0xF8, 0xFE,
  0x3F, 0x81, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x03, 0xF8, 0xFE, 0x3F, 0x81,
  0xFC, 0x00, 0x00, 0x3F, 0x80, 0x03, 0xF8, 0xFE, 0x3F, 0x81, 0xFC, 0x00,
  0x00, 0x3F, 0x80, 0x03, 0xF8, 0xFE, 0x3F, 0x81, 0xFC, 0x00, 0x00, 0x3F,
  0x80, 0x03, 0xF8, 0xFE, 0x3F, 0x81, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x03,
  0xF0, 0xFC, 0x3F, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00,
  0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01,
  0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00,
  0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F,
  0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00,
  0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00,
  0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01,
  0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00,
  0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F,
  0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00,
  0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00,
  0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01,
  0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00,
  0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F,
  0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00,
  0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00,
  0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01,
  0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00,
  0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F,
  0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00,
  0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00,
  0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01,
  0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00,
  0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F,
  0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00,
  0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00,
  0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01,
  0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00,
  0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F,
  0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00,
  0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00,
  0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01,
  0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00,
  0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F,
  0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00,
  0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00,
  0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01,
  0xFC, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00,
  0x00, 0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFC, 0x00, 0x00, 0x3F,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFC, 0x00, 0x00, 0x3F, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFC, 0x00, 0x00, 0x3F, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFC, 0x00, 0x00, 0x3F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFC, 0x00, 0x00, 0x3F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFC, 0x00,
  0x00, 0x3F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFC, 0x00, 0x00, 0x3F,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFC, 0x00,
};
#define ICON_SD_80X80_W 80
#define ICON_SD_80X80_H 80

// config - ajustes.png 80x80
const unsigned char icon_config_80x80[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x07, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x1F, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x7F, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFF, 0xFF, 0x80, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x01, 0xFF, 0xFF, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x03, 0xFC, 0x3F, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03,
  0xF8, 0x1F, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xF8, 0x1F,
  0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xF8, 0x1F, 0xC0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xF8, 0x1F, 0xC0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x0F, 0xF8, 0x1F, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x3F, 0xF8, 0x1F, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF,
  0xF8, 0x1F, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x1F, 0x81, 0xFF, 0xF0, 0x0F,
  0xFF, 0x81, 0xF8, 0x00, 0x00, 0x7F, 0xE7, 0xFF, 0xF0, 0x0F, 0xFF, 0xE7,
  0xFE, 0x00, 0x01, 0xFF, 0xFF, 0xFF, 0xC0, 0x03, 0xFF, 0xFF, 0xFF, 0x80,
  0x03, 0xFF, 0xFF, 0xFE, 0x00, 0x00, 0x7F, 0xFF, 0xFF, 0xC0, 0x03, 0xFF,
  0xFF, 0xF8, 0x00, 0x00, 0x1F, 0xFF, 0xFF, 0xC0, 0x07, 0xFF, 0xFF, 0xE0,
  0x00, 0x00, 0x07, 0xFF, 0xFF, 0xE0, 0x07, 0xFF, 0xFF, 0xC0, 0x00, 0x00,
  0x03, 0xFF, 0xFF, 0xE0, 0x0F, 0xF0, 0xFF, 0x80, 0x00, 0x00, 0x01, 0xFF,
  0x0F, 0xF0, 0x0F, 0xE0, 0x3F, 0x00, 0x00, 0x00, 0x00, 0xFC, 0x07, 0xF0,
  0x0F, 0xE0, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x30, 0x07, 0xF0, 0x0F, 0xE0,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xF0, 0x0F, 0xE0, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x07, 0xF0, 0x0F, 0xF0, 0x00, 0x00, 0x1F, 0xF8,
  0x00, 0x00, 0x0F, 0xF0, 0x07, 0xF8, 0x00, 0x00, 0x7F, 0xFE, 0x00, 0x00,
  0x1F, 0xE0, 0x07, 0xFE, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0x7F, 0xE0,
  0x03, 0xFF, 0x80, 0x01, 0xFF, 0xFF, 0x80, 0x01, 0xFF, 0xC0, 0x03, 0xFF,
  0x80, 0x03, 0xFF, 0xFF, 0xC0, 0x01, 0xFF, 0xC0, 0x01, 0xFF, 0xC0, 0x07,
  0xFF, 0xFF, 0xE0, 0x03, 0xFF, 0x80, 0x00, 0x7F, 0xC0, 0x0F, 0xFE, 0x7F,
  0xF0, 0x03, 0xFE, 0x00, 0x00, 0x3F, 0x80, 0x0F, 0xF0, 0x0F, 0xF0, 0x01,
  0xFC, 0x00, 0x00, 0x3F, 0x80, 0x1F, 0xE0, 0x07, 0xF8, 0x01, 0xFC, 0x00,
  0x00, 0x3F, 0x80, 0x1F, 0xC0, 0x03, 0xF8, 0x01, 0xFC, 0x00, 0x00, 0x3F,
  0x80, 0x1F, 0xC0, 0x03, 0xF8, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x1F,
  0xC0, 0x03, 0xF8, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x1F, 0x80, 0x01,
  0xF8, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x1F, 0x80, 0x01, 0xF8, 0x01,
  0xFC, 0x00, 0x00, 0x3F, 0x80, 0x1F, 0xC0, 0x03, 0xF8, 0x01, 0xFC, 0x00,
  0x00, 0x3F, 0x80, 0x1F, 0xC0, 0x03, 0xF8, 0x01, 0xFC, 0x00, 0x00, 0x3F,
  0x80, 0x1F, 0xC0, 0x03, 0xF8, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x1F,
  0xE0, 0x07, 0xF8, 0x01, 0xFC, 0x00, 0x00, 0x3F, 0x80, 0x0F, 0xF0, 0x0F,
  0xF0, 0x01, 0xFC, 0x00, 0x00, 0x7F, 0xC0, 0x0F, 0xFE, 0x7F, 0xF0, 0x03,
  0xFE, 0x00, 0x01, 0xFF, 0xC0, 0x07, 0xFF, 0xFF, 0xE0, 0x03, 0xFF, 0x80,
  0x03, 0xFF, 0x80, 0x03, 0xFF, 0xFF, 0xC0, 0x01, 0xFF, 0xC0, 0x03, 0xFF,
  0x80, 0x01, 0xFF, 0xFF, 0x80, 0x01, 0xFF, 0xC0, 0x07, 0xFE, 0x00, 0x00,
  0xFF, 0xFF, 0x00, 0x00, 0x7F, 0xE0, 0x07, 0xF8, 0x00, 0x00, 0x7F, 0xFE,
  0x00, 0x00, 0x1F, 0xE0, 0x0F, 0xF0, 0x00, 0x00, 0x1F, 0xF8, 0x00, 0x00,
  0x0F, 0xF0, 0x0F, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xF0,
  0x0F, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xF0, 0x0F, 0xE0,
  0x0C, 0x00, 0x00, 0x00, 0x00, 0x30, 0x07, 0xF0, 0x0F, 0xE0, 0x3F, 0x00,
  0x00, 0x00, 0x00, 0xFC, 0x07, 0xF0, 0x0F, 0xF0, 0xFF, 0x80, 0x00, 0x00,
  0x01, 0xFF, 0x0F, 0xF0, 0x07, 0xFF, 0xFF, 0xC0, 0x00, 0x00, 0x03, 0xFF,
  0xFF, 0xE0, 0x07, 0xFF, 0xFF, 0xE0, 0x00, 0x00, 0x07, 0xFF, 0xFF, 0xE0,
  0x03, 0xFF, 0xFF, 0xF8, 0x00, 0x00, 0x1F, 0xFF, 0xFF, 0xC0, 0x03, 0xFF,
  0xFF, 0xFE, 0x00, 0x00, 0x7F, 0xFF, 0xFF, 0xC0, 0x01, 0xFF, 0xFF, 0xFF,
  0xC0, 0x03, 0xFF, 0xFF, 0xFF, 0x80, 0x00, 0x7F, 0xE7, 0xFF, 0xF0, 0x0F,
  0xFF, 0xE7, 0xFE, 0x00, 0x00, 0x1F, 0x81, 0xFF, 0xF0, 0x0F, 0xFF, 0x81,
  0xF8, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xF8, 0x1F, 0xFF, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3F, 0xF8, 0x1F, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x0F, 0xF8, 0x1F, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03,
  0xF8, 0x1F, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xF8, 0x1F,
  0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xF8, 0x1F, 0xC0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xF8, 0x1F, 0xC0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x03, 0xFC, 0x3F, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x01, 0xFF, 0xFF, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,
  0xFF, 0xFF, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0xFE, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x1F, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x07, 0xE0, 0x00, 0x00, 0x00, 0x00,
};
#define ICON_CONFIG_80X80_W 80
#define ICON_CONFIG_80X80_H 80




// === LOGO READER+ 2x2cm ~150x150 ===
// Logo Reader+ 150x150 ~2x2cm @133dpi
#define LOGO_READER_W 150
#define LOGO_READER_H 150
const unsigned char logo_reader_150x150[] PROGMEM = {
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x03, 0xff, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3f,
 0xfd, 0xff, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xff, 0xff, 0xf0,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf8, 0x00, 0x00, 0xfc, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x7f, 0xff, 0xff, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0xc0, 0x00, 0x00, 0x0f, 0x80, 0x00, 0x00, 0x00, 0x03, 0xff, 0xff,
 0xff, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x00, 0x00, 0x01,
 0xe0, 0x00, 0x00, 0x00, 0x0f, 0xff, 0xff, 0xff, 0xfc, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x78, 0x00, 0x00, 0x00, 0x3f,
 0xff, 0xff, 0xff, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x80, 0x00,
 0x00, 0x00, 0x1e, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xef, 0xfe, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x01, 0x80, 0x00, 0x03, 0x00, 0x07, 0x00, 0x00,
 0x03, 0xff, 0xff, 0xff, 0xe7, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,
 0x00, 0x00, 0x03, 0x00, 0x01, 0xc0, 0x00, 0x07, 0xff, 0xff, 0xff, 0xc7,
 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x08, 0x03, 0x00, 0x00,
 0xe0, 0x00, 0x1f, 0xfe, 0x7f, 0xff, 0x01, 0xff, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x3b, 0x00, 0x08, 0x02, 0x00, 0x00, 0x70, 0x00, 0x3f, 0xff, 0x7f,
 0xff, 0x81, 0xff, 0x70, 0x00, 0x00, 0x00, 0x00, 0x73, 0x00, 0x0c, 0x02,
 0x00, 0xc0, 0x18, 0x00, 0x7f, 0xff, 0xff, 0xff, 0xe7, 0xff, 0x38, 0x00,
 0x00, 0x00, 0x00, 0x72, 0x00, 0x04, 0x02, 0x01, 0x80, 0x0c, 0x00, 0xff,
 0xff, 0xff, 0xff, 0xe7, 0xff, 0x38, 0x00, 0x00, 0x00, 0x00, 0x76, 0x00,
 0x02, 0x02, 0x01, 0x00, 0x07, 0x01, 0xff, 0xff, 0xff, 0xff, 0xef, 0xff,
 0xb8, 0x00, 0x00, 0x00, 0x00, 0xe6, 0x00, 0x03, 0x02, 0x03, 0x00, 0x03,
 0x03, 0xff, 0xff, 0xff, 0xbf, 0xff, 0xff, 0x9c, 0x00, 0x00, 0x00, 0x00,
 0xe6, 0x00, 0x01, 0x00, 0x06, 0x00, 0x01, 0x87, 0xff, 0xff, 0xfe, 0x3f,
 0xff, 0xff, 0x9c, 0x00, 0x00, 0x00, 0x00, 0xec, 0x04, 0x00, 0x0e, 0x04,
 0x00, 0x00, 0xcf, 0xff, 0xff, 0xf8, 0x7f, 0xff, 0xff, 0x9c, 0x00, 0x00,
 0x00, 0x00, 0xec, 0x06, 0x00, 0x7f, 0xc0, 0x00, 0x00, 0x4f, 0xfc, 0xff,
 0xe0, 0xff, 0xff, 0xff, 0xdc, 0x00, 0x00, 0x00, 0x01, 0xcc, 0x01, 0x81,
 0xff, 0xf0, 0x00, 0x00, 0x4f, 0xfc, 0xff, 0xc1, 0xff, 0xff, 0xff, 0xce,
 0x00, 0x00, 0x00, 0x01, 0xc8, 0x00, 0xe3, 0xff, 0xf8, 0x07, 0x00, 0x4f,
 0xf0, 0x3f, 0x81, 0xff, 0xff, 0x7f, 0xce, 0x00, 0x00, 0x00, 0x01, 0xd8,
 0x00, 0x07, 0xff, 0xfc, 0x1c, 0x00, 0x4f, 0xf8, 0xff, 0x03, 0xff, 0xff,
 0xff, 0xee, 0x00, 0x00, 0x00, 0x03, 0x98, 0x00, 0x0f, 0xff, 0xfe, 0x70,
 0x00, 0x4f, 0xfc, 0xfe, 0x03, 0xff, 0xff, 0xff, 0xe7, 0x00, 0x00, 0x00,
 0x03, 0x98, 0x00, 0x1f, 0xff, 0xff, 0x00, 0x00, 0x4f, 0xff, 0xfe, 0x07,
 0xff, 0xff, 0xff, 0xe7, 0x00, 0x00, 0x00, 0x03, 0xb0, 0x00, 0x1f, 0xff,
 0xff, 0x00, 0x00, 0x4f, 0xff, 0xfc, 0x07, 0xff, 0xff, 0xff, 0xe7, 0x00,
 0x00, 0x00, 0x07, 0x30, 0x00, 0x00, 0x1f, 0xff, 0x00, 0x00, 0x4f, 0xff,
 0xfc, 0x07, 0xff, 0x7f, 0xff, 0xf3, 0x80, 0x00, 0x00, 0x07, 0x30, 0x00,
 0x07, 0x07, 0xff, 0x80, 0x00, 0x4f, 0xff, 0xfc, 0x07, 0xfe, 0x3f, 0xff,
 0xf3, 0x80, 0x00, 0x00, 0x07, 0x20, 0x1e, 0x3f, 0xe3, 0xff, 0x80, 0x00,
 0x4f, 0xff, 0xf8, 0x07, 0xfe, 0x3f, 0xff, 0xf3, 0x80, 0x00, 0x00, 0x07,
 0x60, 0x3c, 0x7f, 0xf9, 0xff, 0x80, 0x00, 0x4f, 0xff, 0xf8, 0x07, 0xff,
 0xff, 0xff, 0xfb, 0xc0, 0x00, 0x00, 0x0e, 0x60, 0x01, 0xff, 0xfc, 0xff,
 0x9f, 0x80, 0x4f, 0xff, 0xf8, 0x07, 0xff, 0xff, 0xf7, 0xf9, 0xc0, 0x00,
 0x00, 0x0e, 0x40, 0x01, 0xff, 0xfc, 0xff, 0x81, 0xc0, 0x4f, 0xff, 0xf8,
 0x07, 0xff, 0xff, 0xe7, 0xf9, 0xc0, 0x00, 0x00, 0x0e, 0xc0, 0x03, 0xff,
 0xfe, 0x03, 0x00, 0x00, 0x4f, 0xcf, 0xf8, 0x07, 0xff, 0xff, 0x81, 0xf9,
 0xc0, 0x00, 0x00, 0x1c, 0xc0, 0x07, 0xff, 0xff, 0x00, 0x00, 0x00, 0x4f,
 0xcf, 0xf8, 0x03, 0xff, 0xff, 0xc3, 0xfc, 0xe0, 0x00, 0x00, 0x1c, 0xc0,
 0x37, 0xff, 0xff, 0xfc, 0x00, 0x00, 0x4f, 0xff, 0xf8, 0x03, 0xff, 0xff,
 0xe7, 0xfc, 0xe0, 0x00, 0x00, 0x1c, 0x80, 0xff, 0xff, 0xff, 0xff, 0x00,
 0x00, 0x4f, 0xff, 0xf8, 0x01, 0xff, 0xff, 0xf7, 0xfc, 0xe0, 0x00, 0x00,
 0x39, 0x83, 0xff, 0xff, 0xff, 0xff, 0x80, 0x00, 0x4f, 0xff, 0xf8, 0x01,
 0xff, 0xff, 0xff, 0xfc, 0x70, 0x00, 0x00, 0x39, 0x83, 0xff, 0xff, 0xff,
 0xff, 0xc0, 0x00, 0x4f, 0xff, 0xfc, 0x00, 0xff, 0xff, 0xff, 0xfe, 0x70,
 0x00, 0x00, 0x39, 0x87, 0xff, 0xff, 0xff, 0xff, 0xc0, 0x00, 0x4f, 0xff,
 0xfc, 0x00, 0x7f, 0xff, 0xff, 0xfe, 0x70, 0x00, 0x00, 0x7b, 0x07, 0xff,
 0xff, 0xff, 0xff, 0xe0, 0x00, 0x4f, 0xff, 0xfe, 0x00, 0x3f, 0xff, 0xff,
 0xfe, 0x78, 0x00, 0x00, 0x73, 0x0f, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00,
 0x4f, 0xff, 0xfe, 0x00, 0x1f, 0xff, 0xff, 0xff, 0x38, 0x00, 0x00, 0x73,
 0x0f, 0xff, 0xff, 0xff, 0xff, 0xff, 0x80, 0x4f, 0xff, 0xff, 0x00, 0x03,
 0xf7, 0xff, 0xff, 0x38, 0x00, 0x00, 0x72, 0x07, 0xff, 0xff, 0xff, 0xff,
 0xff, 0xc0, 0x4f, 0xff, 0xff, 0x80, 0x00, 0x07, 0xff, 0xff, 0x38, 0x00,
 0x00, 0xe6, 0x07, 0xff, 0xff, 0xff, 0xff, 0xff, 0xc0, 0x4f, 0xfe, 0xff,
 0xc0, 0x00, 0x1f, 0xff, 0xff, 0x9c, 0x00, 0x00, 0xe6, 0x07, 0xff, 0xff,
 0xff, 0xff, 0xff, 0xc0, 0x4f, 0xfc, 0xff, 0xf0, 0x00, 0x3f, 0xff, 0xff,
 0x9c, 0x00, 0x00, 0xe4, 0x03, 0xff, 0xff, 0xff, 0xff, 0xff, 0xe0, 0x4f,
 0xfc, 0x7f, 0xfc, 0x00, 0xff, 0xdf, 0xe7, 0x9c, 0x00, 0x01, 0xcc, 0x01,
 0xff, 0xff, 0xff, 0xff, 0xff, 0xc0, 0x4f, 0xf0, 0x3f, 0xff, 0xff, 0xff,
 0x8f, 0xe7, 0xce, 0x00, 0x01, 0xcc, 0x00, 0x00, 0x07, 0xff, 0xff, 0xff,
 0xc0, 0x4f, 0xfc, 0xff, 0xff, 0xff, 0xff, 0xdf, 0xff, 0xce, 0x00, 0x01,
 0xcc, 0x00, 0x00, 0x00, 0x01, 0xff, 0xff, 0xc0, 0x4f, 0xfc, 0xff, 0xff,
 0xff, 0xff, 0xff, 0xff, 0xce, 0x00, 0x03, 0xd8, 0x00, 0x00, 0x00, 0x00,
 0x07, 0xff, 0x80, 0x4f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xcf,
 0x00, 0x03, 0x98, 0x0f, 0xf8, 0x00, 0x00, 0x00, 0x7e, 0x00, 0x4f, 0xff,
 0xff, 0xcf, 0xff, 0xff, 0xff, 0xff, 0xe7, 0x00, 0x03, 0x99, 0xff, 0xff,
 0xfc, 0x00, 0x00, 0x00, 0x00, 0x4f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
 0xff, 0xe7, 0x00, 0x03, 0x9f, 0x80, 0x00, 0x7f, 0xe0, 0x00, 0x00, 0x00,
 0x4f, 0xff, 0xff, 0xff, 0xff, 0xe0, 0x00, 0x00, 0x67, 0x00, 0x07, 0x38,
 0x00, 0x00, 0x00, 0xfe, 0x00, 0x00, 0x00, 0x4f, 0xff, 0xff, 0xff, 0xfc,
 0x00, 0x00, 0x00, 0x03, 0x80, 0x07, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xc0,
 0x00, 0x00, 0x4f, 0xff, 0xff, 0xff, 0x80, 0x00, 0x00, 0x00, 0x03, 0x80,
 0x07, 0x00, 0xff, 0xff, 0xc0, 0x00, 0xf8, 0x00, 0x00, 0x4f, 0x3f, 0xff,
 0xfc, 0x00, 0x0f, 0xff, 0xfc, 0x03, 0x80, 0x0e, 0x3f, 0xff, 0xff, 0xff,
 0x80, 0x1e, 0x00, 0x00, 0x4f, 0x3f, 0xff, 0xe0, 0x03, 0xff, 0xff, 0xff,
 0xf3, 0xc0, 0x0f, 0xff, 0xff, 0xff, 0xff, 0xf8, 0x03, 0xc0, 0x00, 0x4f,
 0xff, 0xff, 0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xc0, 0x0f, 0xff, 0xf0,
 0x00, 0x0f, 0xff, 0x80, 0xe0, 0x00, 0x4f, 0xff, 0xfc, 0x03, 0xff, 0xc0,
 0x00, 0x3f, 0xff, 0xe0, 0x1f, 0xe0, 0x00, 0x00, 0x00, 0x0f, 0xf0, 0x38,
 0x00, 0x4f, 0xff, 0xf0, 0x1f, 0xc0, 0x00, 0x00, 0x00, 0x1f, 0xe0, 0x1c,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x7c, 0x0e, 0x00, 0x4f, 0xff, 0xc0, 0xf8,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 0x00, 0x00, 0xff, 0xff, 0xff, 0x80,
 0x07, 0x83, 0x00, 0x4f, 0xff, 0x03, 0xc0, 0x07, 0xff, 0xff, 0xfc, 0x00,
 0x00, 0x00, 0x1f, 0xff, 0xff, 0xff, 0xff, 0x00, 0xe1, 0xc0, 0x4f, 0xfc,
 0x1e, 0x03, 0xff, 0xff, 0xff, 0xff, 0xe0, 0x00, 0x00, 0x3f, 0xff, 0xff,
 0xff, 0xff, 0xf0, 0x38, 0x60, 0x4f, 0xf8, 0x70, 0x3f, 0xff, 0xff, 0xff,
 0xff, 0xf0, 0x00, 0x00, 0x7f, 0xff, 0x80, 0x00, 0x00, 0xfe, 0x0c, 0x30,
 0x4f, 0xe0, 0xc1, 0xfc, 0x00, 0x00, 0x07, 0xff, 0xf8, 0x00, 0x00, 0x7f,
 0xe0, 0x00, 0x00, 0x00, 0x07, 0xc3, 0x18, 0x4f, 0xc3, 0x0f, 0x80, 0x00,
 0x00, 0x00, 0x1f, 0xf8, 0x00, 0x00, 0xfe, 0x00, 0x0f, 0xff, 0xff, 0xc0,
 0x78, 0x8c, 0x4f, 0x84, 0x78, 0x0f, 0xff, 0xff, 0xc0, 0x01, 0xfc, 0x00,
 0x00, 0xe0, 0x07, 0xff, 0xff, 0xff, 0xff, 0x0e, 0x06, 0x4f, 0x01, 0xc3,
 0xff, 0xff, 0xff, 0xff, 0x80, 0x0c, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff,
 0xff, 0xff, 0xe1, 0x02, 0x4e, 0x02, 0x1f, 0xff, 0xff, 0xff, 0xff, 0xfc,
 0x00, 0x00, 0x00, 0x1f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfc, 0x01, 0x4c,
 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xe0, 0x00, 0x01, 0xff, 0xff,
 0xff, 0xff, 0xff, 0xff, 0xff, 0x80, 0xc8, 0x07, 0xff, 0xff, 0xff, 0xff,
 0xff, 0xff, 0xfe, 0x00, 0x03, 0xff, 0xff, 0xf8, 0x00, 0x00, 0x03, 0xff,
 0xe0, 0x48, 0x1f, 0xff, 0x00, 0x00, 0x00, 0x3f, 0xff, 0xff, 0x80, 0x07,
 0xff, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xf8, 0x00, 0x7f, 0xc0, 0x00,
 0x00, 0x00, 0x00, 0xff, 0xff, 0x80, 0x0f, 0xff, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0xfc, 0x00, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xff,
 0xc0, 0x0f, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1e, 0x01, 0xe0,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1f, 0xc0, 0x1e, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x0f, 0x87, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0f,
 0xff, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xff, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xf8, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0xff, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xe0, 0x1e, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0xe0, 0x0f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xe0,
 0x07, 0x01, 0xc0, 0x03, 0xc0, 0x01, 0xc7, 0x01, 0xc0, 0x00, 0x80, 0xc0,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xe0, 0x07, 0x07, 0xf8, 0x0f, 0xf7,
 0x07, 0xf7, 0x07, 0xf8, 0x37, 0x80, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0xe0, 0x07, 0x0f, 0xfc, 0x1f, 0xff, 0x1f, 0xff, 0x0f, 0xfc, 0x3f,
 0x80, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xe0, 0x07, 0x1e, 0x1e,
 0x3e, 0x3f, 0x1e, 0x1f, 0x1e, 0x1e, 0x3e, 0x00, 0xc0, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0xe0, 0x0e, 0x3c, 0x0e, 0x38, 0x0f, 0x38, 0x0f, 0x3c,
 0x0e, 0x38, 0x01, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xfe,
 0x38, 0x07, 0x78, 0x0f, 0x38, 0x07, 0x38, 0x07, 0x38, 0x3f, 0xff, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xfc, 0x3b, 0xcf, 0x70, 0x07, 0x30,
 0x07, 0x3b, 0xff, 0x38, 0x3f, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0xff, 0xf0, 0x7f, 0xff, 0x70, 0x07, 0x70, 0x07, 0x3f, 0xff, 0x30, 0x01,
 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xe0, 0xf0, 0x7f, 0xff, 0x70,
 0x07, 0x70, 0x07, 0x3f, 0xff, 0x30, 0x00, 0xc0, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0xe0, 0x78, 0x38, 0x00, 0x78, 0x07, 0x38, 0x07, 0x38, 0x00,
 0x30, 0x00, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xe0, 0x3c, 0x38,
 0x0e, 0x38, 0x0f, 0x38, 0x0f, 0x38, 0x0e, 0x30, 0x00, 0xc0, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0xe0, 0x1c, 0x1c, 0x1e, 0x3c, 0x1f, 0x1e, 0x1f,
 0x1c, 0x1e, 0x30, 0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xe0,
 0x0e, 0x1f, 0xfc, 0x1f, 0xff, 0x1f, 0xff, 0x1f, 0xfc, 0x30, 0x00, 0xc0,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xe0, 0x0f, 0x0f, 0xf8, 0x0f, 0xf7,
 0x0f, 0xf7, 0x0f, 0xf8, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0xc0, 0x07, 0x03, 0xe0, 0x03, 0xc7, 0x03, 0xe3, 0x03, 0xe0, 0x30,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x78, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xff, 0xff,
 0xff, 0xff, 0xc0, 0xfe, 0x0f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x01, 0xff, 0xff, 0xff, 0xff, 0xc0, 0xfc, 0x0f,
 0xff, 0xff, 0xff, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};


void dibujarLogoEspera(int y); // forward

#include "driver/rtc_io.h"
#include <esp_wifi.h>
#include <Update.h>
#include "esp_ota_ops.h"
#include "esp_app_desc.h"
#include "esp_partition.h"

#define VERSION_FIRMWARE "1.0.0"
#define INTERVALO_OTA_DIAS 7
#define TIEMPO_PULSACION_OTA_MS 2000
#define OTA_REFRESH_CADA_PCT 1
#define OTA_BUFFER_BYTES 8192
const char* OTA_VERSION_URL = "https://estebangel-crypto.github.io/sticky-weather/version.json";

const uint64_t TIEMPO_DESPTERTA_MIN = 3; // legacy, no usado en V1.0.6
const uint64_t INTERVALO_DATOS_MIN = 120;
const uint64_t INTERVALO_MIN = 120;
const uint64_t TIEMPO_BASE_SEG = 40; // ventana corta si no hay interaccion
const uint64_t TIEMPO_EXT_SEG = 180; // ventana larga si hay toque/boton
#define HORA_NOCHE_INI 23
#define HORA_NOCHE_FIN 7
#define SIMULAR_BATERIA -1
#define UMBRAL_BATERIA_BAJA 10
#define UMBRAL_BATERIA_RECUPERA 15
const uint64_t INTERVALO_BATERIA_BAJA_MIN = 60;
const uint64_t TIEMPO_PULSACION_LARGA_MS = 1500;
const char* AP_NOMBRE = "Sticky-Tiempo";
const unsigned long TIEMPO_PORTAL_MS = 15UL * 60UL * 1000UL;
#define PRELIMPIAR true
#define PIN_BTN_AI 5 // CENTRO fisico (antes 4)
#define PIN_BTN_UP 4 // ARRIBA fisico - el que despierta (antes 5)
#define PIN_BTN_DOWN 6 // ABAJO fisico menu
#define USAR_SHT40 true
#define Serial Serial0
#define DEBUG_SERIAL Serial0

#define PIN_PWR_HOLD 45
#define PIN_PWR_LOCK 46
#define PIN_EPD_PWR 47
#define PIN_TOUCH_PWR 42
#define PIN_TOUCH_SDA 3
#define PIN_TOUCH_SCL 2
#define PIN_TOUCH_RST 41
#define PIN_TOUCH_INT 21
#define PIN_SDA 1
#define PIN_SCL 0

// SD Card - reTerminal Sticky: CS=8 MISO=12 SCK=13 MOSI=14 (comparte SCK/MOSI con EPD)
#define PIN_SD_CS   8
#define PIN_SD_MISO 12
#define PIN_SD_SCK  13
#define PIN_SD_MOSI 14


void stickyPowerLatch(){
  pinMode(PIN_PWR_HOLD, OUTPUT);
  pinMode(PIN_PWR_LOCK, OUTPUT);
  digitalWrite(PIN_PWR_HOLD, HIGH); delay(5);
  digitalWrite(PIN_PWR_LOCK, HIGH); delay(5);
  digitalWrite(PIN_PWR_LOCK, LOW); delay(5);
  digitalWrite(PIN_PWR_LOCK, HIGH); delay(5);
  pinMode(PIN_EPD_PWR, OUTPUT); digitalWrite(PIN_EPD_PWR, HIGH);
  pinMode(PIN_TOUCH_PWR, OUTPUT); digitalWrite(PIN_TOUCH_PWR, HIGH);
}

Seeed_GFX display(Seeed_Product::reTerminal_Sticky);

// ---- Refrescos de pantalla: TOTAL (parpadea, deja la imagen limpia) o PARCIAL (rapido, sin parpadeo, deja algo de sombra) ----
// Por defecto todo es total. Quien quiera un refresco parcial pone refPeso antes de dibujar:
//   1 = cambio pequeño (marcar una casilla, desplazar la lista)   3 = cambio de pantalla dentro de una misma seccion
// El peso se suma; al llegar a refLimite (configurable en la web) el siguiente refresco sale total y el contador vuelve a cero.
int refPeso=0, refPesoSig=3, refAcum=0, refLimite=10;
void refrescar(){
  int w=refPeso; refPeso=0;
  if(w>0 && refAcum+w<refLimite){ display.updatePartial(0,0,800,480); refAcum+=w; }
  else { display.update(); refAcum=0; }
}
void refCargar(){ Preferences pr; if(pr.begin("tiempo",true)){ int n=pr.getInt("ref_n",10); pr.end(); if(n>=1 && n<=40) refLimite=n; } }
#define NEGRO TFT_BLACK
#define BLANCO TFT_WHITE

// Definicion real del logo (usa display ya declarado) - ~2x2cm
void dibujarLogoEspera(int y){
  int x = (800 - LOGO_READER_W)/2;
  display.drawBitmap(x, y, logo_reader_150x150, LOGO_READER_W, LOGO_READER_H, NEGRO);
}

enum WeatherIcon { WICON_SOL=0, WICON_POCO_NUBLADO=1, WICON_NUBLADO=2, WICON_LLUVIA=3, WICON_NIEVE=4, WICON_TORMENTA=5, WICON_NIEBLA=6 };

struct Config { String ssid; String pass; String ciudad; float lat=NAN; float lon=NAN; int lang=0; int uni=0; int fmt=0; int semana=1; bool valida=false; } cfg;   // semana: 0=domingo, 1=lunes
Preferences prefs;
TwoWire &sensorWire = Wire1;
bool sdIniciada = false;

TwoWire I2C_SENS = Wire1;

// ---------- TACTIL GT911 del astro V9 ----------
#define TOUCH_SWAP  1
#define TOUCH_INV_X 1
#define TOUCH_INV_Y 1
uint8_t touchAddr = 0x5D;
bool gtLeer(uint16_t reg, uint8_t* buf, uint8_t n){
  Wire.beginTransmission(touchAddr); Wire.write(reg>>8); Wire.write(reg&0xFF);
  if(Wire.endTransmission(true)!=0) return false;
  if(Wire.requestFrom((int)touchAddr,(int)n)!=n) return false;
  for(uint8_t i=0;i<n;i++) buf[i]=Wire.read();
  return true;
}
void gtEscribir(uint16_t reg, uint8_t v){
  Wire.beginTransmission(touchAddr); Wire.write(reg>>8); Wire.write(reg&0xFF); Wire.write(v); Wire.endTransmission(true);
}
void gtReset(bool addr14){
  pinMode(PIN_TOUCH_INT,OUTPUT); pinMode(PIN_TOUCH_RST,OUTPUT);
  digitalWrite(PIN_TOUCH_INT,LOW); digitalWrite(PIN_TOUCH_RST,LOW); delay(10);
  digitalWrite(PIN_TOUCH_INT, addr14?HIGH:LOW); delay(1);
  digitalWrite(PIN_TOUCH_RST,HIGH); delay(5);
  digitalWrite(PIN_TOUCH_INT,LOW); delay(50);
  pinMode(PIN_TOUCH_INT,INPUT);
}
void tactilInit(){
  Wire.begin(PIN_TOUCH_SDA, PIN_TOUCH_SCL); Wire.setClock(100000);
  gtReset(false); Wire.beginTransmission(0x5D);
  if(Wire.endTransmission()==0) touchAddr=0x5D; else { gtReset(true); touchAddr=0x14; }
  Serial.printf("GT911 en 0x%02X\n", touchAddr);
}
void mapearToque(int rx,int ry,int &sx,int &sy){
#if TOUCH_SWAP
  sx=ry; sy=rx; const int W=800,H=480;
#else
  sx=rx; sy=ry; const int W=480,H=800;
#endif
#if TOUCH_INV_X
  sx=W-1-sx;
#endif
#if TOUCH_INV_Y
  sy=H-1-sy;
#endif
}
bool gDown=false; int gx0=0,gy0=0,gxl=0,gyl=0; unsigned long gTUlt=0;
void resetGesto(){ gDown=false; }
int evaluarGesto(int &x,int &y){
  int dx=gxl-gx0, dy=gyl-gy0; x=gx0; y=gy0; gDown=false;
  if(abs(dx)>=100 && abs(dx)>abs(dy)*3/2) return dx<0 ? 2 : 3;
  if(abs(dx)<40 && abs(dy)<40) return 1;
  return 0;
}
int leerGesto(int &x,int &y){
  uint8_t st=0; if(!gtLeer(0x814E,&st,1)) return 0;
  if(!(st&0x80)){
    if(gDown && millis()-gTUlt>150) return evaluarGesto(x,y);
    return 0;
  }
  uint8_t n=st&0x0F; int res=0;
  if(n>0 && n<=5){
    uint8_t p[8];
    if(gtLeer(0x814F,p,8)){
      int rx=p[1]|(p[2]<<8), ry=p[3]|(p[4]<<8), sx, sy;
      mapearToque(rx,ry,sx,sy);
      if(!gDown){ gDown=true; gx0=sx; gy0=sy; }
      gxl=sx; gyl=sy; gTUlt=millis();
    }
  } else if(gDown){ res=evaluarGesto(x,y); }
  gtEscribir(0x814E,0);
  return res;
}
void vaciarToques(){
  resetGesto(); unsigned long t=millis(), ultimo=millis(); int a,b; uint8_t st;
  while(millis()-t<1500){
    if(gtLeer(0x814E,&st,1) && (st&0x80)) { gtEscribir(0x814E,0); ultimo=millis(); }
    if(millis()-ultimo>300) break;
    delay(20);
  }
}

// ---------- ESTRUCTURAS EXTENDIDAS ----------
struct Dia{ 
  int code; int tmax; int tmin; int lluvia; 
  int tmaxAp; int tminAp;
  float precipSum; float rainSum; float showerSum; float snowSum;
  int vientoMax; int rachaMax; int dirDom;
  int uvMax; int solMin; 
  String sunrise; String sunset;
};
struct CurrExt{
  float precip; float rain; float shower; float snow;
  int cloud; int dirViento; int racha;
  float pres; float presSea; float rocio; float uv; int isDay;
};

RTC_DATA_ATTR time_t ultimoUpdateWeb = 0;
RTC_DATA_ATTR bool datosValidosRTC = false;
RTC_DATA_ATTR bool rtc_avisoBateriaMostrado = false;
RTC_DATA_ATTR int rtc_codeAhora=0, rtc_tempAhora=0, rtc_sensacion=0, rtc_humedad=0, rtc_viento=0;
RTC_DATA_ATTR Dia rtc_dias[4];
RTC_DATA_ATTR time_t ultimoCheckOTA = 0;
RTC_DATA_ATTR char rtc_versionRemotaStr[20] = "0.0.0";
RTC_DATA_ATTR bool rtc_hayUpdate = false;
RTC_DATA_ATTR CurrExt rtc_currExt;
RTC_DATA_ATTR time_t proximaAct = 0;
int codeAhora; int tempAhora; int sensacion; int humedad; int viento; Dia dias[4]; CurrExt currExt;
bool hayInterior=false; float tempInt=0; float humInt=0;
int nivelBateria=-1; bool cargando=false;
bool avisoBateriaBaja=false;
bool iconoLunaVisible=false;
bool hayActualizacion=false;
String versionRemotaDisponible="0.0.0";

// ================= INTEGRACION ASTRO (de Sticky Astro V9) =================
enum Pant { P_TIEMPO=0, P_DET_TIEMPO=1, P_MENU=2, P_ASTRO=3, P_SOL=4, P_LUNA=5, P_ESTRELLAS=6, P_CAL=7, P_DIA=8, P_PITIDO=9, P_MICTEST=10, P_NOTIF=11 };
void dibujarNotif(); int notifToque(int tx,int ty,bool &redib);   // definidas mas abajo
Pant pantalla = P_MENU;   // pantalla que se esta mostrando
int menuPagina = 0;       // 0 = menu principal, 1 = segunda pagina (otra aplicacion)
int detalleActual = -1;     // 0-3 solo cuando pantalla==P_DET_TIEMPO

String horaSalidaSol="--:--", horaPuestaSol="--:--", horaSalidaLuna="--:--", horaPuestaLuna="--:--";
float duracionDiaHoras=0; float faseLuna=0; int iluminacionLuna=0;
float astroSunshineHoras=0; float astroUvMax=0; // nuevos de Open-Meteo

String issLat="0", issLon="0"; time_t issTs=0;   // ISS: ultima posicion descargada y su hora (unix)
// Copia de los datos descargados en memoria RTC (sobrevive al sueno profundo; no se pueden guardar String)
struct AstroRTC { char sr[8]; char ss[8]; float dur; char la[12]; char lo[12]; time_t ts; };
RTC_DATA_ATTR AstroRTC rtc_astro;
RTC_DATA_ATTR bool rtc_astroValido = false;
void guardarAstroRTC(){
  strlcpy(rtc_astro.sr, horaSalidaSol.c_str(), sizeof(rtc_astro.sr)); strlcpy(rtc_astro.ss, horaPuestaSol.c_str(), sizeof(rtc_astro.ss));
  rtc_astro.dur=duracionDiaHoras; strlcpy(rtc_astro.la, issLat.c_str(), sizeof(rtc_astro.la)); strlcpy(rtc_astro.lo, issLon.c_str(), sizeof(rtc_astro.lo));
  rtc_astro.ts=issTs; rtc_astroValido=true;
}
void restaurarAstroRTC(){
  horaSalidaSol=String(rtc_astro.sr); horaPuestaSol=String(rtc_astro.ss); duracionDiaHoras=rtc_astro.dur;
  issLat=String(rtc_astro.la); issLon=String(rtc_astro.lo); issTs=rtc_astro.ts;
}
void guardarTiempoRTC(){
  rtc_codeAhora = codeAhora; rtc_tempAhora = tempAhora; rtc_sensacion = sensacion; rtc_humedad = humedad; rtc_viento = viento;
  for(int i=0;i<4;i++) rtc_dias[i]=dias[i];
  rtc_currExt=currExt; ultimoUpdateWeb = time(nullptr); datosValidosRTC = true;
}
int idioma(){ return (cfg.lang>=0 && cfg.lang<=5) ? cfg.lang : 0; }
static const char* const T_ACTUAL[6] = {"Actual: %s -> %s","Current: %s -> %s","Atual: %s -> %s","Actuelle: %s -> %s","Attuale: %s -> %s","Aktuell: %s -> %s"};
Pant prevPantalla = P_TIEMPO;   // pantalla a la que se vuelve al cerrar el menu
bool otaSinRed = false;         // true = checkVersionOTA no hace consulta de red (solo usa lo guardado)
// Generador pseudoaleatorio propio: las estrellas salen siempre igual al redibujar la misma pantalla
static uint32_t seedEst = 1;
uint32_t rndE(uint32_t n){ seedEst = seedEst*1664525u + 1013904223u; return (seedEst>>8) % n; }
String urlFirmwareRemoto="";

void cargarConfig(){ prefs.begin("tiempo",true); cfg.ssid=prefs.getString("ssid",""); cfg.pass=prefs.getString("pass",""); cfg.ciudad=prefs.getString("ciudad",""); cfg.lat=prefs.getFloat("lat",NAN); cfg.lon=prefs.getFloat("lon",NAN); cfg.lang=prefs.getInt("lang",0); cfg.uni=prefs.getInt("uni",0); cfg.fmt=prefs.getInt("fmt",0); cfg.semana=prefs.getInt("semana",1); prefs.end(); cfg.valida=cfg.ssid.length()>0 && cfg.ciudad.length()>0 && !isnan(cfg.lat) && !isnan(cfg.lon); }
void guardarSemana(int s){ if(s!=0 && s!=1) s=1; prefs.begin("tiempo",false); prefs.putInt("semana",s); prefs.end(); cfg.semana=s; }
void guardarWifi(const String& s,const String& p){ prefs.begin("tiempo",false); prefs.putString("ssid",s); prefs.putString("pass",p); prefs.end(); cfg.ssid=s; cfg.pass=p; }
void guardarCiudad(const String& n,float la,float lo, int ln, int uni, int fmt){ prefs.begin("tiempo",false); prefs.putString("ciudad",n); prefs.putFloat("lat",la); prefs.putFloat("lon",lo); prefs.putInt("lang",ln); prefs.putInt("uni",uni); prefs.putInt("fmt",fmt); prefs.end(); cfg.ciudad=n; cfg.lat=la; cfg.lon=lo; cfg.lang=ln; cfg.uni=uni; cfg.fmt=fmt; cfg.valida=cfg.ssid.length()>0; }

void txt(const char* s,int x,int y,int size,bool negrita,int color=NEGRO);
void txtCentrado(const char* s,int cx,int y,int size,bool negrita,int color=NEGRO);
void txtDerecha(const char* s,int xd,int y,int size,bool negrita,int color=NEGRO);
void txtSimple(const char* s,int x,int y,int size,bool negrita,int color=NEGRO);
int iconoDe(int c);
const char * textoDe(int c);

RTC_DATA_ATTR int rtc_nivelBateria = -1;
bool leerBateriaReal(){
  bool ok=false; int voltaje=0; int socLeido=-1;
  for(int i=0;i<10;i++){
    sensorWire.beginTransmission(0x55); sensorWire.write(0x2C);
    if(sensorWire.endTransmission(false)==0){
      if(sensorWire.requestFrom((uint8_t)0x55, (uint8_t)2)==2){
        uint8_t lo = sensorWire.read(); uint8_t hi = sensorWire.read();
        int soc = lo;
        if(soc>=0 && soc<=100){
          if(soc < 5 && i < 5){ delay(120); continue; }
          socLeido=soc; nivelBateria=soc; ok=true; break;
        }
      }
    }
    delay(120);
  }
  sensorWire.beginTransmission(0x55); sensorWire.write(0x08);
  if(sensorWire.endTransmission(false)==0){
    if(sensorWire.requestFrom((uint8_t)0x55, (uint8_t)2)==2){
      uint8_t vLo = sensorWire.read(); uint8_t vHi = sensorWire.read();
      voltaje = (vHi<<8)|vLo;
    }
  }
  int16_t corriente=0;
  sensorWire.beginTransmission(0x55); sensorWire.write(0x0C);
  if(sensorWire.endTransmission(false)==0){
    if(sensorWire.requestFrom((uint8_t)0x55, (uint8_t)2)==2){
      corriente = (int16_t)(sensorWire.read() | (sensorWire.read()<<8));
    }
  }
  if(voltaje > 3800) cargando = true;
  else if(voltaje > 3600 && abs(corriente) > 10) cargando = true;
  else cargando = false;
  if(!ok){
    if(rtc_nivelBateria>=0 && rtc_nivelBateria<=100){ nivelBateria=rtc_nivelBateria; ok=true; }
    else if(nivelBateria<0) nivelBateria=50;
  } else {
    if(socLeido>=0) rtc_nivelBateria=socLeido;
    if(voltaje>4000 && nivelBateria<15){ nivelBateria=20; rtc_nivelBateria=20; }
  }
  return ok;
}
bool leerBateria(){
  bool ok = leerBateriaReal();
  if(!ok){ delay(250); ok=leerBateriaReal(); }
#if SIMULAR_BATERIA >= 0
  nivelBateria = SIMULAR_BATERIA; cargando = false; return true;
#else
  return ok;
#endif
}
bool leerBateriaForzada(){
  for(int i=0;i<3;i++){ if(leerBateriaReal()) return true; delay(300); }
  return false;
}
void leerSHT40(){
#if USAR_SHT40
  sensorWire.beginTransmission(0x44); sensorWire.write(0xFD);
  if(sensorWire.endTransmission()!=0) return; delay(15);
  if(sensorWire.requestFrom((uint8_t)0x44, (uint8_t)6)!=6) return;
  uint8_t b[6]; for(int i=0;i<6;i++) b[i]=sensorWire.read();
  uint16_t rt=(b[0]<<8)|b[1]; uint16_t rh=(b[3]<<8)|b[4];
  tempInt=-45.0f+175.0f*rt/65535.0f; humInt=constrain(-6.0f+125.0f*rh/65535.0f,0.0f,100.0f); hayInterior=true;
#endif
}
int anchoTxt(const char* s,int size){ int n=0; for(;*s;s++) if(((uint8_t)*s & 0xC0)!=0x80) n++; return n*6*size; }
void txt(const char* s,int x,int y,int size,bool negrita,int color){
  display.setTextSize(size); display.setTextColor(color); int cw=6*size; int g=max(1,size/3);
  while(*s){
    uint8_t c=(uint8_t)*s; char base=0; int marca=0; bool esComa=false; bool esPunto=false;
    if(c<0x80){ if(c==','){ esComa=true; s++; } else if(c=='.'){ esPunto=true; s++; } else { base=c; s++; } }
    else if(c==0xC3 && s[1]){ uint8_t d=(uint8_t)s[1]; s+=2;
      switch(d){ case 0xA1: base='a'; marca=1; break; case 0xA9: base='e'; marca=1; break; case 0xAD: base='i'; marca=1; break; case 0xB3: base='o'; marca=1; break; case 0xBA: base='u'; marca=1; break; case 0xB1: base='n'; marca=2; break; case 0x81: base='A'; marca=1; break; case 0x89: base='E'; marca=1; break; case 0x8D: base='I'; marca=1; break; case 0x93: base='O'; marca=1; break; case 0x9A: base='U'; marca=1; break; case 0x91: base='N'; marca=2; break; case 0xA0: base='a'; marca=3; break; case 0xA2: base='a'; marca=4; break; case 0xA4: base='a'; marca=5; break; case 0xA7: base='c'; marca=6; break; case 0xA8: base='e'; marca=3; break; case 0xAA: base='e'; marca=4; break; case 0xAB: base='e'; marca=5; break; case 0xAE: base='i'; marca=4; break; case 0xAF: base='i'; marca=5; break; case 0xB4: base='o'; marca=4; break; case 0xB6: base='o'; marca=5; break; case 0xB9: base='u'; marca=3; break; case 0xBB: base='u'; marca=4; break; case 0xBC: base='u'; marca=5; break; case 0x84: base='A'; marca=5; break; case 0x96: base='O'; marca=5; break; case 0x9C: base='U'; marca=5; break; }
    } else { s++; continue; }
    if(esComa){ display.fillRect(x+2*size, y+5*size, 2*size, 2*size, color); display.fillRect(x+1*size, y+6*size, 3*size, 1*size, color); }
    else if(esPunto){ display.fillRect(x+2*size, y+5*size, 2*size, 2*size, color); }
    else if(base){ char b[2]={base,0}; display.drawString(b,x,y); if(negrita) display.drawString(b,x+g,y); int dy=0; if(base>='A' && base<='Z') dy=-2*size; if(marca==1){ display.fillRect(x+3*size,y+dy,size,size,color); display.fillRect(x+2*size,y+dy+size,size,size,color); } else if(marca==2){ display.fillRect(x+1*size,y+dy+size,size,size,color); display.fillRect(x+2*size,y+dy,size,size,color); display.fillRect(x+3*size,y+dy+size,size,size,color); display.fillRect(x+4*size,y+dy,size,size,color); } else if(marca==3){ display.fillRect(x+1*size,y+dy,size,size,color); display.fillRect(x+2*size,y+dy+size,size,size,color); } else if(marca==4){ display.fillRect(x+2*size,y+dy,size,size,color); display.fillRect(x+1*size,y+dy+size,size,size,color); display.fillRect(x+3*size,y+dy+size,size,size,color); } else if(marca==5){ display.fillRect(x+1*size,y+dy,size,size,color); display.fillRect(x+3*size,y+dy,size,size,color); } else if(marca==6){ display.fillRect(x+2*size,y+6*size,size,size,color); display.fillRect(x+1*size,y+7*size,2*size,size,color); } }
    x+=cw;
  }
}
void txtCentrado(const char* s,int cx,int y,int size,bool negrita,int color){ int w=anchoTxt(s,size); txt(s,cx-w/2,y,size,negrita,color); }
void txtDerecha(const char* s,int xd,int y,int size,bool negrita,int color){ int w=anchoTxt(s,size); txt(s,xd-w,y,size,negrita,color); }
void txtSimple(const char* s,int x,int y,int size,bool negrita,int color){ txt(s,x,y,size,negrita,color); }
int iconoDe(int c){ if(c==0) return WICON_SOL; if(c<=2) return WICON_POCO_NUBLADO; if(c==3) return WICON_NUBLADO; if(c==45||c==48) return WICON_NIEBLA; if((c>=51&&c<=67)||(c>=80&&c<=82)) return WICON_LLUVIA; if((c>=71&&c<=77)||c==85||c==86) return WICON_NIEVE; if(c>=95) return WICON_TORMENTA; return WICON_NUBLADO; }
const char* textoDe(int c){
  if(cfg.lang == 0){ switch(c){ case 0: return "Despejado"; case 1: return "Mayormente despejado"; case 2: return "Parcialmente nublado"; case 3: return "Nublado"; case 45: case 48: return "Niebla"; case 51: case 53: case 55: return "Llovizna"; case 56: case 57: return "Llovizna helada"; case 61: return "Lluvia ligera"; case 63: return "Lluvia"; case 65: return "Lluvia fuerte"; case 66: case 67: return "Lluvia helada"; case 71: return "Nieve ligera"; case 73: return "Nieve"; case 75: return "Nieve fuerte"; case 77: return "Granizo fino"; case 80: case 81: case 82: return "Chubascos"; case 85: case 86: return "Chubascos de nieve"; case 95: return "Tormenta"; case 96: case 99: return "Tormenta con granizo"; } }
  else if(cfg.lang == 1){ switch(c){ case 0: return "Clear sky"; case 1: return "Mainly clear"; case 2: return "Partly cloudy"; case 3: return "Overcast"; case 45: case 48: return "Fog"; case 51: case 53: case 55: return "Drizzle"; case 56: case 57: return "Freezing drizzle"; case 61: return "Slight rain"; case 63: return "Moderate rain"; case 65: return "Heavy rain"; case 66: case 67: return "Freezing rain"; case 71: return "Slight snow"; case 73: return "Moderate snow"; case 75: return "Heavy snow"; case 77: return "Snow grains"; case 80: case 81: case 82: return "Rain showers"; case 85: case 86: return "Snow showers"; case 95: return "Thunderstorm"; case 96: case 99: return "Thunderstorm with hail"; } }
  else if(cfg.lang == 2){ switch(c){ case 0: return "Ceu limpo"; case 1: return "Predominantemente limpo"; case 2: return "Parcialmente nublado"; case 3: return "Encoberto"; case 45: case 48: return "Nevoa"; case 51: case 53: case 55: return "Chuvisco"; case 56: case 57: return "Chuvisco congelante"; case 61: return "Chuva leve"; case 63: return "Chuva moderada"; case 65: return "Chuva forte"; case 66: case 67: return "Chuva congelante"; case 71: return "Neve leve"; case 73: return "Neve moderada"; case 75: return "Neve forte"; case 77: return "Graos de neve"; case 80: case 81: case 82: return "Aguaceiros"; case 85: case 86: return "Aguaceiros de neve"; case 95: return "Trovoada"; case 96: case 99: return "Trovoada com granizo"; } }
  else if(cfg.lang == 3){ switch(c){ case 0: return "Ciel degage"; case 1: return "Principalement degage"; case 2: return "Partiellement nuageux"; case 3: return "Couvert"; case 45: case 48: return "Brouillard"; case 51: case 53: case 55: return "Bruine"; case 56: case 57: return "Bruine verglacante"; case 61: return "Pluie legere"; case 63: return "Pluie moderee"; case 65: return "Pluie forte"; case 66: case 67: return "Pluie verglacante"; case 71: return "Neige legere"; case 73: return "Neige moderee"; case 75: return "Neige forte"; case 77: return "Neige en grains"; case 80: case 81: case 82: return "Averses de pluie"; case 85: case 86: return "Averses de neige"; case 95: return "Orage"; case 96: case 99: return "Orage avec grele"; } }
  else if(cfg.lang == 4){ switch(c){ case 0: return "Cielo sereno"; case 1: return "Prevalentemente sereno"; case 2: return "Parzialmente nuvoloso"; case 3: return "Nuvoloso"; case 45: case 48: return "Nebbia"; case 51: case 53: case 55: return "Pioviggine"; case 56: case 57: return "Pioviggine gelata"; case 61: return "Pioggia leggera"; case 63: return "Pioggia moderata"; case 65: return "Pioggia forte"; case 66: case 67: return "Pioggia gelata"; case 71: return "Neve leggera"; case 73: return "Neve moderata"; case 75: return "Neve forte"; case 77: return "Granello di neve"; case 80: case 81: case 82: return "Rovesci di pioggia"; case 85: case 86: return "Rovesci di neve"; case 95: return "Temporale"; case 96: case 99: return "Temporale con grandine"; } }
  else { switch(c){ case 0: return "Wolkenlos"; case 1: return "Leicht bewolkt"; case 2: return "Teilweise bewolkt"; case 3: return "Bedeckt"; case 45: case 48: return "Nebel"; case 51: case 53: case 55: return "Nieselregen"; case 56: case 57: return "Gefrierender Niesel"; case 61: return "Leichter Regen"; case 63: return "Massiger Regen"; case 65: return "Starker Regen"; case 66: case 67: return "Gefrierender Regen"; case 71: return "Leichter Schneefall"; case 73: return "Schneefall"; case 75: return "Starker Schneefall"; case 77: return "Schneegriesel"; case 80: case 81: case 82: return "Regenschauer"; case 85: case 86: return "Schneschauer"; case 95: return "Gewitter"; case 96: case 99: return "Gewitter mit Hagel"; } }
  return (cfg.lang == 0) ? "Sin datos" : "No data";
}
void lineaGruesa(int x1,int y1,int x2,int y2,int g){ for(int o=-g;o<=g;o++){ display.drawLine(x1+o,y1,x2+o,y2,NEGRO); display.drawLine(x1,y1+o,x2,y2+o,NEGRO);} }
void formaNube(int cx,int cy,int s,int inset,uint32_t col){ display.fillCircle(cx-s*0.55,cy+s*0.10,max(1,(int)(s*0.35)-inset),col); display.fillCircle(cx-s*0.10,cy-s*0.20,max(1,(int)(s*0.50)-inset),col); display.fillCircle(cx+s*0.45,cy+s*0.05,max(1,(int)(s*0.40)-inset),col); display.fillRect(cx-s*0.55,cy+s*0.10,s,max(1,(int)(s*0.35)-inset),col); }
void nube(int cx,int cy,int s){ int inset=max(3,s/12); formaNube(cx,cy,s,0,NEGRO); formaNube(cx,cy,s,inset,BLANCO); }
void sol(int cx,int cy,int r){ int g=max(1,r/14); display.fillCircle(cx,cy,r*0.55,NEGRO); for(int i=0;i<8;i++){ float a=i*PI/4; lineaGruesa(cx+cos(a)*r*0.75,cy+sin(a)*r*0.75,cx+cos(a)*r*1.05,cy+sin(a)*r*1.05,g);} }
void dibujarIcono(int t,int cx,int cy,int s){
  int g=max(1,s/16);
  switch(t){
    case WICON_SOL: sol(cx,cy,s); break;
    case WICON_POCO_NUBLADO: sol(cx-s*0.30,cy-s*0.30,s*0.65); nube(cx+s*0.10,cy+s*0.15,s*0.85); break;
    case WICON_NUBLADO: nube(cx,cy,s); break;
    case WICON_LLUVIA: nube(cx,cy-s*0.25,s*0.9); for(int i=-1;i<=1;i++) lineaGruesa(cx+i*s*0.40,cy+s*0.45,cx+i*s*0.40-s*0.15,cy+s*0.90,g); break;
    case WICON_NIEVE: nube(cx,cy-s*0.25,s*0.9); for(int i=-1;i<=1;i++){ display.fillCircle(cx+i*s*0.40,cy+s*0.55,max(2,s/12),NEGRO); display.fillCircle(cx+i*s*0.40-s*0.12,cy+s*0.85,max(2,s/12),NEGRO);} break;
    case WICON_TORMENTA: nube(cx,cy-s*0.25,s*0.9); display.fillTriangle(cx+s*0.05,cy+s*0.30,cx-s*0.25,cy+s*0.70,cx+s*0.05,cy+s*0.65,NEGRO); display.fillTriangle(cx+s*0.05,cy+s*0.65,cx+s*0.25,cy+s*0.65,cx-s*0.10,cy+s*1.05,NEGRO); break;
    case WICON_NIEBLA: nube(cx,cy-s*0.30,s*0.8); for(int i=0;i<3;i++) lineaGruesa(cx-s*0.7,cy+s*0.30+i*s*0.28,cx+s*0.7,cy+s*0.30+i*s*0.28,g); break;
  }
}
void engranaje(int cx,int cy,int r){ display.fillCircle(cx,cy,r*0.70,NEGRO); for(int i=0;i<8;i++){ float a=i*PI/4; display.fillCircle(cx+cos(a)*r*0.85,cy+sin(a)*r*0.85,max(2,(int)(r*0.24)),NEGRO);} display.fillCircle(cx,cy,r*0.30,BLANCO); }
bool conectarWifi(const String& ssid,const String& pass){
  if(ssid.length()==0) return false;
  WiFi.mode(WIFI_STA); WiFi.setSleep(false); WiFi.setAutoReconnect(true);
  WiFi.begin(ssid.c_str(),pass.c_str());
  for(int i=0;i<40 && WiFi.status()!=WL_CONNECTED;i++){ delay(500); Serial.printf("WiFi conectando %d status %d\n", i, WiFi.status()); }
  return WiFi.status()==WL_CONNECTED;
}
String urlEnc(const String& s){ static const char* hex="0123456789ABCDEF"; String o; for(size_t i=0;i<s.length();i++){ uint8_t c=s[i]; if(isalnum(c)||c=='-'||c=='_'||c=='.'||c=='~') o+=(char)c; else { o+='%'; o+=hex[c>>4]; o+=hex[c&15]; } } return o; }

bool obtenerTiempo(){
  float lat=cfg.valida?cfg.lat:42.4627; float lon=cfg.valida?cfg.lon:-2.4449;
  String url="https://api.open-meteo.com/v1/forecast?latitude="+String(lat,4)+"&longitude="+String(lon,4);
  url+="&current=temperature_2m,relative_humidity_2m,apparent_temperature,is_day,precipitation,rain,showers,snowfall,weather_code,cloud_cover,wind_speed_10m,wind_direction_10m,wind_gusts_10m,surface_pressure,pressure_msl,dew_point_2m,uv_index";
  url+="&daily=weather_code,temperature_2m_max,temperature_2m_min,apparent_temperature_max,apparent_temperature_min,sunrise,sunset,precipitation_sum,rain_sum,showers_sum,snowfall_sum,precipitation_probability_max,wind_speed_10m_max,wind_gusts_10m_max,wind_direction_10m_dominant,uv_index_max,sunshine_duration";
  url+="&timezone=Europe%2FMadrid&forecast_days=4";
  WiFiClientSecure client; client.setInsecure(); HTTPClient http; http.begin(client,url);
  int cod=http.GET(); if(cod!=200){ http.end(); return false; }
  DynamicJsonDocument doc(16384); DeserializationError err=deserializeJson(doc,http.getString()); http.end(); if(err) return false;
  JsonObject cur=doc["current"]; 
  codeAhora=cur["weather_code"]; tempAhora=round((float)cur["temperature_2m"]); sensacion=round((float)cur["apparent_temperature"]); humedad=cur["relative_humidity_2m"]; viento=round((float)cur["wind_speed_10m"]);
  currExt.precip = cur["precipitation"]|0.0f; currExt.rain=cur["rain"]|0.0f; currExt.shower=cur["showers"]|0.0f; currExt.snow=cur["snowfall"]|0.0f;
  currExt.cloud=cur["cloud_cover"]|0; currExt.dirViento=cur["wind_direction_10m"]|0; currExt.racha=round((float)(cur["wind_gusts_10m"]|0.0f));
  currExt.pres=cur["pressure_msl"]|0.0f; currExt.presSea=cur["surface_pressure"]|0.0f; currExt.rocio=cur["dew_point_2m"]|0.0f; currExt.uv=cur["uv_index"]|0.0f; currExt.isDay=cur["is_day"]|1;
  JsonObject d=doc["daily"];
  for(int i=0;i<4;i++){
    dias[i].code=d["weather_code"][i]; dias[i].tmax=round((float)d["temperature_2m_max"][i]); dias[i].tmin=round((float)d["temperature_2m_min"][i]);
    dias[i].lluvia=d["precipitation_probability_max"][i]|0;
    dias[i].tmaxAp=round((float)(d["apparent_temperature_max"][i]|0.0f)); dias[i].tminAp=round((float)(d["apparent_temperature_min"][i]|0.0f));
    dias[i].precipSum=d["precipitation_sum"][i]|0.0f; dias[i].rainSum=d["rain_sum"][i]|0.0f; dias[i].showerSum=d["showers_sum"][i]|0.0f; dias[i].snowSum=d["snowfall_sum"][i]|0.0f;
    dias[i].vientoMax=round((float)(d["wind_speed_10m_max"][i]|0.0f)); dias[i].rachaMax=round((float)(d["wind_gusts_10m_max"][i]|0.0f)); dias[i].dirDom=d["wind_direction_10m_dominant"][i]|0;
    dias[i].uvMax=round((float)(d["uv_index_max"][i]|0.0f)); dias[i].solMin=round((float)(d["sunshine_duration"][i]|0.0f))/60;
    dias[i].sunrise = String((const char*)d["sunrise"][i]); dias[i].sunset = String((const char*)d["sunset"][i]);
  }
  return true;
}

// ---------- DESCARGA ASTRO + ISS ----------
// Open-Meteo: orto, ocaso y duracion del dia. (La Luna, planetas y constelaciones se calculan en el aparato.)
bool obtenerAstro(){
  float lat=cfg.valida?cfg.lat:42.4627; float lon=cfg.valida?cfg.lon:-2.4449;
  String url="https://api.open-meteo.com/v1/forecast?latitude="+String(lat,4)+"&longitude="+String(lon,4)+"&daily=sunrise,sunset,daylight_duration,sunshine_duration,uv_index_max&timezone=Europe%2FMadrid&forecast_days=1";
  WiFiClientSecure client; client.setInsecure(); HTTPClient http; if(!http.begin(client,url)) return false;
  int cod=http.GET(); if(cod!=200){ Serial.printf("Astro HTTP %d\n",cod); http.end(); return false; }
  String payload=http.getString(); http.end();
  DynamicJsonDocument doc(4096); if(deserializeJson(doc,payload)) return false;
  auto soloHora = [](String iso)->String{ int t=iso.indexOf('T'); if(t<0) return String("--:--"); return iso.substring(t+1, t+6); };
  String sr = doc["daily"]["sunrise"][0] | ""; String ss = doc["daily"]["sunset"][0] | "";
  if(!sr.length() || !ss.length()) return false;
  horaSalidaSol=soloHora(sr); horaPuestaSol=soloHora(ss);
  long secs = doc["daily"]["daylight_duration"][0] | 0L; if(secs>0) duracionDiaHoras = secs/3600.0f;
  long sunSec = doc["daily"]["sunshine_duration"][0] | 0L; astroSunshineHoras = sunSec/3600.0f;
  astroUvMax = doc["daily"]["uv_index_max"][0] | 0.0f;
  Serial.printf("Astro OK: Sol %s-%s %.1fh sun %.1fh uv %.1f\n", horaSalidaSol.c_str(), horaPuestaSol.c_str(), duracionDiaHoras, astroSunshineHoras, astroUvMax);
  return true;
}
// open-notify: posicion de la ISS y la hora (unix) a la que se midio
bool obtenerISS(){
  HTTPClient http; if(!http.begin("http://api.open-notify.org/iss-now.json")) return false;
  int cod=http.GET(); if(cod!=200){ http.end(); return false; }
  String payload=http.getString(); http.end();
  DynamicJsonDocument doc(1024); if(deserializeJson(doc,payload)) return false;
  const char* la = doc["iss_position"]["latitude"] | ""; const char* lo = doc["iss_position"]["longitude"] | "";
  if(!la[0] || !lo[0]) return false;
  issLat=String(la); issLon=String(lo);
  long ts = doc["timestamp"] | 0L; issTs = (ts>1700000000) ? (time_t)ts : time(nullptr);
  return true;
}

void dibujarLunaMenguante(int cx, int cy, int r){ display.fillCircle(cx, cy, r, NEGRO); display.fillCircle(cx+2, cy, r-2, BLANCO); }
void dibujarBateria(int x, int y, int pct, bool chg){ int w=32; int h=16; int borde=2; display.drawRect(x,y,w,h,NEGRO); display.fillRect(x+w,y+4,3,h-8,NEGRO); if(pct>=0){ int fillW = map(constrain(pct,0,100),0,100,0,w-borde*2); if(fillW>0) display.fillRect(x+borde,y+borde,fillW,h-borde*2,NEGRO); } if(chg){ int rx = x + w/2 - 2; int ry = y + 2;
    int fg=(pct>=50)?BLANCO:NEGRO, bg=(pct>=50)?NEGRO:BLANCO;      // rayo negro sobre fondo claro (hasta 50 %), blanco sobre el relleno negro
    for(int k=0;k<5;k++){ int ox=(k==1)?-1:(k==2)?1:0, oy=(k==3)?-1:(k==4)?1:0;
      display.fillTriangle(rx+4+ox, ry+oy, rx-2+ox, ry+6+oy, rx+2+ox, ry+6+oy, bg);
      display.fillTriangle(rx+2+ox, ry+6+oy, rx+6+ox, ry+6+oy, rx+0+ox, ry+11+oy, bg); }
    display.fillTriangle(rx+4, ry, rx-2, ry+6, rx+2, ry+6, fg);
    display.fillTriangle(rx+2, ry+6, rx+6, ry+6, rx+0, ry+11, fg); } char buf[8]; snprintf(buf,sizeof(buf),"%d%%",pct>=0?pct:0); txtSimple(buf,x+w+8,y,2,true); }
void dibujarBateria(int x,int y,int pct){ dibujarBateria(x,y,pct,cargando); }

int compararVersiones(String v1, String v2){ int a1=0,b1=0,c1=0,a2=0,b2=0,c2=0; sscanf(v1.c_str(), "%d.%d.%d", &a1,&b1,&c1); sscanf(v2.c_str(), "%d.%d.%d", &a2,&b2,&c2); if(a1!=a2) return (a1>a2)?1:-1; if(b1!=b2) return (b1>b2)?1:-1; if(c1!=c2) return (c1>c2)?1:-1; return 0; }
bool checkVersionOTA(){
  time_t ahora = time(nullptr);
  Serial.printf("checkVersionOTA ahora=%ld ultimoCheckOTA=%ld\n", (long)ahora, (long)ultimoCheckOTA);
  if(ahora < 1700000000){
    Serial.println("checkVersionOTA: sin hora valida (<1700000000)");
    return false;
  }
  prefs.begin("tiempo", true); String verIgnorada = prefs.getString("ota_ignore", ""); prefs.end();
  if(INTERVALO_OTA_DIAS>0 && ultimoCheckOTA != 0 && (ahora - ultimoCheckOTA) < (INTERVALO_OTA_DIAS * 86400)){
    Serial.println("checkVersionOTA: usando cache RTC");
    if(rtc_hayUpdate && compararVersiones(String(rtc_versionRemotaStr), String(VERSION_FIRMWARE)) <= 0){ rtc_hayUpdate = false; }
    if(rtc_hayUpdate && String(rtc_versionRemotaStr) == verIgnorada){ rtc_hayUpdate = false; }
    if(rtc_hayUpdate){ hayActualizacion = true; versionRemotaDisponible = String(rtc_versionRemotaStr); }
    return rtc_hayUpdate;
  }
  if(otaSinRed){
    Serial.println("checkVersionOTA: otaSinRed=true, no red");
    return false;
  }
  WiFiClientSecure client; client.setInsecure(); client.setTimeout(15000);
  HTTPClient http; http.setTimeout(15000); http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  Serial.printf("checkVersionOTA: GET %s\n", OTA_VERSION_URL);
  if(!http.begin(client, OTA_VERSION_URL)){
    Serial.println("checkVersionOTA: http.begin fallo");
    ultimoCheckOTA = ahora; // marca intento aunque falle begin
    return false;
  }
  int code = http.GET();
  Serial.printf("checkVersionOTA: HTTP code %d\n", code);
  if(code != 200){
    Serial.printf("checkVersionOTA: code !=200 payload? %s\n", http.getString().substring(0,100).c_str());
    http.end();
    ultimoCheckOTA = ahora; // marca que se intento, evita bucle ERROR WIFI DATOS generico
    return false;
  }
  String payload = http.getString(); http.end();
  Serial.printf("checkVersionOTA payload: %s\n", payload.c_str());
  DynamicJsonDocument doc(1024); if(deserializeJson(doc, payload)){
    Serial.println("checkVersionOTA: JSON parse fallo");
    ultimoCheckOTA = ahora;
    return false;
  }
  String verRemota = doc["version"] | "0.0.0"; String url = doc["url"] | "";
  prefs.begin("tiempo", true); String verIgnoradaDbg = prefs.getString("ota_ignore", "(ninguna)"); prefs.end();
  Serial.printf("checkVersionOTA verRemota=%s local=%s ignorada=%s url=%s\n", verRemota.c_str(), VERSION_FIRMWARE, verIgnoradaDbg.c_str(), url.c_str());
  int cmp = compararVersiones(verRemota, String(VERSION_FIRMWARE));
  Serial.printf("checkVersionOTA cmp=%d (1=remota mayor, -1=local mayor, 0=igual)\n", cmp);
  if(verRemota == verIgnorada){ ultimoCheckOTA = ahora; rtc_hayUpdate = false; hayActualizacion = false; strncpy(rtc_versionRemotaStr, verRemota.c_str(), sizeof(rtc_versionRemotaStr)-1); return false; }
  if(compararVersiones(verRemota, String(VERSION_FIRMWARE)) <= 0){ ultimoCheckOTA = ahora; rtc_hayUpdate = false; strncpy(rtc_versionRemotaStr, verRemota.c_str(), sizeof(rtc_versionRemotaStr)-1); hayActualizacion = false; return false; }
  ultimoCheckOTA = ahora; strncpy(rtc_versionRemotaStr, verRemota.c_str(), sizeof(rtc_versionRemotaStr)-1); rtc_hayUpdate = true; versionRemotaDisponible = verRemota; urlFirmwareRemoto = url; hayActualizacion = true; return true;
}
void pantallaUpdateDisponible(String verNueva){
  int l = (cfg.lang>=0 && cfg.lang<=5) ? cfg.lang : 0;
  const char* t_updateDisp[6] = {"Update %s disponible","Update %s available","Update %s disponivel","Mise a jour %s dispo","Aggiornamento %s disponibile","Update %s verfugbar"};
  const char* t_hold[6]       = {"MANTEN PULSADO BOTON CENTRAL","HOLD CENTER BUTTON","MANTENHA BOTAO CENTRAL","MAINTENEZ BOUTON CENTRAL","TIENI PREMUTO TASTO CENTRALE","MITTLERE TASTE HALTEN"};
  const char* t_2seg[6]        = {"2 SEG PARA ACTUALIZAR","2 SEC TO UPDATE","2 SEG PARA ATUALIZAR","2 SEC POUR MAJ","2 SEC PER AGGIORNARE","2 SEK ZUM UPDATEN"};
  const char* t_reboot[6]      = {"Se reiniciara solo","Will reboot alone","Reiniciara sozinho","Redemarrage auto","Riavvio automatico","Neustart automatisch"};
  display.fillScreen(BLANCO);
  dibujarLogoEspera(10);
  char b1[60], b2[50]; snprintf(b1,sizeof(b1),t_updateDisp[l], verNueva.c_str()); snprintf(b2,sizeof(b2),T_ACTUAL[l], VERSION_FIRMWARE, verNueva.c_str());
  txtCentrado(b1,400,180,3,true); txtCentrado(b2,400,230,2,false); display.fillRect(0,320,800,60,NEGRO); txtCentrado(t_hold[l],400,330,2,false); display.setTextColor(BLANCO); txtCentrado(t_2seg[l],400,355,2,true); display.setTextColor(NEGRO); txtCentrado(t_reboot[l],400,420,2,false); display.refresh();
}
bool realizarOTA(const String& url){
  int l = (cfg.lang>=0 && cfg.lang<=5) ? cfg.lang : 0;
  const char* t_updating[6]  = {"Actualizando firmware...","Updating firmware...","Atualizando firmware...","Mise a jour firmware...","Aggiornamento firmware...","Aktualisiere Firmware..."};
  const char* t_connecting[6] = {"Conectando GitHub...","Connecting GitHub...","Conectando GitHub...","Connexion GitHub...","Connessione GitHub...","Verbinde GitHub..."};
  const char* t_ok[6]         = {"Update OK!","Update OK!","Update OK!","Mise a jour OK!","Aggiornamento OK!","Update OK!"};
  const char* t_rebooting[6]  = {"Reiniciando...","Rebooting...","Reiniciando...","Redemarrage...","Riavvio...","Neustart..."};
  const char* t_fail[6]       = {"OTA fallo","OTA failed","OTA falhou","OTA echec","OTA fallito","OTA fehlgeschlagen"};
  display.fillScreen(BLANCO); refrescar();
  display.fillScreen(BLANCO);
  dibujarLogoEspera(10);
  txtCentrado(t_updating[l],400,180,3,true); txtCentrado(t_connecting[l],400,225,2,false); int bx=100, by=280, bw=600, bh=40; display.drawRect(bx, by, bw, bh, NEGRO); display.drawRect(bx+1, by+1, bw-2, bh-2, NEGRO); txtCentrado("0%",400,by+bh+20,2,true); refrescar();
  WiFiClientSecure client; client.setInsecure(); client.setTimeout(15000); HTTPClient http; http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS); http.setTimeout(25000);
  if(!http.begin(client, url)){ display.fillScreen(BLANCO); txtCentrado(t_fail[l],400,150,4,true); display.refresh(); delay(5000); return false; }
  int code = http.GET(); int size = http.getSize(); if(code != 200){ display.fillScreen(BLANCO); txtCentrado(t_fail[l],400,150,4,true); display.refresh(); delay(5000); http.end(); return false; }
  if(!Update.begin(size > 0 ? (size_t)size : UPDATE_SIZE_UNKNOWN)){ display.fillScreen(BLANCO); txtCentrado(t_fail[l],400,150,4,true); display.refresh(); delay(5000); http.end(); return false; }
  WiFiClient *stream = http.getStreamPtr(); stream->setNoDelay(true); WiFi.setSleep(false); setCpuFrequencyMhz(240);
  uint8_t* buff = (uint8_t*)malloc(OTA_BUFFER_BYTES); size_t buffSize = OTA_BUFFER_BYTES; if(!buff){ static uint8_t buffRespaldo[2048]; buff = buffRespaldo; buffSize = sizeof(buffRespaldo); } bool buffEnHeap = (buffSize == OTA_BUFFER_BYTES);
  size_t written = 0; unsigned long lastData = millis(); unsigned long t0 = millis(); bool unknownLen = (size <= 0); int proxRefreshPct = (OTA_REFRESH_CADA_PCT > 0) ? OTA_REFRESH_CADA_PCT : 101;
  // Barra continua sin ghosting: fondo blanco solido + barra negra
  while(http.connected() || stream->available()){ size_t avail = stream->available(); if(avail){ lastData = millis(); size_t toRead = (avail > buffSize) ? buffSize : avail; int c = stream->readBytes(buff, toRead); if(c > 0){ size_t w = Update.write(buff, c); if(w != (size_t)c) break; written += c; if(!unknownLen){ int pctNow = (int)(((uint64_t)written * 100) / size); if(pctNow >= proxRefreshPct && pctNow < 100){ char pbuf[50]; snprintf(pbuf, sizeof(pbuf), "%d%%  %u KB / %u KB", pctNow, (unsigned)(written/1024), (unsigned)(size/1024)); 
        // Limpia toda la franja a blanco solido primero para evitar transparencia
        display.fillRect(0, by, 800, bh+45, BLANCO);
        // Redibuja borde de la barra
        display.drawRect(bx, by, bw, bh, NEGRO);
        display.drawRect(bx+1, by+1, bw-2, bh-2, NEGRO);
        // Relleno negro segun %
        display.fillRect(bx+4, by+4, (bw-8)*pctNow/100, bh-8, NEGRO);
        txtCentrado(pbuf, 400, by+bh+10, 2, true); 
        display.updatePartial(0, by, 800, bh+45);
        lastData = millis(); proxRefreshPct += 2; // 2% fluido y sin tanto ghosting
      } } } } else { delay(1); if(millis() - lastData > 20000) break; } }
  if(buffEnHeap) free(buff); http.end();
  if(written>0 && Update.end(true)){ display.fillScreen(BLANCO); txtCentrado(t_ok[l],400,200,4,true); txtCentrado(t_rebooting[l],400,260,2,false); display.refresh(); rtc_hayUpdate = false; ultimoCheckOTA = 0; hayActualizacion = false; prefs.begin("tiempo", false); prefs.putString("ota_ignore", String(rtc_versionRemotaStr)); prefs.putString("ota_last_ok", String(rtc_versionRemotaStr)); prefs.end(); delay(2000); ESP.restart(); return true; } else { display.fillScreen(BLANCO); txtCentrado(t_fail[l],400,150,4,true); display.refresh(); delay(5000); Update.abort(); return false; }
}

// ==== DIBUJO RESUMEN (igual que V1.0.1) ====
// ==== CABECERA COMPARTIDA (resumen del tiempo y resumen de astro) ====
static const char* dsem[6][7] = {{"domingo","lunes","martes","miercoles","jueves","viernes","sabado"},{"Sunday","Monday","Tuesday","Wednesday","Thursday","Friday","Saturday"},{"Dom","Seg","Ter","Qua","Qui","Sex","Sab"},{"dimanche","lundi","mardi","mercredi","jeudi","vendredi","samedi"},{"domenica","lunedi","martedi","mercoledi","giovedi","venerdi","sabato"},{"Sonntag","Montag","Dienstag","Mittwoch","Donnerstag","Freitag","Samstag"}};
static const char* meses[6][12] = {{"enero","febrero","marzo","abril","mayo","junio","julio","agosto","septiembre","octubre","noviembre","diciembre"},{"January","February","March","April","May","June","July","August","September","October","November","December"},{"janeiro","fevereiro","marco","abril","maio","junho","julho","agosto","setembro","outubro","novembro","dezembro"},{"janvier","fevrier","mars","avril","mai","juin","juillet","aout","septembre","octobre","novembre","decembre"},{"gennaio","febbraio","marzo","aprile","maggio","giugno","luglio","agosto","setembre","ottobre","novembre","dicembre"},{"Januar","Februar","Marz","April","Mai","Juni","Juli","August","September","Oktober","November","Dezember"}};
static const char* dcor[6][7] = {{"Dom","Lun","Mar","Mie","Jue","Vie","Sab"},{"Sun","Mon","Tue","Wed","Thu","Fri","Sat"},{"Dom","Seg","Ter","Qua","Qui","Sex","Sab"},{"Dim","Lun","Mar","Mer","Jeu","Ven","Sam"},{"Dom","Lun","Mar","Mer","Gio","Ven","Sab"},{"Son","Mon","Die","Mit","Don","Fre","Sam"}};
static const char* const T_BTN_TIEMPO[6] = {"TIEMPO","WEATHER","TEMPO","METEO","METEO","WETTER"};
static const char* const T_BTN_ASTRO[6]  = {"ASTRO","ASTRO","ASTRO","ASTRO","ASTRO","ASTRO"};
void iconoMenu(int x,int y){ for(int i=0;i<3;i++) display.fillRect(x,y+i*8,26,3,NEGRO); }
// Recuadro pequeno: fondo blanco, borde y texto negros (esquina superior derecha, bajo la bateria)
void botonCambio(const char* t){ display.fillRect(680,46,100,34,BLANCO); display.drawRect(680,46,100,34,NEGRO); display.drawRect(681,47,98,32,NEGRO); txtCentrado(t,730,55,2,true); }
void cabeceraResumen(const char* textoBoton){
  time_t ahora=time(nullptr); struct tm ti; localtime_r(&ahora,&ti); bool horaOk=ti.tm_year>120;
  String fStr = ""; if(horaOk){ int anio = ti.tm_year + 1900; if(cfg.fmt == 1){ fStr = String(meses[cfg.lang][ti.tm_mon]) + " . " + String(dsem[cfg.lang][ti.tm_wday]) + " " + String(ti.tm_mday) + " . " + String(anio); } else if(cfg.fmt == 2){ char iso[16]; snprintf(iso,sizeof(iso),"%04d-%02d-%02d",anio,ti.tm_mon+1,ti.tm_mday); fStr = String(iso) + " " + String(dsem[cfg.lang][ti.tm_wday]); } else { if(cfg.lang == 0) fStr = String(dsem[0][ti.tm_wday]) + ", " + String(ti.tm_mday) + " de " + String(meses[0][ti.tm_mon]) + " de " + String(anio); else if(cfg.lang == 1) fStr = String(dsem[1][ti.tm_wday]) + ", " + String(meses[1][ti.tm_mon]) + " " + String(ti.tm_mday) + ", " + String(anio); else if(cfg.lang == 2) fStr = String(dsem[2][ti.tm_wday]) + ". " + String(ti.tm_mday) + " de " + String(meses[2][ti.tm_mon]) + " de " + String(anio); else if(cfg.lang == 3) fStr = String(dsem[3][ti.tm_wday]) + " " + String(ti.tm_mday) + " " + String(meses[3][ti.tm_mon]) + " " + String(anio); else if(cfg.lang == 4) fStr = String(dsem[4][ti.tm_wday]) + " " + String(ti.tm_mday) + " " + String(meses[4][ti.tm_mon]) + " " + String(anio); else fStr = String(dsem[5][ti.tm_wday]) + ", " + String(ti.tm_mday) + ". " + String(meses[5][ti.tm_mon]) + " " + String(anio); } }
  const char* ciudad = cfg.valida ? cfg.ciudad.c_str() : "Logrono";
  if(iconoLunaVisible){ dibujarLunaMenguante(32,18,8); } else { iconoMenu(20,10); }
  if(horaOk){ txtCentrado(fStr.c_str(), 400, 14, 3, false); }
  dibujarBateria(700, 10, nivelBateria, cargando);
  int sizeCiudad = 4; while(sizeCiudad > 2 && anchoTxt(ciudad, sizeCiudad) > 630){ sizeCiudad--; }
  txtSimple(ciudad, 20, 52, sizeCiudad, true);
  display.fillRect(20, 85, 760, 3, NEGRO);
  botonCambio(textoBoton);
}
void dibujar() {
  char buf[128]; time_t ahora=time(nullptr); struct tm ti; localtime_r(&ahora,&ti); bool horaOk=ti.tm_year>120;
  display.fillScreen(BLANCO);
  cabeceraResumen(T_BTN_ASTRO[idioma()]);
  const int HEADER_H = 85;
  int mitadX = 400; int yTopCentral = HEADER_H + 12; int hCentral = 190; display.drawFastVLine(mitadX, yTopCentral, hCentral, NEGRO);
  const char* lblExt = "EXTERIOR"; const char* lblInt = "INTERIOR"; const char* fmtSens = "Sens %d  Hum %d%%"; const char* fmtVntBase = "Viento"; const char* fmtHumI = "Humedad %.0f%%"; const char* lblSinS = "Sin sensor"; const char* fmtLlu = "Lluvia %d%%";
  if(cfg.lang == 1) { lblExt = "OUTDOOR"; lblInt = "INDOOR"; fmtSens = "Feels %d  Hum %d%%"; fmtVntBase = "Wind"; fmtHumI = "Humidity %.0f%%"; lblSinS = "No sensor"; fmtLlu = "Rain %d%%"; }
  else if(cfg.lang == 2) { lblExt = "EXTERIOR"; lblInt = "INTERIOR"; fmtSens = "Sens %d  Hum %d%%"; fmtVntBase = "Vento"; fmtHumI = "Humidade %.0f%%"; lblSinS = "Sem sensor"; fmtLlu = "Chuva %d%%"; }
  else if(cfg.lang == 3) { lblExt = "EXTERIEUR"; lblInt = "INTERIEUR"; fmtSens = "Ressenti %d Humi %d%%"; fmtVntBase = "Vent"; fmtHumI = "Humidite %.0f%%"; lblSinS = "Pas de capteur"; fmtLlu = "Pluie %d%%"; }
  else if(cfg.lang == 4) { lblExt = "ESTERNO"; lblInt = "INTERNO"; fmtSens = "Percep %d  Umid %d%%"; fmtVntBase = "Vento"; fmtHumI = "Umidita %.0f%%"; lblSinS = "Senza sensore"; fmtLlu = "Pioggia %d%%"; }
  else if(cfg.lang == 5) { lblExt = "AUSSEN"; lblInt = "INNEN"; fmtSens = "Gefuhlt %d  Feuchte %d%%"; fmtVntBase = "Wind"; fmtHumI = "Feuchtigkeit %.0f%%"; lblSinS = "Kein Sensor"; fmtLlu = "Regen %d%%"; }
  int centroY = yTopCentral + hCentral/2; int tempMostrar = tempAhora; int sensMostrar = sensacion; int vientoMostrar = viento; float tempIntMostrar = tempInt; char unidadTemp = 'C';
  if(cfg.uni == 1){ tempMostrar = round(tempAhora * 9.0/5.0 + 32); sensMostrar = round(sensacion * 9.0/5.0 + 32); vientoMostrar = round(viento * 0.621371); tempIntMostrar = tempInt * 9.0/5.0 + 32; unidadTemp = 'F'; }
  txtCentrado(lblExt, 200, yTopCentral+8, 3, true); int yTemp = centroY - 24; dibujarIcono(iconoDe(codeAhora), 60, yTemp, 36); snprintf(buf,sizeof(buf),"%d",tempMostrar); txtSimple(buf, 150, yTemp, 6, true); char uStr[2] = {unidadTemp, 0}; txtSimple(uStr, 150+anchoTxt(buf,6)+6, yTemp, 4, true); txtCentrado(textoDe(codeAhora), 200, centroY+36, 2, true); snprintf(buf,sizeof(buf),fmtSens,sensMostrar,humedad); txtCentrado(buf, 200, centroY+58, 2, false); { char unitV[6]; strcpy(unitV, cfg.uni==1?"mph":"km/h"); char fmtVnt[32]; snprintf(fmtVnt,sizeof(fmtVnt),"%s %%d %s", fmtVntBase, unitV); snprintf(buf,sizeof(buf),fmtVnt,vientoMostrar); txtCentrado(buf, 200, centroY+78, 2, false); }
  txtCentrado(lblInt, 600, yTopCentral+8, 3, true);
  if(hayInterior){ int casaX=410; int casaY=yTemp; display.drawTriangle(casaX+25, casaY, casaX, casaY+25, casaX+50, casaY+25, NEGRO); display.drawTriangle(casaX+25, casaY+2, casaX+3, casaY+25, casaX+47, casaY+25, NEGRO); display.fillRect(casaX+4, casaY+25, 42, 30, NEGRO); display.fillRect(casaX+12, casaY+35, 18, 20, BLANCO); char bufInt[16]; snprintf(bufInt,sizeof(bufInt),"%.1f",tempIntMostrar); if(cfg.uni != 1) for(char *p=bufInt; *p; p++) if(*p=='.') *p=','; txtSimple(bufInt, 510, yTemp, 6, true); char uStr2[2] = {unidadTemp, 0}; txtSimple(uStr2, 510+anchoTxt(bufInt,6)+6, yTemp, 4, true); snprintf(buf,sizeof(buf),fmtHumI,humInt); txtCentrado(buf, 600, centroY+58, 2, false); } else { txtCentrado(lblSinS, 600, centroY-10, 3, true); }
  int yPrevTop = yTopCentral + hCentral + 18; display.fillRect(20, yPrevTop, 760, 2, NEGRO);
  for(int i=1;i<=3;i++){ int cx=20+(i-1)*253+126; if(i>1) display.drawFastVLine(20+(i-1)*253, yPrevTop+18, 150, NEGRO); const char* nombre=""; if(horaOk){ time_t t=ahora+86400L*i; struct tm tf; localtime_r(&t,&tf); nombre = dcor[cfg.lang][tf.tm_wday]; } txtCentrado(nombre,cx,yPrevTop+20,3,true); dibujarIcono(iconoDe(dias[i].code),cx,yPrevTop+80,36); snprintf(buf,sizeof(buf),"%d / %d",dias[i].tmax,dias[i].tmin); txtCentrado(buf,cx,yPrevTop+122,2,false); snprintf(buf,sizeof(buf),fmtLlu,dias[i].lluvia); txtCentrado(buf,cx,yPrevTop+144,2,false); }
  refrescar();
}

// ==== NUEVO: PANTALLA DETALLE CON BORDE FINO + 2 COLUMNAS ====

void dibujarMarcoFino(){ display.drawRect(4,4,792,472,NEGRO); display.drawRect(6,6,788,468,NEGRO); }

void miniIcono(int tipo,int x,int y,int s){
  // s=20
  int g=max(1,s/12);
  switch(tipo){
    case 0: // temp termometro
      display.drawRect(x+7,y+2,6,s-8,NEGRO);
      display.fillCircle(x+10,y+s-4,6,NEGRO);
      display.fillCircle(x+10,y+s-4,3,BLANCO);
      break;
    case 1: // sensacion
      display.drawRect(x+7,y+2,6,s-8,NEGRO);
      display.fillCircle(x+10,y+s-4,6,NEGRO);
      display.fillRect(x+2,y+4,3,3,NEGRO);
      break;
    case 2: // humedad gota
      display.fillCircle(x+10,y+10,7,NEGRO);
      display.fillTriangle(x+10,y+2,x+2,y+14,x+18,y+14,NEGRO);
      break;
    case 3: // viento
      for(int i=0;i<3;i++) display.fillRect(x, y+4+i*6, 16, 2, NEGRO);
      display.fillTriangle(x+14,y+4,x+14,y+18,x+20,y+11,NEGRO);
      break;
    case 4: // racha
      for(int i=0;i<3;i++) display.fillRect(x, y+4+i*5, 14, 2, NEGRO);
      display.fillCircle(x+16,y+10,3,NEGRO);
      break;
    case 5: // direccion
      display.drawCircle(x+10,y+10,8,NEGRO);
      display.fillTriangle(x+10,y+1,x+7,y+8,x+13,y+8,NEGRO);
      break;
    case 6: // nubes
      display.fillCircle(x+4,y+10,5,NEGRO); display.fillCircle(x+10,y+6,7,NEGRO); display.fillCircle(x+16,y+10,5,NEGRO);
      display.fillRect(x+4,y+10,12,4,NEGRO);
      break;
    case 7: // precipitacion
      display.fillCircle(x+4,y+8,4,NEGRO); display.fillCircle(x+9,y+5,5,NEGRO); display.fillCircle(x+15,y+8,4,NEGRO);
      display.fillRect(x,y+12,3,6,NEGRO); display.fillRect(x+8,y+12,3,6,NEGRO); display.fillRect(x+16,y+12,3,6,NEGRO);
      break;
    case 8: // presion
      display.drawCircle(x+10,y+10,8,NEGRO);
      display.fillRect(x+9,y+6,2,8,NEGRO);
      break;
    case 9: // rocio
      display.fillCircle(x+10,y+12,5,NEGRO); display.fillRect(x+10,y+4,2,6,NEGRO);
      break;
    case 10: // uv sol
      display.fillCircle(x+10,y+10,5,NEGRO);
      for(int i=0;i<8;i++){ float a=i*3.14159/4; int x1=x+10+cos(a)*7; int y1=y+10+sin(a)*7; int x2=x+10+cos(a)*10; int y2=y+10+sin(a)*10; display.drawLine(x1,y1,x2,y2,NEGRO); }
      break;
    case 11: // amanecer
      display.fillCircle(x+10,y+14,8,NEGRO); display.fillRect(x,y+14,20,4,BLANCO); display.fillRect(x,y+14,20,2,NEGRO);
      display.drawLine(x+10,y+4,x+14,y+8,NEGRO); display.drawLine(x+14,y+8,x+10,y+8,NEGRO);
      break;
    case 12: // anochecer
      display.fillCircle(x+10,y+14,8,NEGRO); display.fillRect(x,y+14,20,4,BLANCO); display.fillRect(x,y+14,20,2,NEGRO);
      display.drawLine(x+10,y+4,x+6,y+8,NEGRO); display.drawLine(x+6,y+8,x+10,y+8,NEGRO);
      break;
    case 13: // sol horas
      display.drawCircle(x+10,y+12,8,NEGRO); display.drawLine(x+10,y+12,x+16,y+12,NEGRO);
      break;
    case 14: // estado / lluvia prob
      display.fillCircle(x+4,y+8,4,NEGRO); display.fillCircle(x+10,y+6,5,NEGRO); display.fillRect(x+4,y+10,12,4,NEGRO);
      break;
  }
}

void lineaDatoIcon(int icono,int x,int y,const char* label,const char* valor){
  miniIcono(icono,x,y,20);
  char buf[80]; snprintf(buf,sizeof(buf),"%s: %s", label, valor);
  txtSimple(buf, x+28, y+2, 2, false);
}

void dibujarDetalle(int idx){
  display.fillScreen(BLANCO);
  dibujarMarcoFino();
  int l = (cfg.lang>=0 && cfg.lang<=5)?cfg.lang:0;
  time_t ahora=time(nullptr); struct tm ti; localtime_r(&ahora,&ti);
  // titulos HOY y dias
  const char* TIT_HOY[6]={"HOY","TODAY","HOJE","AUJ.","OGGI","HEUTE"};
  const char* dcor[6][7] = {{"Dom","Lun","Mar","Mie","Jue","Vie","Sab"},{"Sun","Mon","Tue","Wed","Thu","Fri","Sat"},{"Dom","Seg","Ter","Qua","Qui","Sex","Sab"},{"Dim","Lun","Mar","Mer","Jeu","Ven","Sam"},{"Dom","Lun","Mar","Mer","Gio","Ven","Sab"},{"Son","Mon","Die","Mit","Don","Fre","Sam"}};
  char titulo[32];
  if(idx==0) snprintf(titulo,sizeof(titulo),"%s", TIT_HOY[l]);
  else {
    time_t t=ahora+86400L*idx; struct tm tf; localtime_r(&t,&tf);
    snprintf(titulo,sizeof(titulo),"%s", dcor[l][tf.tm_wday]);
  }
  // Dia a la izquierda para dejar icono mas visible, HOY mas grande
  int sizeTit = (idx==0)?5:4;
  if(iconoLunaVisible) dibujarLunaMenguante(32,18,8);   // lunita de suspension (arriba izquierda)
  txtSimple(titulo, 56, 14, sizeTit, true);              // titulo desplazado a la derecha de la luna
  dibujarBateria(700, 10, nivelBateria, cargando);        // bateria con su % (arriba derecha)
  // icono centrado y subido un poco
  int iconCx = 400; int iconCy = 70;
  if(idx==0) dibujarIcono(iconoDe(codeAhora), iconCx, iconCy, 52);
  else dibujarIcono(iconoDe(dias[idx].code), iconCx, iconCy, 52);
  txtCentrado(textoDe(idx==0?codeAhora:dias[idx].code), 400, iconCy+62, 2, true);

  // etiquetas traducidas completas (solo idioma config)
  const char* L_TEMP[6]={"Temperatura","Temperature","Temperatura","Temperature","Temperatura","Temperatur"};
  const char* L_SENS[6]={"Sensacion","Feels like","Sensacao","Ressenti","Percepita","Gefuehlt"};
  const char* L_HUM[6]={"Humedad","Humidity","Umidade","Humidite","Umidita","Feuchte"};
  const char* L_VIENTO[6]={"Viento","Wind","Vento","Vent","Vento","Wind"};
  const char* L_RACHA[6]={"Racha","Gust","Rajada","Rafale","Raffica","Boe"};
  const char* L_DIR[6]={"Direccion","Direction","Direcao","Direction","Direzione","Richtung"};
  const char* L_NUBES[6]={"Nubes","Clouds","Nuvens","Nuages","Nuvole","Wolken"};
  const char* L_PREC[6]={"Precipitacion","Precipitation","Precipitacao","Precipitation","Precipitazione","Niederschlag"};
  const char* L_PROB[6]={"Prob. lluvia","Rain prob.","Prob. chuva","Prob. pluie","Prob. pioggia","Regen-Wahrs."};
  const char* L_PRES[6]={"Presion mar","Sea pressure","Pressao mar","Pression mer","Pressione mare","Luftdruck Meer"};
  const char* L_PRES_SUP[6]={"Presion sup.","Surface pres.","Pressao sup.","Pression surf.","Press. sup.","Druck Boden"};
  const char* L_ROCIO[6]={"Rocio","Dew point","Orvalho","Rosee","Rugiada","Taupunkt"};
  const char* L_UV[6]={"Indice UV","UV index","Indice UV","Indice UV","Indice UV","UV Index"};
  const char* L_SALIDA[6]={"Amanecer","Sunrise","Nascer do sol","Lever soleil","Alba","Sonnenaufgang"};
  const char* L_PUESTA[6]={"Anochecer","Sunset","Por do sol","Coucher soleil","Tramonto","Sonnenuntergang"};
  const char* L_SOL_H[6]={"Horas sol","Sunshine","Horas sol","Ensoleillement","Ore sole","Sonnenschein"};
  const char* L_LLUVIA[6]={"Lluvia","Rain","Chuva","Pluie","Pioggia","Regen"};
  const char* L_CHUB[6]={"Chubascos","Showers","Aguaceiros","Averses","Rovesci","Schauer"};
  const char* L_NIEVE[6]={"Nieve","Snow","Neve","Neige","Neve","Schnee"};

  char v[40];
  int col1x=18; int col2x=410; int y0=165; int lh=32;
  int y= y0;
  bool esF = (cfg.uni==1);
  char unitT[3]; strcpy(unitT, esF?"F":"C");
  char unitV[6]; strcpy(unitV, esF?"mph":"km/h");

  if(idx==0){
    int tShow = esF? round(tempAhora*9.0/5.0+32): tempAhora;
    int sShow = esF? round(sensacion*9.0/5.0+32): sensacion;
    int vShow = esF? round(viento*0.621371): viento;
    int rShow = esF? round(currExt.racha*0.621371): currExt.racha;
    float rocioShow = esF? currExt.rocio*9.0/5.0+32 : currExt.rocio;
    snprintf(v,sizeof(v),"%d %s", tShow, unitT); lineaDatoIcon(0,col1x,y,L_TEMP[l],v); y+=lh;
    snprintf(v,sizeof(v),"%d %s", sShow, unitT); lineaDatoIcon(1,col1x,y,L_SENS[l],v); y+=lh;
    snprintf(v,sizeof(v),"%d %%", humedad); lineaDatoIcon(2,col1x,y,L_HUM[l],v); y+=lh;
    snprintf(v,sizeof(v),"%d %s", vShow, unitV); lineaDatoIcon(3,col1x,y,L_VIENTO[l],v); y+=lh;
    snprintf(v,sizeof(v),"%d %s", rShow, unitV); lineaDatoIcon(4,col1x,y,L_RACHA[l],v); y+=lh;
    snprintf(v,sizeof(v),"%d deg", currExt.dirViento); lineaDatoIcon(5,col1x,y,L_DIR[l],v); y+=lh;
    snprintf(v,sizeof(v),"%d %%", currExt.cloud); lineaDatoIcon(6,col1x,y,L_NUBES[l],v); y+=lh;
    snprintf(v,sizeof(v),"%.1f mm", currExt.precip); lineaDatoIcon(7,col1x,y,L_PREC[l],v); y+=lh;

    y=y0;
    snprintf(v,sizeof(v),"%.0f hPa", currExt.pres); lineaDatoIcon(8,col2x,y,L_PRES[l],v); y+=lh;
    snprintf(v,sizeof(v),"%.0f hPa", currExt.presSea); lineaDatoIcon(8,col2x,y,L_PRES_SUP[l],v); y+=lh;
    snprintf(v,sizeof(v),"%.0f %s", rocioShow, unitT); lineaDatoIcon(9,col2x,y,L_ROCIO[l],v); y+=lh;
    snprintf(v,sizeof(v),"%.1f", currExt.uv); lineaDatoIcon(10,col2x,y,L_UV[l],v); y+=lh;
    snprintf(v,sizeof(v),"%.1f mm", currExt.rain); lineaDatoIcon(7,col2x,y,L_LLUVIA[l],v); y+=lh;
    snprintf(v,sizeof(v),"%.1f mm", currExt.shower); lineaDatoIcon(7,col2x,y,L_CHUB[l],v); y+=lh;
    snprintf(v,sizeof(v),"%.1f cm", currExt.snow); lineaDatoIcon(14,col2x,y,L_NIEVE[l],v); y+=lh;
  } else {
    Dia &d = dias[idx];
    int tmaxS = esF? round(d.tmax*9.0/5.0+32): d.tmax; int tminS = esF? round(d.tmin*9.0/5.0+32): d.tmin;
    int tmaxApS = esF? round(d.tmaxAp*9.0/5.0+32): d.tmaxAp; int tminApS = esF? round(d.tminAp*9.0/5.0+32): d.tminAp;
    int vMaxS = esF? round(d.vientoMax*0.621371): d.vientoMax; int rMaxS = esF? round(d.rachaMax*0.621371): d.rachaMax;
    snprintf(v,sizeof(v),"%d / %d %s", tmaxS, tminS, unitT); lineaDatoIcon(0,col1x,y,L_TEMP[l],v); y+=lh;
    snprintf(v,sizeof(v),"%d / %d %s", tmaxApS, tminApS, unitT); lineaDatoIcon(1,col1x,y,L_SENS[l],v); y+=lh;
    snprintf(v,sizeof(v),"%d %%", d.lluvia); lineaDatoIcon(14,col1x,y,L_PROB[l],v); y+=lh;
    snprintf(v,sizeof(v),"%.1f mm", d.precipSum); lineaDatoIcon(7,col1x,y,L_PREC[l],v); y+=lh;
    snprintf(v,sizeof(v),"%.1f mm", d.rainSum); lineaDatoIcon(7,col1x,y,L_LLUVIA[l],v); y+=lh;
    snprintf(v,sizeof(v),"%.1f mm", d.showerSum); lineaDatoIcon(7,col1x,y,L_CHUB[l],v); y+=lh;
    snprintf(v,sizeof(v),"%.1f cm", d.snowSum); lineaDatoIcon(14,col1x,y,L_NIEVE[l],v); y+=lh;
    snprintf(v,sizeof(v),"%d", d.uvMax); lineaDatoIcon(10,col1x,y,L_UV[l],v); y+=lh;

    y=y0;
    snprintf(v,sizeof(v),"%d %s", vMaxS, unitV); lineaDatoIcon(3,col2x,y,L_VIENTO[l],v); y+=lh;
    snprintf(v,sizeof(v),"%d %s", rMaxS, unitV); lineaDatoIcon(4,col2x,y,L_RACHA[l],v); y+=lh;
    snprintf(v,sizeof(v),"%d deg", d.dirDom); lineaDatoIcon(5,col2x,y,L_DIR[l],v); y+=lh;
    snprintf(v,sizeof(v),"%d min", d.solMin); lineaDatoIcon(13,col2x,y,L_SOL_H[l],v); y+=lh;
    char sr[12]; strncpy(sr, d.sunrise.c_str()+11,5); sr[5]=0; lineaDatoIcon(11,col2x,y,L_SALIDA[l],sr); y+=lh;
    char ss[12]; strncpy(ss, d.sunset.c_str()+11,5); ss[5]=0; lineaDatoIcon(12,col2x,y,L_PUESTA[l],ss); y+=lh;
  }
  const char* t_tap[6] = {"Toca para volver - Desliza para navegar","Tap to return - Swipe to navigate","Toque para voltar - Deslize","Toucher retour - Glisser","Tocca per tornare - Scorri","Tippen zurueck - Wischen"};
  txtCentrado(t_tap[l], 400, 450, 2, false);
  refrescar();
}

// ================= ASTRO CALCULADO EN EL APARATO (Sol, Luna, planetas, constelaciones) =================
// Nada de texto fijo: Luna, planetas y constelaciones se calculan con efemerides a partir de la hora y tu ubicacion.
// ===== CALCULO ASTRONOMICO LOCAL (efemerides de baja precision, P. Schlyter) =====
// Precision: Sol/planetas ~1-2 minutos de arco, Luna ~0.1-0.2 grados (suficiente para horas al minuto y visibilidad)
#define AC_DEG 0.017453292519943295
static double ac_rev(double x){ x=fmod(x,360.0); if(x<0) x+=360.0; return x; }
static double ac_dayNum(double unixT){ return unixT/86400.0 - 10956.0; }   // dias desde 1999-12-31 0h UT
static void ac_eclToEq(double xg,double yg,double zg,double d,double &ra,double &dec){
  double ecl=(23.4393-3.563E-7*d)*AC_DEG;
  double ye=yg*cos(ecl)-zg*sin(ecl), ze=yg*sin(ecl)+zg*cos(ecl);
  ra=ac_rev(atan2(ye,xg)/AC_DEG); dec=atan2(ze,sqrt(xg*xg+ye*ye))/AC_DEG;
}
static double ac_kepler(double M,double e){          // M en grados -> E en grados
  double E=M+e/AC_DEG*sin(M*AC_DEG)*(1.0+e*cos(M*AC_DEG));
  for(int k=0;k<6;k++){ double dE=(E-e/AC_DEG*sin(E*AC_DEG)-M)/(1.0-e*cos(E*AC_DEG)); E-=dE; if(fabs(dE)<1e-6) break; }
  return E;
}
// Sol: longitud ecliptica, distancia (UA), RA/Dec
static void ac_sun(double d,double &lon,double &r,double &ra,double &dec){
  double w=282.9404+4.70935E-5*d, e=0.016709-1.151E-9*d, M=ac_rev(356.0470+0.9856002585*d);
  double E=ac_kepler(M,e);
  double xv=cos(E*AC_DEG)-e, yv=sqrt(1.0-e*e)*sin(E*AC_DEG);
  r=sqrt(xv*xv+yv*yv); lon=ac_rev(atan2(yv,xv)/AC_DEG+w);
  ac_eclToEq(r*cos(lon*AC_DEG), r*sin(lon*AC_DEG), 0.0, d, ra, dec);
}
// Luna: longitud/latitud ecliptica geocentrica, RA/Dec (con las perturbaciones principales)
static void ac_moon(double d,double &lon,double &lat,double &ra,double &dec){
  double N=ac_rev(125.1228-0.0529538083*d), i=5.1454, w=ac_rev(318.0634+0.1643573223*d), a=60.2666, e=0.054900, M=ac_rev(115.3654+13.0649929509*d);
  double E=ac_kepler(M,e);
  double xv=a*(cos(E*AC_DEG)-e), yv=a*sqrt(1.0-e*e)*sin(E*AC_DEG);
  double v=atan2(yv,xv)/AC_DEG, r=sqrt(xv*xv+yv*yv);
  double vw=(v+w)*AC_DEG, Nr=N*AC_DEG, ir=i*AC_DEG;
  double xg=r*(cos(Nr)*cos(vw)-sin(Nr)*sin(vw)*cos(ir)), yg=r*(sin(Nr)*cos(vw)+cos(Nr)*sin(vw)*cos(ir)), zg=r*sin(vw)*sin(ir);
  double lo=atan2(yg,xg)/AC_DEG, la=atan2(zg,sqrt(xg*xg+yg*yg))/AC_DEG;
  double Ms=ac_rev(356.0470+0.9856002585*d), ws=282.9404+4.70935E-5*d;
  double Ls=ac_rev(Ms+ws), Lm=ac_rev(M+w+N), D=ac_rev(Lm-Ls), F=ac_rev(Lm-N);
  double Mr=M*AC_DEG, Msr=Ms*AC_DEG, Dr=D*AC_DEG, Fr=F*AC_DEG;
  lo += -1.274*sin(Mr-2*Dr) +0.658*sin(2*Dr) -0.186*sin(Msr) -0.059*sin(2*Mr-2*Dr) -0.057*sin(Mr-2*Dr+Msr) +0.053*sin(Mr+2*Dr)
        +0.046*sin(2*Dr-Msr) +0.041*sin(Mr-Msr) -0.035*sin(Dr) -0.031*sin(Mr+Msr) -0.015*sin(2*Fr-2*Dr) +0.011*sin(Mr-4*Dr);
  la += -0.173*sin(Fr-2*Dr) -0.055*sin(Mr-Fr-2*Dr) -0.046*sin(Mr+Fr-2*Dr) +0.033*sin(Fr+2*Dr) +0.017*sin(2*Mr+Fr);
  r  += -0.58*cos(Mr-2*Dr) -0.46*cos(2*Dr);
  lon=ac_rev(lo); lat=la;
  double lr=lon*AC_DEG, br=lat*AC_DEG;
  ac_eclToEq(r*cos(lr)*cos(br), r*sin(lr)*cos(br), r*sin(br), d, ra, dec);
}
// Planetas: 0 Mercurio, 1 Venus, 2 Marte, 3 Jupiter, 4 Saturno  -> RA/Dec geocentricas
static void ac_planet(int idx,double d,double &ra,double &dec){
  static const double EL[5][12]={
   {48.3313,3.24587E-5, 7.0047,5.00E-8,  29.1241,1.01444E-5, 0.387098,0, 0.205635,5.59E-10,  168.6562,4.0923344368},
   {76.6799,2.46590E-5, 3.3946,2.75E-8,  54.8910,1.38374E-5, 0.723330,0, 0.006773,-1.302E-9,  48.0052,1.6021302244},
   {49.5574,2.11081E-5, 1.8497,-1.78E-8, 286.5016,2.92961E-5,1.523688,0, 0.093405,2.516E-9,   18.6021,0.5240207766},
   {100.4542,2.76854E-5,1.3030,-1.557E-7,273.8777,1.64505E-5,5.20256,0,  0.048498,4.469E-9,   19.8950,0.0830853001},
   {113.6634,2.38980E-5,2.4886,-1.081E-7,339.3939,2.97661E-5,9.55475,0,  0.055546,-9.499E-9,  316.9670,0.0334442282}};
  const double* p=EL[idx];
  double N=p[0]+p[1]*d, i=p[2]+p[3]*d, w=p[4]+p[5]*d, a=p[6], e=p[8]+p[9]*d, M=ac_rev(p[10]+p[11]*d);
  double E=ac_kepler(M,e);
  double xv=a*(cos(E*AC_DEG)-e), yv=a*sqrt(1.0-e*e)*sin(E*AC_DEG);
  double v=atan2(yv,xv)/AC_DEG, r=sqrt(xv*xv+yv*yv);
  double vw=(v+w)*AC_DEG, Nr=N*AC_DEG, ir=i*AC_DEG;
  double xh=r*(cos(Nr)*cos(vw)-sin(Nr)*sin(vw)*cos(ir)), yh=r*(sin(Nr)*cos(vw)+cos(Nr)*sin(vw)*cos(ir)), zh=r*sin(vw)*sin(ir);
  if(idx>=3){   // perturbaciones Jupiter-Saturno
    double Mj=ac_rev(19.8950+0.0830853001*d)*AC_DEG, Ms=ac_rev(316.9670+0.0334442282*d)*AC_DEG;
    double lo=atan2(yh,xh)/AC_DEG, la=atan2(zh,sqrt(xh*xh+yh*yh))/AC_DEG;
    if(idx==3){
      lo += -0.332*sin(2*Mj-5*Ms-67.6*AC_DEG) -0.056*sin(2*Mj-2*Ms+21*AC_DEG) +0.042*sin(3*Mj-5*Ms+21*AC_DEG) -0.036*sin(Mj-2*Ms)
            +0.022*cos(Mj-Ms) +0.023*sin(2*Mj-3*Ms+52*AC_DEG) -0.016*sin(Mj-5*Ms-69*AC_DEG);
    } else {
      lo += +0.812*sin(2*Mj-5*Ms-67.6*AC_DEG) -0.229*cos(2*Mj-4*Ms-2*AC_DEG) +0.119*sin(Mj-2*Ms-3*AC_DEG) +0.046*sin(2*Mj-6*Ms-69*AC_DEG) +0.014*sin(Mj-3*Ms+32*AC_DEG);
      la += -0.020*cos(2*Mj-4*Ms-2*AC_DEG) +0.018*sin(2*Mj-6*Ms-49*AC_DEG);
    }
    double lr=lo*AC_DEG, br=la*AC_DEG;
    xh=r*cos(lr)*cos(br); yh=r*sin(lr)*cos(br); zh=r*sin(br);
  }
  double sl,sr,sra,sdec; ac_sun(d,sl,sr,sra,sdec);
  double xs=sr*cos(sl*AC_DEG), ys=sr*sin(sl*AC_DEG);
  ac_eclToEq(xh+xs, yh+ys, zh, d, ra, dec);
}
// Altura y acimut (grados; acimut desde el Norte hacia el Este) para un observador (lat, lon Este positiva)
static void ac_altaz(double ra,double dec,double unixT,double latO,double lonO,double &alt,double &az){
  double jd=unixT/86400.0+2440587.5;
  double lst=ac_rev(280.46061837+360.98564736629*(jd-2451545.0)+lonO);
  double H=(lst-ra)*AC_DEG, dc=dec*AC_DEG, ph=latO*AC_DEG;
  double sa=sin(dc)*sin(ph)+cos(dc)*cos(ph)*cos(H);
  double al=asin(sa);
  double y=-cos(dc)*sin(H), x=sin(dc)-sin(al)*sin(ph);   // sinA*cos(alt)*cos(lat)... (proporcional)
  alt=al/AC_DEG; az=ac_rev(atan2(y, x/cos(ph))/AC_DEG);
}
static double ac_sunAlt(double unixT,double latO,double lonO){
  double d=ac_dayNum(unixT),l,r,ra,dec,alt,az; ac_sun(d,l,r,ra,dec); ac_altaz(ra,dec,unixT,latO,lonO,alt,az); return alt;
}
static double ac_moonAlt(double unixT,double latO,double lonO){
  double d=ac_dayNum(unixT),lo,la,ra,dec,alt,az; ac_moon(d,lo,la,ra,dec); ac_altaz(ra,dec,unixT,latO,lonO,alt,az); return alt;
}
// Elongacion Luna-Sol (0 = nueva, 180 = llena), en grados [0,360)
static double ac_elong(double unixT){
  double d=ac_dayNum(unixT),sl,sr,sra,sdec,ml,mb,mra,mdec; ac_sun(d,sl,sr,sra,sdec); ac_moon(d,ml,mb,mra,mdec); return ac_rev(ml-sl);
}
// Salida y puesta del Sol (body=0, umbral -0.833) o la Luna (body=1, umbral +0.125) entre t0 y t0+86400. 0 si no hay.
static void ac_riseset(int body,double t0,double latO,double lonO,double &rise,double &set){
  const double h0 = body==0 ? -0.833 : 0.125; const double step = body==0 ? 900.0 : 1200.0;
  rise=0; set=0;
  double tPrev=t0, aPrev=(body==0?ac_sunAlt(tPrev,latO,lonO):ac_moonAlt(tPrev,latO,lonO))-h0;
  for(double t=t0+step; t<=t0+86400.0+1; t+=step){
    double a=(body==0?ac_sunAlt(t,latO,lonO):ac_moonAlt(t,latO,lonO))-h0;
    if(aPrev<0 && a>=0 && rise==0) rise = tPrev + step*(-aPrev)/(a-aPrev);
    if(aPrev>=0 && a<0 && set==0)  set  = tPrev + step*( aPrev)/(aPrev-a);
    tPrev=t; aPrev=a;
  }
}
// Version con umbral personalizado para crepusculos
static void ac_riseset_h0(double t0,double latO,double lonO,double h0,double &rise,double &set){
  const double step=900.0;
  rise=0; set=0;
  double tPrev=t0, aPrev=ac_sunAlt(tPrev,latO,lonO)-h0;
  for(double t=t0+step; t<=t0+86400.0+1; t+=step){
    double a=ac_sunAlt(t,latO,lonO)-h0;
    if(aPrev<0 && a>=0 && rise==0) rise = tPrev + step*(-aPrev)/(a-aPrev);
    if(aPrev>=0 && a<0 && set==0)  set  = tPrev + step*( aPrev)/(aPrev-a);
    tPrev=t; aPrev=a;
  }
}
static void ac_sunAltAz(double unixT,double latO,double lonO,double &alt,double &az){
  double d=ac_dayNum(unixT),l,r,ra,dec; ac_sun(d,l,r,ra,dec); ac_altaz(ra,dec,unixT,latO,lonO,alt,az);
}
static const char* ac_brujula(double az){
  if(az<11.25) return "N"; if(az<33.75) return "NNE"; if(az<56.25) return "NE"; if(az<78.75) return "ENE";
  if(az<101.25) return "E"; if(az<123.75) return "ESE"; if(az<146.25) return "SE"; if(az<168.75) return "SSE";
  if(az<191.25) return "S"; if(az<213.75) return "SSO"; if(az<236.25) return "SO"; if(az<258.75) return "OSO";
  if(az<281.25) return "O"; if(az<303.75) return "ONO"; if(az<326.25) return "NO"; if(az<348.75) return "NNO"; return "N";
}

// Proximo instante (despues de t0) en que la elongacion alcanza 'objetivo' (0 nueva, 180 llena). 0 si no se encuentra en 32 dias.
static double ac_nextPhase(double t0,double objetivo){
  const double step=6*3600.0;
  double tPrev=t0, gPrev=ac_rev(ac_elong(tPrev)-objetivo+180.0)-180.0;
  for(double t=t0+step; t<=t0+32*86400.0; t+=step){
    double g=ac_rev(ac_elong(t)-objetivo+180.0)-180.0;
    if(gPrev<0 && g>=0 && fabs(g-gPrev)<90.0){
      double lo=tPrev, hi=t; for(int k=0;k<24;k++){ double m=0.5*(lo+hi); double gm=ac_rev(ac_elong(m)-objetivo+180.0)-180.0; if(gm<0) lo=m; else hi=m; }
      return 0.5*(lo+hi);
    }
    tPrev=t; gPrev=g;
  }
  return 0;
}
// Distancia sobre la superficie (km) entre dos puntos lat/lon (grados)
static double ac_distKm(double la1,double lo1,double la2,double lo2){
  double p1=la1*AC_DEG,p2=la2*AC_DEG,dl=(lo2-lo1)*AC_DEG,dp=p2-p1;
  double a=sin(dp/2)*sin(dp/2)+cos(p1)*cos(p2)*sin(dl/2)*sin(dl/2);
  return 2.0*6371.0*atan2(sqrt(a),sqrt(1.0-a));
}

double obsLat(){ return cfg.valida ? (double)cfg.lat : 42.4627; }
double obsLon(){ return cfg.valida ? (double)cfg.lon : -2.4449; }
bool astroHoraOk(){ return time(nullptr) >= 1700000000; }
static String hmDesdeUnix(double t){ if(t<=0) return String("--:--"); time_t tt=(time_t)(t+30); struct tm x; localtime_r(&tt,&x); char b[8]; snprintf(b,sizeof(b),"%02d:%02d",x.tm_hour,x.tm_min); return String(b); }
int hmAMin(const String& s){ if(s.length()<5 || s[2]!=':') return -1; return s.substring(0,2).toInt()*60 + s.substring(3,5).toInt(); }
String minAHM(int m){ m=((m%1440)+1440)%1440; char b[8]; snprintf(b,sizeof(b),"%02d:%02d",m/60,m%60); return String(b); }

// ---- Luna (calculada al momento) ----
bool lunaOk=false; double diasLlena=-1, diasNueva=-1; float lunaMes[30]; static time_t lunaCalcT=0;
void calcularAstroLocal(){
  time_t ahoraT=time(nullptr);
  if(ahoraT<1700000000){ lunaOk=false; return; }          // sin hora real no se calcula (ni se inventa) nada
  if(lunaOk && lunaCalcT && (ahoraT-lunaCalcT)<300 && (ahoraT-lunaCalcT)>=0) return;
  int f0=getCpuFrequencyMhz(); setCpuFrequencyMhz(240);
  double t=(double)ahoraT, la=obsLat(), lo=obsLon();
  double el=ac_elong(t); faseLuna=(float)(el/360.0); iluminacionLuna=(int)floor((1.0-cos(el*AC_DEG))/2.0*100.0+0.5);
  double tl=ac_nextPhase(t,180.0), tn=ac_nextPhase(t,0.0);
  diasLlena = tl>0 ? (tl-t)/86400.0 : -1; diasNueva = tn>0 ? (tn-t)/86400.0 : -1;
  struct tm lt; localtime_r(&ahoraT,&lt); lt.tm_hour=0; lt.tm_min=0; lt.tm_sec=0; double t0=(double)mktime(&lt);
  double ri,se; ac_riseset(1,t0,la,lo,ri,se); horaSalidaLuna=hmDesdeUnix(ri); horaPuestaLuna=hmDesdeUnix(se);
  // Sol: solo si no llegaron de internet
  if(horaSalidaSol=="--:--" || horaPuestaSol=="--:--"){
    double sr,ss; ac_riseset(0,t0,la,lo,sr,ss);
    if(sr>0) horaSalidaSol=hmDesdeUnix(sr); if(ss>0) horaPuestaSol=hmDesdeUnix(ss);
    if(sr>0 && ss>sr && duracionDiaHoras<=0) duracionDiaHoras=(float)((ss-sr)/3600.0);
  }
  for(int i=0;i<30;i++){ double e=ac_elong(t+i*86400.0); lunaMes[i]=(float)((1.0-cos(e*AC_DEG))/2.0); }
  lunaOk=true; lunaCalcT=ahoraT; setCpuFrequencyMhz(f0);
}

// ---- Cielo de esta noche: planetas y constelaciones sobre el horizonte ----
struct Cons { float ra; float dec; const char* n[6]; };   // centro aproximado de cada constelacion (RA en horas, Dec en grados)
static const Cons CONS[] = {
 {5.6f,   0.0f,{"Orion","Orion","Orion","Orion","Orione","Orion"}},
 {4.7f,  16.0f,{"Tauro","Taurus","Touro","Taureau","Toro","Stier"}},
 {7.0f,  22.0f,{"Geminis","Gemini","Gemeos","Gemeaux","Gemelli","Zwillinge"}},
 {10.7f, 13.0f,{"Leo","Leo","Leao","Lion","Leone","Loewe"}},
 {13.2f, -4.0f,{"Virgo","Virgo","Virgem","Vierge","Vergine","Jungfrau"}},
 {16.9f,-27.0f,{"Escorpio","Scorpius","Escorpiao","Scorpion","Scorpione","Skorpion"}},
 {19.0f,-28.0f,{"Sagitario","Sagittarius","Sagitario","Sagittaire","Sagittario","Schuetze"}},
 {21.0f,-18.0f,{"Capricornio","Capricornus","Capricornio","Capricorne","Capricorno","Steinbock"}},
 {22.3f,-11.0f,{"Acuario","Aquarius","Aquario","Verseau","Acquario","Wassermann"}},
 {0.5f,  10.0f,{"Piscis","Pisces","Peixes","Poissons","Pesci","Fische"}},
 {2.6f,  20.0f,{"Aries","Aries","Aries","Belier","Ariete","Widder"}},
 {11.3f, 56.0f,{"Osa Mayor","Ursa Major","Ursa Maior","Grande Ourse","Orsa Maggiore","Grosser Baer"}},
 {15.0f, 78.0f,{"Osa Menor","Ursa Minor","Ursa Menor","Petite Ourse","Orsa Minore","Kleiner Baer"}},
 {1.0f,  60.0f,{"Casiopea","Cassiopeia","Cassiopeia","Cassiopee","Cassiopea","Kassiopeia"}},
 {20.6f, 42.0f,{"Cisne","Cygnus","Cisne","Cygne","Cigno","Schwan"}},
 {18.85f,36.0f,{"Lira","Lyra","Lira","Lyre","Lira","Leier"}},
 {19.7f,  3.0f,{"Aguila","Aquila","Aguia","Aigle","Aquila","Adler"}},
 {17.4f, 30.0f,{"Hercules","Hercules","Hercules","Hercule","Ercole","Herkules"}},
 {14.7f, 31.0f,{"Boyero","Bootes","Boieiro","Bouvier","Boote","Baerenhueter"}},
 {3.2f,  45.0f,{"Perseo","Perseus","Perseu","Persee","Perseo","Perseus"}},
 {5.2f,  42.0f,{"Auriga","Auriga","Auriga","Cocher","Auriga","Fuhrmann"}},
 {6.8f, -22.0f,{"Can Mayor","Canis Major","Cao Maior","Grand Chien","Cane Maggiore","Grosser Hund"}},
 {22.7f, 20.0f,{"Pegaso","Pegasus","Pegaso","Pegase","Pegaso","Pegasus"}},
 {0.8f,  38.0f,{"Andromeda","Andromeda","Andromeda","Andromede","Andromeda","Andromeda"}},
 {17.5f, 65.0f,{"Dragon","Draco","Dragao","Dragon","Drago","Drache"}},
 {22.0f, 70.0f,{"Cefeo","Cepheus","Cefeu","Cephee","Cefeo","Kepheus"}},
};
#define NCONS ((int)(sizeof(CONS)/sizeof(CONS[0])))
static const char* const PLN[6][5] = {
 {"Mercurio","Venus","Marte","Jupiter","Saturno"},{"Mercury","Venus","Mars","Jupiter","Saturn"},{"Mercurio","Venus","Marte","Jupiter","Saturno"},
 {"Mercure","Venus","Mars","Jupiter","Saturne"},{"Mercurio","Venere","Marte","Giove","Saturno"},{"Merkur","Venus","Mars","Jupiter","Saturn"}};
static const char* const BRUJ[6][8] = {
 {"N","NE","E","SE","S","SO","O","NO"},{"N","NE","E","SE","S","SW","W","NW"},{"N","NE","L","SE","S","SO","O","NO"},
 {"N","NE","E","SE","S","SO","O","NO"},{"N","NE","E","SE","S","SO","O","NO"},{"N","NO","O","SO","S","SW","W","NW"}};
struct CieloNoche { bool ok; time_t ref; int nPl; uint8_t pl[5]; int16_t plAlt[5]; int16_t plAz[5]; int nCon; uint8_t con[32]; int16_t conAlt[32]; };
CieloNoche cielo = {false,0,0,{0},{0},{0},0,{0},{0}}; static time_t cieloCalcT=0;
void calcularCielo(){
  time_t ahoraT=time(nullptr);
  if(ahoraT<1700000000){ cielo.ok=false; return; }
  if(cielo.ok && cieloCalcT && (ahoraT-cieloCalcT)<300 && (ahoraT-cieloCalcT)>=0) return;
  int f0=getCpuFrequencyMhz(); setCpuFrequencyMhz(240);
  double la=obsLat(), lo=obsLon(), t=(double)ahoraT, ref=t;
  if(ac_sunAlt(t,la,lo) >= -6.0){ for(int k=1;k<=144;k++){ double tk=t+k*600.0; if(ac_sunAlt(tk,la,lo) < -6.0){ ref=tk; break; } } }   // proxima hora en que el cielo esta oscuro
  cielo.ref=(time_t)ref; cielo.nPl=0; cielo.nCon=0;
  double d=ac_dayNum(ref);
  for(int i=0;i<5;i++){
    double ra,dec,alt,az; ac_planet(i,d,ra,dec); ac_altaz(ra,dec,ref,la,lo,alt,az);
    if(alt>=5.0){ int p=cielo.nPl++; while(p>0 && cielo.plAlt[p-1]<(int)alt){ cielo.pl[p]=cielo.pl[p-1]; cielo.plAlt[p]=cielo.plAlt[p-1]; cielo.plAz[p]=cielo.plAz[p-1]; p--; } cielo.pl[p]=i; cielo.plAlt[p]=(int16_t)alt; cielo.plAz[p]=(int16_t)az; }
  }
  for(int i=0;i<NCONS;i++){
    double alt,az; ac_altaz(CONS[i].ra*15.0,CONS[i].dec,ref,la,lo,alt,az);
    if(alt>=20.0){ int p=cielo.nCon++; while(p>0 && cielo.conAlt[p-1]<(int)alt){ cielo.con[p]=cielo.con[p-1]; cielo.conAlt[p]=cielo.conAlt[p-1]; p--; } cielo.con[p]=i; cielo.conAlt[p]=(int16_t)alt; }
  }
  cielo.ok=true; cieloCalcT=ahoraT; setCpuFrequencyMhz(f0);
}

// ================= PANTALLAS ASTRO + MENU =================
// Idiomas: 0=es 1=en 2=pt 3=fr 4=it 5=de
static const char* const A_SOL[6]   = {"SOL","SUN","SOL","SOLEIL","SOLE","SONNE"};
static const char* const A_LUNA[6]  = {"LUNA","MOON","LUA","LUNE","LUNA","MOND"};
static const char* const A_ESTR[6]  = {"ESTRELLAS","STARS","ESTRELAS","ETOILES","STELLE","STERNE"};
static const char* const A_LUZ[6]   = {"LUZ DEL DIA","DAYLIGHT","LUZ DO DIA","LUMIERE DU JOUR","LUCE DEL GIORNO","TAGESLICHT"};
static const char* const A_SALE[6]  = {"Sale","Rise","Nasce","Lever","Sorge","Aufgang"};
static const char* const A_PONE[6]  = {"Pone","Set","Poe","Coucher","Tramonta","Untergang"};
static const char* const A_DIA[6]   = {"Dia %.1fh","Day %.1fh","Dia %.1fh","Jour %.1fh","Giorno %.1fh","Tag %.1fh"};
static const char* const A_LUZP[6]  = {"%d%% luz","%d%% lit","%d%% luz","%d%% eclairee","%d%% luce","%d%% hell"};
static const char* const A_TRAY[6]  = {"TRAYECTORIA SOLAR HOY","SOLAR PATH TODAY","TRAJETORIA SOLAR HOJE","TRAJET DU SOLEIL AUJ.","PERCORSO SOLARE OGGI","SONNENBAHN HEUTE"};
static const char* const A_MEDIO[6] = {"Mediodia solar","Solar noon","Meio-dia solar","Midi solaire","Mezzogiorno solare","Sonnenhoechststand"};
static const char* const A_DURDIA[6]= {"Duracion del dia: %.1f horas","Day length: %.1f hours","Duracao do dia: %.1f horas","Duree du jour: %.1f heures","Durata del giorno: %.1f ore","Tageslaenge: %.1f Stunden"};
static const char* const A_DORADA[6]= {"Hora dorada: %s-%s y %s-%s","Golden hour: %s-%s and %s-%s","Hora dourada: %s-%s e %s-%s","Heure doree: %s-%s et %s-%s","Ora d'oro: %s-%s e %s-%s","Goldene Stunde: %s-%s und %s-%s"};
static const char* const A_TOCA[6]  = {"Toca para volver  -  Desliza para cambiar","Tap to go back  -  Swipe to change","Toque para voltar  -  Deslize para mudar","Toucher: retour  -  Glisser: changer","Tocca per tornare  -  Scorri per cambiare","Tippen: zurueck  -  Wischen: wechseln"};
static const char* const A_FASE[6][8] = {
  {"Nueva","Creciente","Cuarto crec.","Creciente","Llena","Menguante","Cuarto meng.","Menguante"},
  {"New","Waxing crescent","First quarter","Waxing gibbous","Full","Waning gibbous","Last quarter","Waning crescent"},
  {"Nova","Crescente","Quarto cresc.","Gibosa cresc.","Cheia","Gibosa mingu.","Quarto mingu.","Minguante"},
  {"Nouvelle","Croissant","Premier quartier","Gibbeuse croiss.","Pleine","Gibbeuse decr.","Dernier quartier","Decroissant"},
  {"Nuova","Crescente","Primo quarto","Gibbosa cresc.","Piena","Gibbosa calan.","Ultimo quarto","Calante"},
  {"Neumond","Sichel zun.","Erstes Viertel","Zunehm. 3/4","Vollmond","Abnehm. 3/4","Letztes Viertel","Sichel abn."}
};
static const char* const A_ILUM[6]  = {"%d%% iluminada","%d%% illuminated","%d%% iluminada","%d%% eclairee","%d%% illuminata","%d%% beleuchtet"};
static const char* const A_LLENA[6] = {"Llena en %.0f dias - Nueva en %.0f dias","Full in %.0f days - New in %.0f days","Cheia em %.0f dias - Nova em %.0f dias","Pleine dans %.0f j - Nouvelle dans %.0f j","Piena tra %.0f gg - Nuova tra %.0f gg","Voll in %.0f Tg. - Neu in %.0f Tg."};
static const char* const A_MES[6]   = {"Iluminacion proximos 30 dias","Illumination next 30 days","Iluminacao proximos 30 dias","Illumination 30 prochains jours","Illuminazione prossimi 30 giorni","Beleuchtung naechste 30 Tage"};
static const char* const A_CIELO[6] = {"CIELO DE ESTA NOCHE","TONIGHT'S SKY","CEU DESTA NOITE","CIEL DE CETTE NUIT","CIELO DI STANOTTE","HIMMEL HEUTE NACHT"};
static const char* const A_CALC[6]  = {"Calculado para las %02d:%02d","Calculated for %02d:%02d","Calculado para as %02d:%02d","Calcule pour %02d:%02d","Calcolato per le %02d:%02d","Berechnet fuer %02d:%02d"};
static const char* const A_CONSTV[6]= {"Constelaciones visibles:","Visible constellations:","Constelacoes visiveis:","Constellations visibles:","Costellazioni visibili:","Sichtbare Sternbilder:"};
static const char* const A_CONSP[6] = {"Const:","Const:","Const:","Const:","Cost:","Sternb:"};
static const char* const A_PLANETAS[6]={"Planetas:","Planets:","Planetas:","Planetes:","Pianeti:","Planeten:"};
static const char* const A_NINGUNO[6]={"ninguno visible","none visible","nenhum visivel","aucune visible","nessuno visibile","keiner sichtbar"};
static const char* const A_ALT[6]   = {"alt","alt","alt","haut.","alt","Hoehe"};
static const char* const A_ISSDIST[6]={"a %d km de ti","%d km from you","a %d km de si","a %d km de vous","a %d km da te","%d km entfernt"};
static const char* const A_ISSNOTA[6]={"Posicion en el momento de la descarga","Position at the time of download","Posicao no momento do download","Position au moment du telechargement","Posizione al momento del download","Position zum Zeitpunkt des Downloads"};
static const char* const A_NOHORA[6]= {"Sin hora sincronizada","Time not synced","Hora nao sincronizada","Heure non synchronisee","Ora non sincronizzata","Zeit nicht synchronisiert"};
static const char* const A_NOCHE[6] = {"Noche","Night","Noite","Nuit","Notte","Nacht"};
static const char* const A_AHORA[6] = {"Ahora","Now","Agora","Maint.","Ora","Jetzt"};
static const char* const A_BAJO_H[6] = {"Bajo horizonte","Below horiz.","Abaixo horiz.","Sous horizon","Sotto orizz.","Unter Horiz."};
static const char* const A_CIVIL[6] = {"Civil","Civil","Civil","Civil","Civile","Buergerl."};
static const char* const A_NAUT[6] = {"Naut.","Naut.","Naut.","Naut.","Naut.","Naut."};
static const char* const A_ASTRO_LBL[6] = {"Astro","Astro","Astro","Astro","Astro","Astro"};
static const char* const A_DIANOCHE[6] = {"Dia %.1fh / %s %.1fh","Day %.1fh / %s %.1fh","Dia %.1fh / %s %.1fh","Jour %.1fh / %s %.1fh","Giorno %.1fh / %s %.1fh","Tag %.1fh / %s %.1fh"};
static const char* const A_VSAYER[6] = {"%+0.0fm vs ayer","%+0.0fm vs yest.","%+0.0fm vs ontem","%+0.0fm vs hier","%+0.0fm vs ieri","%+0.0fm vs gest."};

// ---- Menu ----
static const char* const M_LBL[6][6] = {
  {"Tiempo","Astro","Actualizar datos","Buscar actualizaciones","Actualizar desde SD","Configuracion"},
  {"Weather","Astro","Update data","Check for updates","Update from SD","Settings"},
  {"Tempo","Astro","Atualizar dados","Procurar atualizacoes","Atualizar do SD","Configuracao"},
  {"Meteo","Astro","Actualiser donnees","Chercher mises a jour","Mise a jour depuis SD","Configuration"},
  {"Meteo","Astro","Aggiorna dati","Cerca aggiornamenti","Aggiorna da SD","Impostazioni"},
  {"Wetter","Astro","Daten aktualisieren","Nach Updates suchen","Update von SD","Einstellungen"}
};
static const char* const M_TIT[6] = {"MENU","MENU","MENU","MENU","MENU","MENU"};
// Pagina 1 del menu: casilla -> accion (0 tiempo, 1 astro, 2 actualizar datos, 3 buscar OTA, 4 SD, 5 configuracion, 6 CrossPoint, 7 Calendario)
static const int MENU_P0[6] = {0, 1, 6, 7, 11, 10};  // Tiempo, Astro, CrossPoint, Calendario, Avisos, Recuperar notas
// Pagina 2 del menu: casilla 0 -> 4 (Actualizar desde SD), casilla 1 -> 5 (Configuracion)

const unsigned char icon_crosspoint_80x80[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x0f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x00,
  0x00, 0x3f, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x03, 0xfc, 0x00,
  0x00, 0x7f, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xfc, 0x00,
  0x00, 0x7f, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x3f, 0xfe, 0x00,
  0x00, 0x7d, 0xff, 0x00, 0x00, 0x00, 0x00, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x7f, 0xe0, 0x00, 0x00, 0x07, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x1f, 0xf8, 0x00, 0x00, 0x1f, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x07, 0xfe, 0x00, 0x00, 0x7f, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x01, 0xff, 0x80, 0x01, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x00, 0x7f, 0xe0, 0x07, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x00, 0x1f, 0xf8, 0x1f, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x00, 0x07, 0xfe, 0x7f, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x00, 0x01, 0xff, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x00, 0x00, 0x7f, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x00, 0x00, 0x1f, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x00, 0x00, 0x07, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x00, 0x00, 0x07, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x00, 0x00, 0x07, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x00, 0x00, 0x07, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x00, 0x00, 0x07, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x00, 0x00, 0x07, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x00, 0x00, 0x07, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x00, 0x00, 0x07, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x00, 0x00, 0x07, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x00, 0x00, 0x07, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x00, 0x00, 0x07, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7c, 0x00, 0x00, 0x07, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7e, 0x00, 0x00, 0x07, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7f, 0x80, 0x00, 0x07, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7f, 0xe0, 0x00, 0x07, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7f, 0xf8, 0x00, 0x07, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7f, 0xfe, 0x00, 0x07, 0xff, 0xff, 0xff, 0xfe, 0x00,
  0x00, 0x7f, 0xff, 0xc0, 0x07, 0xff, 0xff, 0xff, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0xf0, 0x07, 0xff, 0xff, 0xfc, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0xfc, 0x07, 0xff, 0xff, 0xf0, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0x07, 0xff, 0xff, 0xc0, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xc7, 0xff, 0xff, 0x00, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xf7, 0xff, 0xfc, 0x00, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xf0, 0x00, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xc0, 0x00, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xff, 0xfc, 0x00, 0x00, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xff, 0xfc, 0x00, 0x00, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xfe, 0x7f, 0xc0, 0x00, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xf8, 0x1f, 0xf0, 0x00, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0xe0, 0x07, 0xfc, 0x00, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0xff, 0x80, 0x01, 0xff, 0x00, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0xfe, 0x00, 0x00, 0x7f, 0xc0, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0xf8, 0x00, 0x00, 0x1f, 0xf0, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0xe0, 0x00, 0x00, 0x07, 0xfc, 0x3e, 0x00,
  0x00, 0x7f, 0xff, 0x00, 0x00, 0x00, 0x00, 0xff, 0x3e, 0x00,
  0x00, 0x7f, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x3f, 0xfe, 0x00,
  0x00, 0x7f, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xfc, 0x00,
  0x00, 0x3f, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x03, 0xfc, 0x00,
  0x00, 0x0f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

// ---- Otra aplicacion (p.ej. CrossPoint) en el otro hueco OTA ----
static const char* const T_CP_ETQ[6]     = {"CrossPoint","CrossPoint","CrossPoint","CrossPoint","CrossPoint","CrossPoint"};
static const char* const T_CP_VACIO[6]   = {"Hueco vacio","Empty slot","Espaco vazio","Emplacement vide","Slot vuoto","Leerer Slot"};
static const char* const T_CP_IGUAL[6]   = {"Solo AstroWeather","Only AstroWeather","So AstroWeather","Que AstroWeather","Solo AstroWeather","Nur AstroWeather"};
static const char* const T_CP_NOAPP[6]   = {"No hay otra app","No other app","Sem outra app","Pas d'autre app","Nessuna altra app","Keine andere App"};
static const char* const T_CP_INSTALA[6] = {"Instala CrossPoint desde la SD","Install CrossPoint from SD","Instale o CrossPoint pelo SD","Installe CrossPoint depuis SD","Installa CrossPoint da SD","CrossPoint von SD installieren"};
static const char* const T_CP_MISMA[6]   = {"El otro hueco es esta misma app","Other slot is this same app","Outro slot e a mesma app","Autre slot = meme app","Altro slot = stessa app","Anderer Slot = gleiche App"};
static const char* const T_CP_ABRIENDO[6]= {"Abriendo...","Opening...","Abrindo...","Ouverture...","Apertura...","Oeffne..."};

// Lee el descriptor de una particion de aplicacion con esp_partition_read (sin usar mmap).
// Imagen ESP: cabecera 24 B + cabecera de segmento 8 B -> el esp_app_desc_t empieza en 0x20.
bool leerDescApp(const esp_partition_t* p, esp_app_desc_t* d){
  if(!p || !d) return false;
  uint8_t hdr[0x20 + sizeof(esp_app_desc_t)];
  esp_err_t e = esp_partition_read(p, 0, hdr, sizeof(hdr));
  if(e != ESP_OK){
    Serial.printf("leerDescApp: esp_partition_read(%s @0x%x) error %s\n", p->label, (unsigned)p->address, esp_err_to_name(e)); Serial.flush();
    return false;
  }
  if(hdr[0] != 0xE9){
    Serial.printf("leerDescApp: %s no empieza por 0xE9 (0x%02x)\n", p->label, hdr[0]); Serial.flush();
    return false;
  }
  memcpy(d, hdr + 0x20, sizeof(esp_app_desc_t));
  if(d->magic_word != ESP_APP_DESC_MAGIC_WORD){
    Serial.printf("leerDescApp: %s sin descriptor (magic 0x%08x)\n", p->label, (unsigned)d->magic_word); Serial.flush();
    return false;
  }
  return true;
}

// Lee nombre y version de la aplicacion del OTRO hueco. true si hay una imagen valida.
// esMia = true si es exactamente el mismo programa (mismo nombre y version) que el que esta corriendo.
bool otraAppInfo(char* nombre, size_t nn, char* version, size_t nv, bool* esMia){
  nombre[0]=0; version[0]=0; if(esMia) *esMia=false;
  const esp_partition_t* p = esp_ota_get_next_update_partition(NULL);
  if(!p) return false;
  esp_app_desc_t d;
  if(!leerDescApp(p, &d)) return false;
  strlcpy(nombre, d.project_name, nn);
  snprintf(version, nv, "%.11s %.5s", d.date, d.time);   // fecha y hora de compilacion de la otra app
  const esp_app_desc_t* yo = esp_app_get_description();
  if(esMia && yo) *esMia = (strcmp(d.project_name, yo->project_name)==0 && strcmp(d.version, yo->version)==0 &&
                            strcmp(d.date, yo->date)==0 && strcmp(d.time, yo->time)==0);
  return true;
}

// Aviso en las pantallas de instalacion: dice que aplicacion del otro hueco se va a sustituir
void dibujarAvisoSustituye(int y){
  char on[24], ov[24]; bool igual=false;
  if(otraAppInfo(on,sizeof(on),ov,sizeof(ov),&igual) && !igual){
    char w[72]; snprintf(w,sizeof(w),"Sustituira / Replaces: %s",ov);
    txtCentrado(w,400,y,2,false);
  }
}

void dibujarPuntosMenu(int pag){
  if(pag==0){ display.fillCircle(388,472,4,NEGRO); display.drawCircle(412,472,4,NEGRO); }
  else      { display.drawCircle(388,472,4,NEGRO); display.fillCircle(412,472,4,NEGRO); }
}

const unsigned char icon_pitido_80x80[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x3e, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x7e, 0x00, 0x00, 0x0c, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x00, 0x00, 0x0e, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x01, 0xfe, 0x00, 0x00, 0x1f, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x03, 0xfe, 0x00, 0x00, 0x1f, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x07, 0xfe, 0x00, 0x00, 0x0f, 0x80,
  0x00, 0x00, 0x00, 0x00, 0x1f, 0xfe, 0x00, 0x00, 0x07, 0xc0,
  0x00, 0x00, 0x00, 0x00, 0x3f, 0xfe, 0x00, 0x00, 0x03, 0xc0,
  0x00, 0x00, 0x00, 0x00, 0x7f, 0xfe, 0x00, 0x00, 0x01, 0xe0,
  0x00, 0x00, 0x00, 0x00, 0xff, 0xfe, 0x00, 0x00, 0x01, 0xf0,
  0x00, 0x00, 0x00, 0x01, 0xff, 0xfe, 0x00, 0x04, 0x00, 0xf0,
  0x00, 0x00, 0x00, 0x03, 0xff, 0xfe, 0x00, 0x0e, 0x00, 0xf0,
  0x00, 0x00, 0x00, 0x0f, 0xff, 0xfe, 0x00, 0x1e, 0x00, 0x78,
  0x00, 0x00, 0x00, 0x1f, 0xff, 0xfe, 0x00, 0x1f, 0x00, 0x78,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x0f, 0x80, 0x7c,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x07, 0x80, 0x3c,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x07, 0xc0, 0x3c,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x03, 0xc0, 0x3c,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x03, 0xc0, 0x3c,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x03, 0xc0, 0x1e,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x01, 0xe0, 0x1e,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x01, 0xe0, 0x1e,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x01, 0xe0, 0x1e,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x01, 0xe0, 0x1e,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x01, 0xe0, 0x1e,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x01, 0xe0, 0x1e,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x01, 0xe0, 0x1e,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x01, 0xe0, 0x1e,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x01, 0xe0, 0x1e,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x03, 0xc0, 0x1e,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x03, 0xc0, 0x3c,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x03, 0xc0, 0x3c,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x07, 0xc0, 0x3c,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x07, 0x80, 0x3c,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x0f, 0x80, 0x7c,
  0x00, 0x00, 0x00, 0x1f, 0xff, 0xfe, 0x00, 0x1f, 0x00, 0x78,
  0x00, 0x00, 0x00, 0x0f, 0xff, 0xfe, 0x00, 0x1e, 0x00, 0x78,
  0x00, 0x00, 0x00, 0x03, 0xff, 0xfe, 0x00, 0x0e, 0x00, 0xf0,
  0x00, 0x00, 0x00, 0x01, 0xff, 0xfe, 0x00, 0x04, 0x00, 0xf0,
  0x00, 0x00, 0x00, 0x00, 0xff, 0xfe, 0x00, 0x00, 0x01, 0xf0,
  0x00, 0x00, 0x00, 0x00, 0x7f, 0xfe, 0x00, 0x00, 0x01, 0xe0,
  0x00, 0x00, 0x00, 0x00, 0x3f, 0xfe, 0x00, 0x00, 0x03, 0xc0,
  0x00, 0x00, 0x00, 0x00, 0x1f, 0xfe, 0x00, 0x00, 0x07, 0xc0,
  0x00, 0x00, 0x00, 0x00, 0x07, 0xfe, 0x00, 0x00, 0x0f, 0x80,
  0x00, 0x00, 0x00, 0x00, 0x03, 0xfe, 0x00, 0x00, 0x1f, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x01, 0xfe, 0x00, 0x00, 0x1f, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x00, 0x00, 0x0e, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x7e, 0x00, 0x00, 0x0c, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x3e, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
static const char* const T_PITIDO_ETQ[6] = {"Test pitido","Beep test","Teste de bipe","Test bip","Test cicalino","Piepton-Test"};
const unsigned char icon_mic_80x80[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x07, 0xf0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x1f, 0xfc, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3f, 0xfe, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0x80, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0x80, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x01, 0xff, 0xff, 0xc0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x03, 0xff, 0xff, 0xe0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x03, 0xff, 0xff, 0xe0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x03, 0xff, 0xff, 0xe0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x03, 0xff, 0xff, 0xe0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x01, 0xff, 0xff, 0xc0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x3c, 0x00, 0xff, 0xff, 0x80, 0x1e, 0x00, 0x00,
  0x00, 0x00, 0x3c, 0x00, 0xff, 0xff, 0x80, 0x1e, 0x00, 0x00,
  0x00, 0x00, 0x3c, 0x00, 0x3f, 0xfe, 0x00, 0x1e, 0x00, 0x00,
  0x00, 0x00, 0x3c, 0x00, 0x1f, 0xfc, 0x00, 0x1e, 0x00, 0x00,
  0x00, 0x00, 0x1e, 0x00, 0x07, 0xf0, 0x00, 0x3c, 0x00, 0x00,
  0x00, 0x00, 0x1e, 0x00, 0x00, 0x00, 0x00, 0x3c, 0x00, 0x00,
  0x00, 0x00, 0x1f, 0x00, 0x00, 0x00, 0x00, 0x7c, 0x00, 0x00,
  0x00, 0x00, 0x0f, 0x00, 0x00, 0x00, 0x00, 0x78, 0x00, 0x00,
  0x00, 0x00, 0x0f, 0x80, 0x00, 0x00, 0x00, 0xf8, 0x00, 0x00,
  0x00, 0x00, 0x07, 0xc0, 0x00, 0x00, 0x01, 0xf0, 0x00, 0x00,
  0x00, 0x00, 0x03, 0xe0, 0x00, 0x00, 0x03, 0xe0, 0x00, 0x00,
  0x00, 0x00, 0x01, 0xf0, 0x00, 0x00, 0x07, 0xc0, 0x00, 0x00,
  0x00, 0x00, 0x00, 0xfc, 0x00, 0x00, 0x1f, 0x80, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7f, 0x00, 0x00, 0x7f, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3f, 0xf0, 0x07, 0xfe, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x1f, 0xff, 0xff, 0xfc, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0x80, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x1f, 0xfc, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x03, 0xc0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x03, 0xc0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x03, 0xc0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x03, 0xc0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x03, 0xc0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x03, 0xc0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x03, 0xc0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x03, 0xc0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x03, 0xc0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3f, 0xff, 0xff, 0xfc, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3f, 0xff, 0xff, 0xfc, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3f, 0xff, 0xff, 0xfc, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3f, 0xff, 0xff, 0xfc, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3f, 0xff, 0xff, 0xfc, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
static const char* const T_MICTEST_ETQ[6] = {"Test microfono","Microphone test","Teste de microfone","Test micro","Test microfono","Mikrofon-Test"};
const unsigned char icon_recuperar_80x80[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3f, 0xff, 0xe0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3f, 0xff, 0xf0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3f, 0xff, 0xf8, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3f, 0xff, 0xfc, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x01, 0xfe, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x01, 0xff, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x01, 0xbf, 0x80, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x01, 0x9f, 0xc0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x01, 0x8f, 0xe0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x01, 0x87, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x01, 0x81, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x01, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x00, 0xff, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x00, 0x00, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x00, 0x00, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x00, 0x00, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x00, 0x00, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x00, 0x00, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x00, 0x00, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x7f, 0xf8, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x7f, 0xf8, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x00, 0x00, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x00, 0x00, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x00, 0x00, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x3f, 0xfc, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x7f, 0xfe, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x7f, 0xfe, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x70, 0x0e, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3c, 0x7f, 0xfe, 0xf0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x00,
  0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00,
  0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00,
  0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00,
  0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00,
  0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00,
  0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00,
  0x00, 0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00,
  0x00, 0x00, 0x1e, 0x00, 0x00, 0x00, 0x00, 0x78, 0x00, 0x00,
  0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x00, 0x70, 0x00, 0x00,
  0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x00, 0x70, 0x00, 0x00,
  0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x00, 0x70, 0x00, 0x00,
  0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x00, 0x70, 0x00, 0x00,
  0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x00, 0x70, 0x00, 0x00,
  0x00, 0x00, 0x0f, 0x00, 0x00, 0x00, 0x00, 0x70, 0x00, 0x00,
  0x00, 0x00, 0x0f, 0x00, 0x61, 0x86, 0x00, 0xf0, 0x00, 0x00,
  0x00, 0x00, 0x0f, 0x00, 0x61, 0x86, 0x00, 0xf0, 0x00, 0x00,
  0x00, 0x00, 0x07, 0x00, 0x61, 0x86, 0x00, 0xf0, 0x00, 0x00,
  0x00, 0x00, 0x07, 0x00, 0x61, 0x86, 0x00, 0xe0, 0x00, 0x00,
  0x00, 0x00, 0x07, 0x00, 0x61, 0x86, 0x00, 0xe0, 0x00, 0x00,
  0x00, 0x00, 0x07, 0x00, 0x61, 0x86, 0x00, 0xe0, 0x00, 0x00,
  0x00, 0x00, 0x07, 0x00, 0x61, 0x86, 0x00, 0xe0, 0x00, 0x00,
  0x00, 0x00, 0x07, 0x00, 0x61, 0x86, 0x00, 0xe0, 0x00, 0x00,
  0x00, 0x00, 0x07, 0x80, 0x61, 0x86, 0x00, 0xe0, 0x00, 0x00,
  0x00, 0x00, 0x07, 0x80, 0x61, 0x86, 0x01, 0xe0, 0x00, 0x00,
  0x00, 0x00, 0x03, 0x80, 0x61, 0x86, 0x01, 0xe0, 0x00, 0x00,
  0x00, 0x00, 0x03, 0x80, 0x61, 0x86, 0x01, 0xc0, 0x00, 0x00,
  0x00, 0x00, 0x03, 0x80, 0x61, 0x86, 0x01, 0xc0, 0x00, 0x00,
  0x00, 0x00, 0x03, 0x80, 0x61, 0x86, 0x01, 0xc0, 0x00, 0x00,
  0x00, 0x00, 0x03, 0x80, 0x61, 0x86, 0x01, 0xc0, 0x00, 0x00,
  0x00, 0x00, 0x03, 0x80, 0x61, 0x86, 0x01, 0xc0, 0x00, 0x00,
  0x00, 0x00, 0x03, 0xc0, 0x61, 0x86, 0x01, 0xc0, 0x00, 0x00,
  0x00, 0x00, 0x03, 0xc0, 0x61, 0x86, 0x01, 0xc0, 0x00, 0x00,
  0x00, 0x00, 0x03, 0xc0, 0x61, 0x86, 0x03, 0xc0, 0x00, 0x00,
  0x00, 0x00, 0x01, 0xc0, 0x00, 0x00, 0x03, 0xc0, 0x00, 0x00,
  0x00, 0x00, 0x01, 0xc0, 0x00, 0x00, 0x03, 0x80, 0x00, 0x00,
  0x00, 0x00, 0x01, 0xc0, 0x00, 0x00, 0x03, 0x80, 0x00, 0x00,
  0x00, 0x00, 0x01, 0xc0, 0x00, 0x00, 0x03, 0x80, 0x00, 0x00,
  0x00, 0x00, 0x01, 0xc0, 0x00, 0x00, 0x03, 0x80, 0x00, 0x00,
  0x00, 0x00, 0x01, 0xc0, 0x00, 0x00, 0x03, 0x80, 0x00, 0x00,
  0x00, 0x00, 0x01, 0xff, 0xff, 0xff, 0xff, 0x80, 0x00, 0x00,
  0x00, 0x00, 0x01, 0xff, 0xff, 0xff, 0xff, 0x80, 0x00, 0x00,
  0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7f, 0xff, 0xff, 0xfe, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
static const char* const T_RECUP_ETQ[6] = {"Recuperar notas","Restore notes","Recuperar notas","Restaurer notes","Ripristina note","Notizen zurueck"};
void dibujarMenuPagina2(){
  int l=idioma();
  display.fillScreen(BLANCO);
  txtCentrado(M_TIT[l], 400, 14, 3, true);
  if(iconoLunaVisible) dibujarLunaMenguante(32,18,8);   // lunita de suspension (arriba izquierda)
  dibujarBateria(700, 10, nivelBateria, cargando);
  static const int acc2[4] = {4, 5, 2, 3};               // Actualizar desde SD, Configuracion, Actualizar datos, Buscar actualizaciones
  for(int i=0;i<4;i++){
    int a=acc2[i];
    int x=20+(i%2)*390, y=58+(i/2)*140, w=370, h=124;    // mismas casillas que la pagina 1
    display.drawRect(x,y,w,h,NEGRO); display.drawRect(x+1,y+1,w-2,h-2,NEGRO);
    display.drawBitmap(x+12, y+(h-80)/2, (a==4)?icon_sd_80x80:(a==8)?icon_pitido_80x80:(a==9)?icon_mic_80x80:(a==2)?icon_actualizar_80x80:(a==3)?icon_buscar_80x80:icon_config_80x80, 80, 80, NEGRO);
    txtBoton((a==8)?T_PITIDO_ETQ[l]:(a==9)?T_MICTEST_ETQ[l]:M_LBL[l][a], x, y, w, h);
  }
  dibujarPuntosMenu(1);
  refrescar();
}


void solIcon(int cx,int cy,int r){ int g=max(1,r/14); display.fillCircle(cx,cy,r*0.55,NEGRO); for(int i=0;i<8;i++){ float a=i*PI/4; lineaGruesa(cx+cos(a)*r*0.75,cy+sin(a)*r*0.75,cx+cos(a)*r*1.05,cy+sin(a)*r*1.05,g);} }
// Luna con la fase real: parte iluminada en blanco, parte oscura en negro (se invierte el lado en el hemisferio sur)
void dibujarLuna(int cx,int cy,int r,float fase){
  float k=cos(fase*2.0f*PI);                       // 1 = nueva, 0 = cuartos, -1 = llena
  bool sur = obsLat()<0;
  display.fillCircle(cx,cy,r,NEGRO);
  for(int dy=-r+1; dy<=r-1; dy++){
    float w=sqrt((float)r*r-(float)dy*dy), x0, x1;
    if(fase<0.5f){ x0=k*w; x1=w; } else { x0=-w; x1=-k*w; }       // hemisferio norte: creciente ilumina la derecha
    int xa=(int)floor(x0+0.5f), xb=(int)floor(x1+0.5f);
    if(sur){ int ta=-xb, tb=-xa; xa=ta; xb=tb; }
    if(xb>xa) display.drawFastHLine(cx+xa, cy+dy, xb-xa, BLANCO);
  }
  display.drawCircle(cx,cy,r,NEGRO);
}
const char* nombreFase(float f){
  int i; if(f<0.03 || f>0.97) i=0; else if(f<0.22) i=1; else if(f<0.28) i=2; else if(f<0.47) i=3; else if(f<0.53) i=4; else if(f<0.72) i=5; else if(f<0.78) i=6; else i=7;
  return A_FASE[idioma()][i];
}
// Cabecera de las pantallas de detalle de astro (ciudad, fecha/hora, bateria)
void cabeceraAstro(){
  dibujarBateria(700,10,nivelBateria,cargando);
  if(iconoLunaVisible) dibujarLunaMenguante(32,18,8);   // lunita de suspension (arriba izquierda)
}
// ---- utilidades de texto ----
String issLinea(){
  if(issTs<=0) return String("ISS --");
  time_t tt=issTs; struct tm x; localtime_r(&tt,&x); char b[56]; snprintf(b,sizeof(b),"ISS %02d:%02d  %s, %s",x.tm_hour,x.tm_min,issLat.c_str(),issLon.c_str()); return String(b);
}
String listaPlanetas(int l,int maxPx){
  String s; for(int i=0;i<cielo.nPl;i++){ String t = s.length() ? s+", "+String(PLN[l][cielo.pl[i]]) : String(PLN[l][cielo.pl[i]]); if(anchoTxt(t.c_str(),2)>maxPx) break; s=t; }
  return s.length() ? s : String(A_NINGUNO[l]);
}
String listaConstelaciones(int l,int maxItems,int maxPx){
  String s; for(int i=0;i<cielo.nCon && i<maxItems;i++){ String t = s.length() ? s+", "+String(CONS[cielo.con[i]].n[l]) : String(CONS[cielo.con[i]].n[l]); if(anchoTxt(t.c_str(),2)>maxPx) break; s=t; }
  return s.length() ? s : String(A_NINGUNO[l]);
}
// Escribe nombres separados por coma ajustando a varias lineas. Devuelve la y siguiente.
int txtListaConstelaciones(int l,int x,int y,int size,int maxW,int lineH,int maxLines){
  String linea=""; int lines=0;
  for(int i=0;i<cielo.nCon;i++){
    String n=String(CONS[cielo.con[i]].n[l]); String t = linea.length() ? linea+", "+n : n;
    if(anchoTxt(t.c_str(),size)>maxW && linea.length()){ if(lines>=maxLines) return y; txtSimple((linea+",").c_str(),x,y,size,false); y+=lineH; lines++; linea=n; } else linea=t;
  }
  if(linea.length() && lines<maxLines){ txtSimple(linea.c_str(),x,y,size,false); y+=lineH; }
  return y;
}

void dibujarAstroResumen(){
  int l=idioma(); char buf[96];
  calcularAstroLocal(); calcularCielo();
  display.fillScreen(BLANCO);
  cabeceraResumen(T_BTN_TIEMPO[l]);
  // SOL
  int y0=96;
  display.drawRect(12, y0, 376, 140, NEGRO);
  txtSimple(A_SOL[l], 26, y0+8, 3, true);
  solIcon(345, y0+55, 26);
  snprintf(buf,sizeof(buf),"%s %s",A_SALE[l],horaSalidaSol.c_str()); txtSimple(buf, 26, y0+40, 3, false);
  snprintf(buf,sizeof(buf),"%s %s",A_PONE[l],horaPuestaSol.c_str()); txtSimple(buf, 26, y0+72, 3, false);
  if(duracionDiaHoras>0){ snprintf(buf,sizeof(buf),A_DIA[l],duracionDiaHoras); txtSimple(buf, 26, y0+108, 2, true); }
  // LUNA
  display.drawRect(412, y0, 376, 140, NEGRO);
  txtSimple(A_LUNA[l], 426, y0+8, 3, true);
  if(lunaOk){
    dibujarLuna(468, y0+62, 26, faseLuna);
    txtSimple(nombreFase(faseLuna), 516, y0+34, 2, true);
    snprintf(buf,sizeof(buf),A_LUZP[l],iluminacionLuna); txtSimple(buf, 516, y0+56, 3, false);
    snprintf(buf,sizeof(buf),"%s %s",A_SALE[l],horaSalidaLuna.c_str()); txtSimple(buf, 426, y0+92, 3, false);
    snprintf(buf,sizeof(buf),"%s %s",A_PONE[l],horaPuestaLuna.c_str()); txtSimple(buf, 426, y0+114, 3, false);
  } else txtSimple(A_NOHORA[l], 426, y0+60, 2, false);
  // ESTRELLAS (planetas y constelaciones calculados; ISS descargada)
  int y1=244;
  display.drawRect(12, y1, 776, 102, NEGRO);
  txtSimple(A_ESTR[l], 26, y1+8, 3, true);
  txtSimple(issLinea().c_str(), 26, y1+38, 2, false);
  if(cielo.ok){
    struct tm r; time_t rr=cielo.ref; localtime_r(&rr,&r); snprintf(buf,sizeof(buf),A_CALC[l],r.tm_hour,r.tm_min); txtDerecha(buf, 772, y1+12, 2, false);
    String s1=String(A_PLANETAS[l])+" "+listaPlanetas(l,730-anchoTxt(A_PLANETAS[l],2)); txtSimple(s1.c_str(), 26, y1+60, 2, false);
    String s2=String(A_CONSP[l])+" "+listaConstelaciones(l,3,730-anchoTxt(A_CONSP[l],2)); txtSimple(s2.c_str(), 26, y1+82, 2, false);
  } else txtSimple(A_NOHORA[l], 26, y1+60, 2, false);
  // LUZ DEL DIA
  int y2=354;
  display.drawRect(12, y2, 776, 118, NEGRO);
  txtSimple(A_LUZ[l], 26, y2+8, 3, true);
  int bx=26, bw=740, by=y2+46, bh=18;
  display.drawRect(bx,by,bw,bh,NEGRO);
  int m1=hmAMin(horaSalidaSol), m2=hmAMin(horaPuestaSol);
  if(m1>=0 && m2>m1){
    int x1=bx+(long)m1*bw/1440, x2=bx+(long)m2*bw/1440;
    display.fillRect(x1,by,x2-x1,bh,NEGRO);
    txtSimple(horaSalidaSol.c_str(), x1-12, by+bh+6, 2, true);
    txtSimple(horaPuestaSol.c_str(), x2-12, by+bh+6, 2, true);
  }
  refrescar();
}

void dibujarSolDetallado(){
  int l=idioma(); char buf[140];
  calcularAstroLocal();
  display.fillScreen(BLANCO); cabeceraAstro();
  txtCentrado(A_TRAY[l], 400, 58, 3, true);
  int cx=400, cy=270, rx=300, ry=130;
  time_t ahoraT = time(nullptr);
  double lat=obsLat(), lon=obsLon();
  // Calculo tiempos base de hoy
  struct tm lt; localtime_r(&ahoraT,&lt); lt.tm_hour=0; lt.tm_min=0; lt.tm_sec=0; time_t t0mid = mktime(&lt);
  int m1=hmAMin(horaSalidaSol), m2=hmAMin(horaPuestaSol);
  double tRise = (m1>=0)? t0mid + m1*60.0 : 0;
  double tSet  = (m2>=0)? t0mid + m2*60.0 : 0;
  double tNoon = (m1>=0 && m2>m1)? t0mid + (m1+m2)/2.0*60.0 : t0mid+12*3600.0;
  // Altitudes y azimuts
  double altMax= -90, azRise=0, azSet=0, altAhora=-90, azAhora=0;
  double alt, az;
  if(tRise>0){ ac_sunAltAz(tRise,lat,lon,alt,az); azRise=az; }
  if(tSet>0){ ac_sunAltAz(tSet,lat,lon,alt,az); azSet=az; }
  if(tNoon>0){ ac_sunAltAz(tNoon,lat,lon,altMax,az); }
  else altMax = ac_sunAlt(tNoon,lat,lon);
  if(ahoraT>=1700000000){ ac_sunAltAz((double)ahoraT,lat,lon,altAhora,azAhora); }
  // Busca alt max real entre salida y puesta
  if(m1>=0 && m2>m1){
    double maxA=-90; for(double t=tRise; t<=tSet; t+=300){ double a=ac_sunAlt(t,lat,lon); if(a>maxA) maxA=a; }
    if(maxA>-90) altMax=maxA;
  }
  // Crepusculos
  double rc6,sc6, rc12,sc12, rc18,sc18;
  ac_riseset_h0(t0mid,lat,lon,-6.0,rc6,sc6);
  ac_riseset_h0(t0mid,lat,lon,-12.0,rc12,sc12);
  ac_riseset_h0(t0mid,lat,lon,-18.0,rc18,sc18);
  // Ayer para diferencia
  double rAyer,sAyer; ac_riseset_h0(t0mid-86400,lat,lon,-0.833,rAyer,sAyer);
  float durAyerH = (rAyer>0 && sAyer>0)? (sAyer-rAyer)/3600.0f : 0;
  float diffMin = (duracionDiaHoras>0 && durAyerH>0)? (duracionDiaHoras-durAyerH)*60.0f : 0;

  // --- GRAFICO ARCO ---
  for(float a=PI; a<2*PI; a+=0.01){ int x=cx+cos(a)*rx; int y=cy+sin(a)*ry; display.drawPixel(x,y,NEGRO); }
  // marca civil
  display.drawCircle(cx-rx+20, cy, 3, NEGRO);
  display.drawCircle(cx+rx-20, cy, 3, NEGRO);
  // salida / puesta base
  display.fillCircle(80, cy, 7, NEGRO);
  display.fillCircle(720, cy, 7, NEGRO);
  display.fillCircle(cx, cy-ry, 9, NEGRO); display.fillCircle(cx, cy-ry, 4, BLANCO);

  // Textos alrededor arco
  if(m1>=0) { snprintf(buf,sizeof(buf),"%s %s %d %s",A_SALE[l],horaSalidaSol.c_str(), (int)round(azRise), ac_brujula(azRise)); txtSimple(buf, 30, cy+16, 2, true); }
  if(m2>=0) { snprintf(buf,sizeof(buf),"%d %s %s %s", (int)round(azSet), ac_brujula(azSet), A_PONE[l], horaPuestaSol.c_str()); txtDerecha(buf, 770, cy+16, 2, true); }

  // Mediodia
  if(m1>=0 && m2>m1){ snprintf(buf,sizeof(buf),"%s %s  %.0f",A_MEDIO[l],minAHM((m1+m2)/2).c_str(), altMax); }
  else snprintf(buf,sizeof(buf),"%s %.0f",A_MEDIO[l], altMax);
  txtCentrado(buf, cx, cy-ry-28, 2, true);

  // Posicion actual del sol sobre el arco (si es de dia)
  if(altAhora>=-0.833 && m1>=0 && m2>m1 && ahoraT>=tRise && ahoraT<=tSet){
    double frac = (ahoraT - tRise) / (tSet - tRise); // 0..1
    double ang = PI + frac*PI; // PI .. 2PI
    int sx = cx + cos(ang)*rx;
    int sy = cy + sin(ang)*ry;
    display.fillCircle(sx, sy, 6, NEGRO); display.fillCircle(sx, sy, 3, BLANCO);
  }

  // --- DATOS INFERIORES MAXIMOS --- traducido a 6 idiomas
  int yBase = 320;
  float nocheH = (duracionDiaHoras>0)? 24.0f-duracionDiaHoras : 0;
  if(duracionDiaHoras>0){
    char tmpDiaNoche[80];
    snprintf(tmpDiaNoche,sizeof(tmpDiaNoche),A_DIANOCHE[l], duracionDiaHoras, A_NOCHE[l], nocheH);
    if(fabs(diffMin)>=0.5){
      char tmpVs[32]; snprintf(tmpVs,sizeof(tmpVs),A_VSAYER[l], diffMin);
      snprintf(buf,sizeof(buf),"%s %s  UV %.0f Sol %.1fh", tmpDiaNoche, tmpVs, astroUvMax, astroSunshineHoras);
    } else {
      snprintf(buf,sizeof(buf),"%s  UV %.0f Sol %.1fh", tmpDiaNoche, astroUvMax, astroSunshineHoras);
    }
    txtCentrado(buf, 400, yBase, 2, false);
  }
  // Linea 2: ahora
  if(altAhora>-90){
    if(altAhora>= -0.8) snprintf(buf,sizeof(buf),"%s %02d:%02d  %.0f / %d %s  Max %.0f", A_AHORA[l], lt.tm_hour, lt.tm_min, altAhora, (int)round(azAhora), ac_brujula(azAhora), altMax);
    else snprintf(buf,sizeof(buf),"%s %02d:%02d  %s %.0f  Max %.0f", A_AHORA[l], lt.tm_hour, lt.tm_min, A_BAJO_H[l], altAhora, altMax);
    txtCentrado(buf, 400, yBase+22, 2, true);
  }
  // Linea 3: dorada (usa A_DORADA que ya esta traducida)
  if(m1>=0 && m2>m1){
    snprintf(buf,sizeof(buf), A_DORADA[l], horaSalidaSol.c_str(), minAHM(m1+60).c_str(), minAHM(m2-60).c_str(), horaPuestaSol.c_str());   // A_DORADA ya lleva los cuatro %s
    txtCentrado(buf, 400, yBase+44, 2, false);
  }
  // Linea 4 y 5: crepusculos traducidos
  {
    String cCiv = (rc6>0 && sc6>0)? hmDesdeUnix(rc6)+" - "+hmDesdeUnix(sc6) : "--";
    String cNau = (rc12>0 && sc12>0)? hmDesdeUnix(rc12)+" - "+hmDesdeUnix(sc12) : "--";
    String cAst = (rc18>0 && sc18>0)? hmDesdeUnix(rc18)+" - "+hmDesdeUnix(sc18) : "--";
    snprintf(buf,sizeof(buf),"%s %s", A_CIVIL[l], cCiv.c_str());
    txtCentrado(buf, 400, yBase+66, 2, false);
    snprintf(buf,sizeof(buf),"%s %s  %s %s", A_NAUT[l], cNau.c_str(), A_ASTRO_LBL[l], cAst.c_str());
    txtCentrado(buf, 400, yBase+84, 2, false);
  }

  txtCentrado(A_TOCA[l], 400, 456, 2, false);
  refrescar();
}

void dibujarLunaDetallada(){
  int l=idioma(); char buf[112];
  calcularAstroLocal();
  display.fillScreen(BLANCO); cabeceraAstro();
  if(!lunaOk){ txtCentrado(A_NOHORA[l], 400, 220, 3, true); txtCentrado(A_TOCA[l], 400, 454, 2, false); refrescar(); return; }
  dibujarLuna(180, 170, 75, faseLuna);
  txtSimple(nombreFase(faseLuna), 300, 84, 4, true);
  snprintf(buf,sizeof(buf),A_ILUM[l],iluminacionLuna); txtSimple(buf, 300, 126, 3, false);
  snprintf(buf,sizeof(buf),"%s: %s",A_SALE[l],horaSalidaLuna.c_str()); txtSimple(buf, 300, 162, 3, false);
  snprintf(buf,sizeof(buf),"%s: %s",A_PONE[l],horaPuestaLuna.c_str()); txtSimple(buf, 300, 194, 3, false);
  if(diasLlena>=0 && diasNueva>=0){ snprintf(buf,sizeof(buf),A_LLENA[l], diasLlena, diasNueva); txtSimple(buf, 20, 262, 2, true); }
  display.drawRect(12, 292, 776, 154, NEGRO);
  txtSimple(A_MES[l], 26, 300, 3, true);
  for(int i=0;i<30;i++){ int h = (int)(lunaMes[i]*90); display.fillRect(26+i*25, 436-h, 18, h, NEGRO); }
  txtCentrado(A_TOCA[l], 400, 454, 2, false);
  refrescar();
}

void dibujarEstrellas(){
  int l=idioma(); char buf[128];
  calcularCielo();
  display.fillScreen(BLANCO); cabeceraAstro();
  txtCentrado(A_CIELO[l], 400, 58, 3, true);
  if(!cielo.ok){ txtCentrado(A_NOHORA[l], 400, 220, 3, true); txtCentrado(A_TOCA[l], 400, 454, 2, false); refrescar(); return; }
  struct tm r; time_t rr=cielo.ref; localtime_r(&rr,&r); snprintf(buf,sizeof(buf),A_CALC[l],r.tm_hour,r.tm_min); txtCentrado(buf, 400, 90, 2, false);
  txtSimple(A_CONSTV[l], 26, 118, 3, true);
  if(cielo.nCon>0) txtListaConstelaciones(l, 26, 148, 2, 750, 22, 3); else txtSimple(A_NINGUNO[l], 26, 148, 2, false);
  txtSimple(A_PLANETAS[l], 26, 226, 3, true);
  if(cielo.nPl==0) txtSimple(A_NINGUNO[l], 26, 256, 2, false);
  for(int i=0;i<cielo.nPl;i++){
    int br=((int)((cielo.plAz[i]+22.5f)/45.0f))%8;
    snprintf(buf,sizeof(buf),"%s   %s %d   %s",PLN[l][cielo.pl[i]],A_ALT[l],cielo.plAlt[i],BRUJ[l][br]);
    txtSimple(buf, 26, 256+i*22, 2, false);
  }
  // ISS: ultima posicion descargada (instantanea)
  txtSimple(issLinea().c_str(), 26, 380, 2, true);
  if(issTs>0){
    int km=(int)ac_distKm(obsLat(),obsLon(),issLat.toFloat(),issLon.toFloat());
    snprintf(buf,sizeof(buf),A_ISSDIST[l],km); txtSimple(buf, 26, 402, 2, false);
    txtSimple(A_ISSNOTA[l], 26, 424, 2, false);
  }
  // --- Constelacion decorativa en hueco centro-derecha (no estorba, alegra vista) ---
  {
    int dcx = 620; int dcy = 260; int esc = 18;
    // Osa Mayor / Ursa Major - 7 estrellas del carro
    // Coordenadas relativas del asterismo
    const int pts[7][2] = {{-60,-20},{-35,-15},{-10,-10},{10,-5},{20,20},{45,25},{60,15}};
    // Brillo
    for(int i=0;i<7;i++){
      int x = dcx + pts[i][0];
      int y = dcy + pts[i][1];
      display.fillCircle(x, y, 3, NEGRO);
      display.fillCircle(x, y, 1, BLANCO);
      // destello
      if(i==0 || i==3 || i==6){ display.drawLine(x-5,y,x+5,y,NEGRO); display.drawLine(x,y-5,x,y+5,NEGRO); }
    }
    // Lineas del carro
    for(int i=0;i<6;i++){
      int x1 = dcx + pts[i][0];
      int y1 = dcy + pts[i][1];
      int x2 = dcx + pts[i+1][0];
      int y2 = dcy + pts[i+1][1];
      display.drawLine(x1,y1,x2,y2,NEGRO);
    }
    // Estrellitas de fondo alrededor
    display.fillCircle(dcx-50, dcy-45, 2, NEGRO);
    display.fillCircle(dcx+70, dcy-30, 2, NEGRO);
    display.fillCircle(dcx-30, dcy+40, 1, NEGRO);
    display.fillCircle(dcx+40, dcy+50, 2, NEGRO);
    // Etiqueta pequeña
    txtSimple("UMa", dcx-15, dcy+45, 2, false);
  }

  txtCentrado(A_TOCA[l], 400, 456, 2, false);
  refrescar();
}

// ---- Menu: 6 botones en 2 columnas x 3 filas ----
// Posiciones: columna x=20 / x=410 (ancho 370); fila y=58 / 198 / 338 (alto 124)
// Iconos PNG - texto todos igual tam 3 y mas separado
void txtBoton(const char* s,int x,int y,int w,int h){
  int iconW = 90; // un poco menos ancho para dar mas sitio al texto
  int tx = x + iconW;
  int tw = w - iconW - 10;
  int cx = tx + tw/2;
  int maxW = tw - 4;
  int sz = 3; // Todos exactamente igual - grande
  int n=strlen(s), mid=n/2, best=-1;
  for(int i=0;i<n;i++) if(s[i]==' ' && (best<0 || abs(i-mid)<abs(best-mid))) best=i;
  if(best<0){
    txtCentrado(s, cx, y + h/2 - 12, sz, true);
    return;
  }
  char a[40], b[40];
  strlcpy(a,s,(best<39?best:39)+1);
  strlcpy(b,s+best+1,sizeof(b));
  // Forzar tam 3 siempre, aunque sea largo, se parte igual en 2 lineas
  // Si la segunda parte sigue siendo muy larga, intentar partirla tambien
  if(anchoTxt(b,sz) > maxW){
    // Intentar partir b en dos si tiene espacio
    int n2=strlen(b), mid2=n2/2, best2=-1;
    for(int i=0;i<n2;i++) if(b[i]==' ' && (best2<0 || abs(i-mid2)<abs(best2-mid2))) best2=i;
    if(best2>0){
      char b1[40], b2[40];
      strlcpy(b1,b,(best2<39?best2:39)+1);
      strlcpy(b2,b+best2+1,sizeof(b2));
      // 3 lineas centradas
      int y0 = y + h/2 - 32;
      txtCentrado(a, cx, y0, sz, true);
      txtCentrado(b1, cx, y0 + 24, sz, true);
      txtCentrado(b2, cx, y0 + 48, sz, true);
      return;
    }
  }
  int y0 = y + h/2 - 22;
  txtCentrado(a, cx, y0, sz, true);
  txtCentrado(b, cx, y0 + 30, sz, true);
}

const unsigned char icon_calendario_80x80[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x03, 0xe0, 0x00, 0x00, 0x07, 0xc0, 0x00, 0x00,
  0x00, 0x00, 0x07, 0xf0, 0x00, 0x00, 0x0f, 0xe0, 0x00, 0x00,
  0x00, 0x00, 0x07, 0xf0, 0x00, 0x00, 0x0f, 0xe0, 0x00, 0x00,
  0x00, 0x00, 0x06, 0x30, 0x00, 0x00, 0x0c, 0x60, 0x00, 0x00,
  0x00, 0x00, 0x06, 0x30, 0x00, 0x00, 0x0c, 0x60, 0x00, 0x00,
  0x00, 0x00, 0x06, 0x30, 0x00, 0x00, 0x0c, 0x60, 0x00, 0x00,
  0x00, 0x00, 0x06, 0x30, 0x00, 0x00, 0x0c, 0x60, 0x00, 0x00,
  0x00, 0x00, 0x06, 0x30, 0x00, 0x00, 0x0c, 0x60, 0x00, 0x00,
  0x00, 0xff, 0xfe, 0x3f, 0xff, 0xff, 0xfc, 0x7f, 0xff, 0x00,
  0x00, 0xff, 0xfe, 0x3f, 0xff, 0xff, 0xfc, 0x7f, 0xff, 0x00,
  0x00, 0xff, 0xfe, 0x3f, 0xff, 0xff, 0xfc, 0x7f, 0xff, 0x00,
  0x00, 0xff, 0xfe, 0x3f, 0xff, 0xff, 0xfc, 0x7f, 0xff, 0x00,
  0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00,
  0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00,
  0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00,
  0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00,
  0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00,
  0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00,
  0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00,
  0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00,
  0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00,
  0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00,
  0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
  0x00, 0xe1, 0xfe, 0x0f, 0xf0, 0x7f, 0x83, 0xfc, 0x07, 0x00,
  0x00, 0xe1, 0xfe, 0x0f, 0xf0, 0x7f, 0x83, 0xfc, 0x07, 0x00,
  0x00, 0xe1, 0xfe, 0x0f, 0xf0, 0x7f, 0x83, 0xfc, 0x07, 0x00,
  0x00, 0xe1, 0xfe, 0x0f, 0xf0, 0x7f, 0x83, 0xfc, 0x07, 0x00,
  0x00, 0xe1, 0xfe, 0x0f, 0xf0, 0x7f, 0x83, 0xfc, 0x07, 0x00,
  0x00, 0xe1, 0xfe, 0x0f, 0xf0, 0x7f, 0x83, 0xfc, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0xff, 0xc0, 0x00, 0x07, 0x00,
  0x00, 0xe1, 0xfe, 0x0f, 0xf0, 0xff, 0xc3, 0xfc, 0x07, 0x00,
  0x00, 0xe1, 0xfe, 0x0f, 0xf0, 0xff, 0xc3, 0xfc, 0x07, 0x00,
  0x00, 0xe1, 0xfe, 0x0f, 0xf0, 0xff, 0xc3, 0xfc, 0x07, 0x00,
  0x00, 0xe1, 0xfe, 0x0f, 0xf0, 0xff, 0xc3, 0xfc, 0x07, 0x00,
  0x00, 0xe1, 0xfe, 0x0f, 0xf0, 0xff, 0xc3, 0xfc, 0x07, 0x00,
  0x00, 0xe1, 0xfe, 0x0f, 0xf0, 0xff, 0xc3, 0xfc, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0xff, 0xc0, 0x00, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0xff, 0xc0, 0x00, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
  0x00, 0xe1, 0xfe, 0x0f, 0xf0, 0x7f, 0x83, 0xfc, 0x07, 0x00,
  0x00, 0xe1, 0xfe, 0x0f, 0xf0, 0x7f, 0x83, 0xfc, 0x07, 0x00,
  0x00, 0xe1, 0xfe, 0x0f, 0xf0, 0x7f, 0x83, 0xfc, 0x07, 0x00,
  0x00, 0xe1, 0xfe, 0x0f, 0xf0, 0x7f, 0x83, 0xfc, 0x07, 0x00,
  0x00, 0xe1, 0xfe, 0x0f, 0xf0, 0x7f, 0x83, 0xfc, 0x07, 0x00,
  0x00, 0xe1, 0xfe, 0x0f, 0xf0, 0x7f, 0x83, 0xfc, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
  0x00, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
  0x00, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0x00,
  0x00, 0x78, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1e, 0x00,
  0x00, 0x3f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfc, 0x00,
  0x00, 0x1f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xf8, 0x00,
  0x00, 0x0f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xf0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

static int refSeccion(int p){                                // 0 = menu, el resto: pantallas de una misma seccion
  switch(p){
    case P_TIEMPO: case P_DET_TIEMPO: return 1;
    case P_ASTRO: case P_SOL: case P_LUNA: case P_ESTRELLAS: return 2;
    case P_CAL: case P_DIA: return 3;
    case P_PITIDO: case P_MICTEST: return 4;
    default: return 0;
  }
}
// ======================= CALENDARIO =======================
static const char* const T_CAL_ETQ[6] = {"Calendario","Calendar","Calendario","Calendrier","Calendario","Kalender"};

// 0 = fuente bitmap escalada (como el resto de la app). 1 = FreeFonts suaves de la libreria grafica
// (si no compila, dejalo en 0: significa que esas fuentes no estan activadas en Seeed_GFX).
#define CAL_FUENTE_SUAVE 0

int calAnio = 2026, calMes = 0, calSel = 1;     // mes que se muestra (mes 0-11) y dia seleccionado
static const int CAL_X0 = 22, CAL_COLW = 108, CAL_GY = 92, CAL_GH = 372;   // rejilla: 7 columnas x 108 px

static int calDiasMes(int a,int m){
  static const int d[12]={31,28,31,30,31,30,31,31,30,31,30,31};
  if(m==1 && ((a%4==0 && a%100!=0) || a%400==0)) return 29;
  return d[m];
}
static int calDiaSemana1(int a,int m){          // 0=domingo .. 6=sabado del dia 1
  struct tm t; memset(&t,0,sizeof(t)); t.tm_year=a-1900; t.tm_mon=m; t.tm_mday=1; t.tm_hour=12;
  mktime(&t); return t.tm_wday;
}
static bool calHoy(int &a,int &m,int &d){
  if(!astroHoraOk()) return false;
  time_t n=time(nullptr); struct tm t; localtime_r(&n,&t);
  a=t.tm_year+1900; m=t.tm_mon; d=t.tm_mday; return true;
}
void calIrHoy(){
  int a,m,d;
  if(calHoy(a,m,d)){ calAnio=a; calMes=m; calSel=d; }
  else { calAnio=2026; calMes=0; calSel=1; }
}
void calCambiarMes(int delta){
  calMes+=delta;
  while(calMes<0){ calMes+=12; calAnio--; }
  while(calMes>11){ calMes-=12; calAnio++; }
  int a,m,d;
  if(calHoy(a,m,d) && a==calAnio && m==calMes) calSel=d; else calSel=1;
}

// Texto del calendario. al: 0 izquierda, 1 centrado. tam: 1 pequeno, 2 medio, 3 titulo.
static void calTexto(const char* s,int x,int y,int tam,bool neg,int al,int color=NEGRO);
static void calTexto(const char* s,int x,int y,int tam,bool neg,int al,int color){
#if CAL_FUENTE_SUAVE
  display.setFreeFont(tam>=4 ? FSS24 : tam>=3 ? FSSB18 : (tam==2 ? (neg?FSSB12:FSS12) : (neg?FSSB9:FSS9)));
  display.setTextColor(color);
  display.setTextDatum(al ? TC_DATUM : TL_DATUM);
  display.drawString(s,x,y);
  display.setTextDatum(TL_DATUM);
  display.setTextFont(1);
#else
  if(al) txtCentrado(s,x,y,tam,neg,color); else txt(s,x,y,tam,neg,color);
#endif
}

bool calTieneNotas(int a,int m,int d);   // definida mas abajo
void dibujarCalendario(){
  int l=idioma();
  display.fillScreen(BLANCO);

  // --- cabecera: [menu][luna]   MES AÑO   [bateria] ---
  if(iconoLunaVisible) dibujarLunaMenguante(32,18,8); else iconoMenu(20,10);   // luna al suspender; si no, rayitas del menu
  dibujarBateria(700, 10, nivelBateria, cargando);
  char tit[40]; char mes[24]; strlcpy(mes, meses[l][calMes], sizeof(mes));
  if(mes[0]>='a' && mes[0]<='z') mes[0]-=32;                            // inicial en mayuscula
  snprintf(tit,sizeof(tit),"%s %d",mes,calAnio);
  calTexto(tit,400,12,3,true,1);
  display.drawFastHLine(20,52,760,NEGRO);

  if(!astroHoraOk()){ calTexto(A_NOHORA[l],400,240,2,false,1); refrescar(); return; }

  // --- calendario ---
  int dm=calDiasMes(calAnio,calMes);
  int off=(calDiaSemana1(calAnio,calMes) - cfg.semana + 7) % 7;       // huecos antes del dia 1
  int filas=(off+dm+6)/7;
  int rowH=CAL_GH/filas;
  int hA,hM,hD; bool hayHoy=calHoy(hA,hM,hD) && hA==calAnio && hM==calMes;

  // nombres de los dias (segun el primer dia de la semana elegido)
  for(int c=0;c<7;c++){
    int wd=(cfg.semana + c) % 7;
    calTexto(dcor[l][wd], CAL_X0 + c*CAL_COLW + CAL_COLW/2, 62, 2, true, 1);
  }
  display.drawFastHLine(CAL_X0,CAL_GY-2,7*CAL_COLW,NEGRO);

  // lineas finas de 1 px entre los dias
  for(int r=0;r<=filas;r++) display.drawFastHLine(CAL_X0, CAL_GY + r*rowH, 7*CAL_COLW+1, NEGRO);
  for(int c=0;c<=7;c++)     display.drawFastVLine(CAL_X0 + c*CAL_COLW, CAL_GY, filas*rowH, NEGRO);

  // dias: numeros grandes y centrados; casilla gris si el dia tiene notas
  for(int d=1; d<=dm; d++){
    int idx=off+d-1; int c=idx%7, r=idx/7;
    int x=CAL_X0 + c*CAL_COLW, y=CAL_GY + r*rowH;
    char b[4]; snprintf(b,sizeof(b),"%d",d);
    bool hoy = hayHoy && d==hD;
    bool conNotas = calTieneNotas(calAnio,calMes,d);
    if(conNotas){                                                        // gris medio = tramado 50 %
      for(int yy=y+1; yy<y+rowH; yy++)
        for(int xx=x+1+((yy&1)?1:0); xx<x+CAL_COLW; xx+=2) display.drawPixel(xx,yy,NEGRO);
    }
    int cx=x+CAL_COLW/2, ty=y+(rowH-28)/2;
    if(hoy){
      display.fillRect(cx-32,y+(rowH-40)/2,64,40,NEGRO);
      calTexto(b,cx,ty,4,false,1,BLANCO);
    } else {
      if(conNotas){                                                      // contorno blanco para que el numero se lea sobre el gris
        for(int dy=-2;dy<=2;dy+=2) for(int dx=-2;dx<=2;dx+=2) if(dx||dy) calTexto(b,cx+dx,ty+dy,4,false,1,BLANCO);
      }
      calTexto(b,cx,ty,4,false,1);
    }
    if(d==calSel){                                                       // seleccionado: marco doble
      display.drawRect(x+2,y+2,CAL_COLW-3,rowH-3,NEGRO);
      display.drawRect(x+3,y+3,CAL_COLW-5,rowH-5,NEGRO);
    }
  }
  refrescar();
}

// Devuelve el dia (1..31) bajo el toque, o 0 si no hay ninguno
int calDiaEn(int tx,int ty){
  int dm=calDiasMes(calAnio,calMes);
  int off=(calDiaSemana1(calAnio,calMes) - cfg.semana + 7) % 7;
  int filas=(off+dm+6)/7, rowH=CAL_GH/filas;
  if(tx<CAL_X0 || tx>=CAL_X0+7*CAL_COLW || ty<CAL_GY || ty>=CAL_GY+filas*rowH) return 0;
  int c=(tx-CAL_X0)/CAL_COLW, r=(ty-CAL_GY)/rowH;
  int d=r*7+c-off+1;
  return (d>=1 && d<=dm) ? d : 0;
}
// ===================== FIN CALENDARIO =====================

// ======================= NOTAS Y PANTALLA DEL DIA =======================
#define NOTAS_MAX 40
#define NOTA_TXT 120
// aviso = mascara de bits con las antelaciones elegidas: bits 0-2 = 15/30/45 min, bits 3-14 = 1..12 horas, bits 15-21 = 1..7 dias
// silencio = mascara de los avisos (mismos bits) que NO deben hacer pitido
struct Nota { uint16_t anio; uint8_t mes, dia, hora, min; uint8_t origen; uint8_t marca; uint32_t aviso; uint32_t silencio; char txt[NOTA_TXT]; };
Nota notas[NOTAS_MAX]; int nNotas = 0;
bool notasSucias=false; int notasCopiaIntentos=0;      // sucias = hay cambios sin copiar a la SD; intentos = copias fallidas seguidas     // origen: 0 escrita, 1 voz. aviso: minutos antes (0 = sin aviso)

static long calOrdinal(int y,int m,int d){   // dias desde 1970 (m: 0-11)
  int mm=m+1; y -= (mm<=2); long era=(y>=0?y:y-399)/400; long yoe=y-era*400;
  long doy=(153*(mm+(mm>2?-3:9))+2)/5+d-1; long doe=yoe*365+yoe/4-yoe/100+doy;
  return era*146097+doe-719468;
}
static const int AV_MIN[3] = {15,30,45};
static uint32_t avisoDeMinutos(int m){                      // convierte un aviso antiguo (un solo valor en minutos) a mascara
  if(m<=0) return 0;
  for(int i=0;i<3;i++) if(m==AV_MIN[i]) return 1UL<<i;
  if(m%1440==0 && m/1440<=7) return 1UL<<(14+m/1440);
  if(m%60==0 && m/60<=12) return 1UL<<(2+m/60);
  return 0;
}
int avisoLista(uint32_t mask,int* out,int maxN){            // minutos de antelacion de cada aviso marcado (para programar los despertares)
  int n=0;
  for(int i=0;i<3 && n<maxN;i++) if(mask&(1UL<<i)) out[n++]=AV_MIN[i];
  for(int h=1;h<=12 && n<maxN;h++) if(mask&(1UL<<(2+h))) out[n++]=h*60;
  for(int d=1;d<=7 && n<maxN;d++) if(mask&(1UL<<(14+d))) out[n++]=d*1440;
  return n;
}
static long notaClave(int anio,int mes,int dia,int hora,int min){ return ((((long)anio*12+mes)*32+dia)*24+hora)*60+min; }
#define NOTA_K(n) notaClave((n).anio,(n).mes,(n).dia,(n).hora,(n).min)

void notasGuardar(){
  Preferences p; if(!p.begin("cal",false)) return;
  p.putInt("c3",nNotas); if(nNotas>0) p.putBytes("n3",notas,nNotas*sizeof(Nota));
  p.putUChar("sucia",1); p.putInt("cint",0); notasSucias=true; notasCopiaIntentos=0;      // hay cambios: la copia nocturna a la SD se hara esta noche
  p.end();
}
void notasCopiaResultado(bool ok){                          // resultado de la copia nocturna
  Preferences p; if(!p.begin("cal",false)) return;
  if(ok){ p.putUChar("sucia",0); p.putInt("cint",0); notasSucias=false; notasCopiaIntentos=0; }
  else { notasCopiaIntentos++; p.putInt("cint",notasCopiaIntentos); }
  p.end();
}
void notasCargar(){
  nNotas=0; bool migrar=false; Preferences p; if(!p.begin("cal",false)) return;
  notasSucias=(p.getUChar("sucia",0)!=0); notasCopiaIntentos=p.getInt("cint",0);
  int c=p.getInt("c3",-1);
  if(c>=0){
    if(c>0 && c<=NOTAS_MAX){ size_t got=p.getBytes("n3",notas,c*sizeof(Nota)); if(got==(size_t)c*sizeof(Nota)) nNotas=c; }
  } else {
    int c2=p.getInt("c2",-1);
    if(c2>0 && c2<=NOTAS_MAX){                                   // formato anterior: varios avisos, todos con sonido
      struct NotaV2 { uint16_t anio; uint8_t mes,dia,hora,min; uint8_t origen,marca; uint32_t aviso; char txt[NOTA_TXT]; };
      static NotaV2 v2[NOTAS_MAX];
      size_t got=p.getBytes("n2",v2,c2*sizeof(NotaV2));
      if(got==(size_t)c2*sizeof(NotaV2)){
        for(int i=0;i<c2;i++){
          Nota& n=notas[i]; memset(&n,0,sizeof(n));
          n.anio=v2[i].anio; n.mes=v2[i].mes; n.dia=v2[i].dia; n.hora=v2[i].hora; n.min=v2[i].min;
          n.origen=v2[i].origen; n.aviso=v2[i].aviso; memcpy(n.txt,v2[i].txt,NOTA_TXT);
        }
        nNotas=c2; migrar=true;
      }
    } else {                                                     // formato mas antiguo: un solo aviso en minutos
      struct NotaV1 { uint16_t anio; uint8_t mes,dia,hora,min; uint16_t aviso; uint8_t origen,marca; char txt[NOTA_TXT]; };
      int c1=p.getInt("c",0);
      if(c1>0 && c1<=NOTAS_MAX){
        static NotaV1 viejas[NOTAS_MAX];
        size_t got=p.getBytes("n",viejas,c1*sizeof(NotaV1));
        if(got==(size_t)c1*sizeof(NotaV1)){
          for(int i=0;i<c1;i++){
            Nota& n=notas[i]; memset(&n,0,sizeof(n));
            n.anio=viejas[i].anio; n.mes=viejas[i].mes; n.dia=viejas[i].dia; n.hora=viejas[i].hora; n.min=viejas[i].min;
            n.origen=viejas[i].origen; n.aviso=avisoDeMinutos(viejas[i].aviso); memcpy(n.txt,viejas[i].txt,NOTA_TXT);
          }
          nNotas=c1; migrar=true;
        }
      }
    }
  }
  if(!p.isKey("sucia") && nNotas>0){ p.putUChar("sucia",1); notasSucias=true; }      // primera vez con esta version: las notas existentes se copiaran
  p.end();
  for(int i=0;i<nNotas;i++) notas[i].marca=0;
  if(migrar){
    notasGuardar();
    Preferences q; if(q.begin("cal",false)){ q.remove("n"); q.remove("c"); q.remove("n2"); q.remove("c2"); q.end(); }   // formatos antiguos ya convertidos
  }
}
void notasPurgar(){                          // borra las notas con mas de 7 dias de antiguedad
  if(!astroHoraOk()) return;
  time_t n=time(nullptr); struct tm t; localtime_r(&n,&t);
  long hoy=calOrdinal(t.tm_year+1900,t.tm_mon,t.tm_mday); int k=0;
  for(int i=0;i<nNotas;i++){
    long f=calOrdinal(notas[i].anio,notas[i].mes,notas[i].dia);
    if(hoy-f<=7){ if(k!=i) notas[k]=notas[i]; k++; }
  }
  if(k!=nNotas){ nNotas=k; notasGuardar(); }
}
// ---- instantes de los avisos ----
static time_t notaInstante(int a,int m,int d,int h,int mi){
  struct tm t; memset(&t,0,sizeof(t)); t.tm_year=a-1900; t.tm_mon=m; t.tm_mday=d; t.tm_hour=h; t.tm_min=mi; t.tm_isdst=-1;
  return mktime(&t);
}
// Cuando salta el aviso k de una nota. Dias: la misma hora de la nota, N dias antes. Horas y minutos: se resta ese tiempo.
static time_t avisoInstante(int a,int m,int d,int h,int mi,int k){
  if(k>=15){
    struct tm t; memset(&t,0,sizeof(t)); t.tm_year=a-1900; t.tm_mon=m; t.tm_mday=d-(k-14); t.tm_hour=h; t.tm_min=mi; t.tm_isdst=-1;
    return mktime(&t);
  }
  time_t base=notaInstante(a,m,d,h,mi);
  if(k>=3) return base-(time_t)(k-2)*3600;
  return base-(time_t)AV_MIN[k]*60;
}
int notasAvisosDescartados=0;
static void notaPodarPorIndice(int i){                      // quita de la nota los avisos cuya hora ya paso
  if(i<0 || i>=nNotas || !astroHoraOk()) return;
  time_t ahora=time(nullptr);
  for(int k=0;k<22;k++){
    uint32_t bit=1UL<<k;
    if(notas[i].aviso&bit){
      time_t t=avisoInstante(notas[i].anio,notas[i].mes,notas[i].dia,notas[i].hora,notas[i].min,k);
      if(t<=ahora){ notas[i].aviso&=~bit; notas[i].silencio&=~bit; notasAvisosDescartados++; }
    }
  }
}
bool notasHayAvisos(){                                      // true si alguna nota tiene algun aviso programado
  for(int i=0;i<nNotas;i++) if(notas[i].aviso) return true;
  return false;
}
uint32_t avisosSegHasta(time_t ahora){                      // segundos hasta el proximo aviso futuro (0 = ninguno)
  time_t mejor=0;
  for(int i=0;i<nNotas;i++) for(int k=0;k<22;k++) if(notas[i].aviso&(1UL<<k)){
    time_t t=avisoInstante(notas[i].anio,notas[i].mes,notas[i].dia,notas[i].hora,notas[i].min,k);
    if(t>ahora && (mejor==0 || t<mejor)) mejor=t;
  }
  return mejor ? (uint32_t)(mejor-ahora) : 0;
}
static void notifAgregar(int i,int k,time_t cuando);   // definida junto a las notificaciones
static bool avisoVencido(time_t ahora,int &idx,int &kk){    // aviso cuya hora ha llegado y no se ha aceptado (hasta 1 h despues de la nota)
  time_t mejor=0; idx=-1; kk=-1;
  for(int i=0;i<nNotas;i++) for(int k=0;k<22;k++) if(notas[i].aviso&(1UL<<k)){
    time_t t=avisoInstante(notas[i].anio,notas[i].mes,notas[i].dia,notas[i].hora,notas[i].min,k);
    time_t base=notaInstante(notas[i].anio,notas[i].mes,notas[i].dia,notas[i].hora,notas[i].min);
    if(t<=ahora+2 && ahora<=base+3600 && (mejor==0 || t<mejor)){ mejor=t; idx=i; kk=k; }
  }
  return idx>=0;
}
static void avisosLimpiarCaducados(time_t ahora){           // avisos de notas que ocurrieron hace mas de 1 h
  bool cambio=false;
  for(int i=0;i<nNotas;i++){
    if(!notas[i].aviso) continue;
    time_t base=notaInstante(notas[i].anio,notas[i].mes,notas[i].dia,notas[i].hora,notas[i].min);
    if(ahora>base+3600){                                       // aviso perdido (equipo apagado, CrossPoint...): pasa a notificaciones
      for(int k=0;k<22;k++) if(notas[i].aviso&(1UL<<k)) notifAgregar(i,k,avisoInstante(notas[i].anio,notas[i].mes,notas[i].dia,notas[i].hora,notas[i].min,k));
      notas[i].aviso=0; notas[i].silencio=0; cambio=true;
    }
  }
  if(cambio) notasGuardar();
}
void notasOrdenar(){                                         // tras cambiar la hora de una nota
  for(int i=1;i<nNotas;i++){ Nota tmp=notas[i]; int j=i-1; while(j>=0 && NOTA_K(notas[j])>NOTA_K(tmp)){ notas[j+1]=notas[j]; j--; } notas[j+1]=tmp; }
}
static bool notasInsertar(int a,int m,int d,int h,int mi,uint32_t aviso,uint32_t silencio,int origen,const char* s){
  if(nNotas>=NOTAS_MAX) return false;
  Nota nn; memset(&nn,0,sizeof(nn)); nn.anio=a; nn.mes=m; nn.dia=d; nn.hora=h; nn.min=mi; nn.aviso=aviso; nn.silencio=silencio&aviso; nn.origen=origen;
  strlcpy(nn.txt,s,NOTA_TXT);
  int i=nNotas++; notas[i]=nn;
  while(i>0 && NOTA_K(notas[i-1])>NOTA_K(notas[i])){ Nota tmp=notas[i-1]; notas[i-1]=notas[i]; notas[i]=tmp; i--; }   // ordenar por fecha
  notaPodarPorIndice(i);                                      // los avisos que ya han pasado se descartan
  return true;
}
bool notasAnadir(int a,int m,int d,int h,int mi,uint32_t aviso,uint32_t silencio,int origen,const char* s){
  if(!notasInsertar(a,m,d,h,mi,aviso,silencio,origen,s)) return false;
  notasGuardar(); return true;
}
bool calTieneNotas(int a,int m,int d){
  for(int i=0;i<nNotas;i++) if(notas[i].anio==a && notas[i].mes==m && notas[i].dia==d) return true;
  return false;
}

// ---- textos (es, en, pt, fr, it, de) ----
static const char* const T_HORA[6]   = {"Hora","Hour","Hora","Heure","Ora","Std"};
static const char* const T_MINU[6]   = {"Min","Min","Min","Min","Min","Min"};
static const char* const T_AVISO[6]  = {"Aviso","Alert","Aviso","Alerte","Avviso","Alarm"};
static const char* const T_SINAV[6]  = {"Sin aviso","No alert","Sem aviso","Sans alerte","Nessun avviso","Kein Alarm"};
static const char* const T_ANTES[6]  = {"antes","before","antes","avant","prima","vorher"};
static const char* const T_UD[6]     = {"d","d","d","j","g","T"};
static const char* const T_UH[6]     = {"h","h","h","h","h","Std"};
static const char* const T_VOZ[6]    = {"Voz","Voice","Voz","Voix","Voce","Sprache"};
static const char* const T_TECL[6]   = {"Teclado","Keyboard","Teclado","Clavier","Tastiera","Tastatur"};
static const char* const T_BORR[6]   = {"Borrar","Delete","Apagar","Effacer","Elimina","Loeschen"};
static const char* const T_MOVER[6]    = {"Mover","Move","Mover","Deplacer","Sposta","Verschieben"};
static const char* const T_EDIT[6]   = {"Editar","Edit","Editar","Modifier","Modifica","Aendern"};
static const char* const T_VER[6]    = {"Ver","View","Ver","Voir","Vedi","Ansehen"};
static const char* const T_MENUB[6]  = {"Menu","Menu","Menu","Menu","Menu","Menu"};
static const char* const T_SINNOT[6] = {"Sin notas","No notes","Sem notas","Pas de notes","Nessuna nota","Keine Notizen"};
static const char* const T_ACEPT[6]  = {"Aceptar","OK","Aceitar","Accepter","OK","OK"};
static const char* const T_CANC[6]   = {"Cancelar","Cancel","Cancelar","Annuler","Annulla","Abbruch"};
static const char* const T_GUARD[6]  = {"Guardar","Save","Guardar","Enregistrer","Salva","Speichern"};
static const char* const T_ESCR[6]   = {"Escribe la nota","Write the note","Escreva a nota","Ecrivez la note","Scrivi la nota","Notiz schreiben"};
static const char* const T_LLENO[6]  = {"Memoria de notas llena","Notes memory full","Memoria de notas cheia","Memoire des notes pleine","Memoria note piena","Notizspeicher voll"};
static const char* const T_VOZPROX[6]= {"Notas de voz: proximamente","Voice notes: coming soon","Notas de voz: em breve","Notes vocales : bientot","Note vocali: in arrivo","Sprachnotizen: demnaechst"};
static const char* const T_AV_PASADO[6]= {"Aviso ya pasado: descartado","Alert already past: dropped","Aviso ja passou: descartado","Alerte deja passee : ignoree","Avviso gia passato: scartato","Erinnerung vorbei: verworfen"};
static const char* const T_AV_LEY[6]   = {"Negro: con sonido   Gris: sin sonido","Black: sound   Grey: silent","Preto: com som   Cinza: sem som","Noir : son   Gris : muet","Nero: suono   Grigio: muto","Schwarz: Ton   Grau: stumm"};
static const char* const T_AVT[6]      = {"AVISO","ALERT","AVISO","ALERTE","AVVISO","ERINNERUNG"};
static const char* const T_NOMARC[6] = {"Marca una nota","Tick a note","Marque uma nota","Cochez une note","Seleziona una nota","Notiz markieren"};

// ---- estado de la pantalla del dia ----
int diaH=9, diaM=0, diaScroll=0; uint32_t diaAviso=0, diaSilencio=0;
static const int DIA_FILAS=5, DIA_FILA_H=42, DIA_LY=112;      // lista de notas: 5 filas de 42 px

static int notasDelDia(int* idx){            // indices de las notas del dia seleccionado
  int n=0;
  for(int i=0;i<nNotas;i++) if(notas[i].anio==calAnio && notas[i].mes==calMes && notas[i].dia==calSel) idx[n++]=i;
  return n;
}
static int diaPrimeraMarcada(){               // primera nota marcada del dia (indice en notas[]) o -1
  for(int i=0;i<nNotas;i++) if(notas[i].marca && notas[i].anio==calAnio && notas[i].mes==calMes && notas[i].dia==calSel) return i;
  return -1;
}
static void diaLimpiarMarcas(){ for(int i=0;i<nNotas;i++) notas[i].marca=0; }
static void diaDefectosNota(){                               // hora y avisos por defecto de una nota nueva
  diaAviso=0; diaSilencio=0; diaH=9; diaM=0;
  int a,m,d;
  if(calHoy(a,m,d) && a==calAnio && m==calMes && d==calSel){
    time_t n=time(nullptr); struct tm t; localtime_r(&n,&t);
    diaH=t.tm_hour; diaM=((t.tm_min+4)/5)*5; if(diaM>=60){ diaM=0; diaH=(diaH+1)%24; }
  }
}
void diaEntrar(){
  diaScroll=0;
  for(int i=0;i<nNotas;i++) notas[i].marca=0;
  diaDefectosNota();
}

static void calCabeceraIcono(){              // luna al entrar en suspension, tres rayitas si no (como las pantallas resumen)
  if(iconoLunaVisible) dibujarLunaMenguante(32,18,8); else iconoMenu(20,10);
}
static void calBoton(int x,int y,int w,int h,const char* s,int tam,bool inv=false);
static void calBoton(int x,int y,int w,int h,const char* s,int tam,bool inv){
  display.drawRect(x,y,w,h,NEGRO); display.drawRect(x+1,y+1,w-2,h-2,NEGRO);
  display.fillRect(x+2,y+2,w-4,h-4,inv?NEGRO:BLANCO);
  int ty=y+(h-7*tam)/2;
  txtCentrado(s,x+w/2,ty,tam,true,inv?BLANCO:NEGRO);
}
static void recortarTxt(const char* s,char* out,size_t osz,int maxCh){   // recorta por caracteres UTF-8 y pone ...
  int tot=0; for(const char* p=s;*p;p++) if(((uint8_t)*p&0xC0)!=0x80) tot++;
  int lim=(tot<=maxCh)?tot:maxCh-3; int ch=0; size_t o=0;
  for(const char* p=s;*p;){
    int len=((uint8_t)*p<0x80)?1:((uint8_t)*p<0xE0)?2:((uint8_t)*p<0xF0)?3:4;
    if(ch>=lim) break;
    if(o+len+4>=osz) break;
    for(int k=0;k<len && *p;k++) out[o++]=*p++;
    ch++;
  }
  if(tot>maxCh){ out[o++]='.'; out[o++]='.'; out[o++]='.'; }
  out[o]=0;
}
static int calEnvolver(const char* s,int maxCh,char out[][128],int maxL){   // parte el texto en lineas
  int nl=0; const char* p=s;
  while(*p && nl<maxL){
    while(*p==' ') p++;
    if(!*p) break;
    const char* q=p; int ch=0; const char* ultEsp=nullptr;
    while(*q && ch<maxCh){
      if(*q==' ') ultEsp=q;
      uint8_t c=(uint8_t)*q; int len=(c<0x80)?1:(c<0xE0)?2:(c<0xF0)?3:4;
      for(int k=0;k<len && *q;k++) q++;
      ch++;
    }
    const char* corte=q;
    if(*q && ultEsp && ultEsp>p) corte=ultEsp;
    size_t n=corte-p; if(n>127) n=127;
    memcpy(out[nl],p,n); out[nl][n]=0; nl++;
    p=corte;
  }
  return nl;
}
static void calFechaTexto(char* out,size_t sz){   // cabecera del dia segun el formato de fecha elegido
  int l=idioma(); char mes[24]; strlcpy(mes,meses[l][calMes],sizeof(mes)); if(mes[0]>='a' && mes[0]<='z') mes[0]-=32;
  if(cfg.fmt==1)      snprintf(out,sz,"%s %d, %d",mes,calSel,calAnio);       // mes dia ano
  else if(cfg.fmt==2) snprintf(out,sz,"%04d-%02d-%02d",calAnio,calMes+1,calSel);
  else                snprintf(out,sz,"%d %s %d",calSel,mes,calAnio);        // dia mes ano
}
static void avisoTexto(uint32_t m,uint32_t sl,char* out,size_t sz){   // p. ej. "5d 1d (2h) 30min": entre parentesis = sin sonido
  int l=idioma(); out[0]=0;
  if(!m){ strlcpy(out,T_SINAV[l],sz); return; }
  size_t o=0; char t[28]; char u[16];
  for(int d=7;d>=1;d--) if(m&(1UL<<(14+d))){ snprintf(u,sizeof(u),"%d%s",d,T_UD[l]); if(sl&(1UL<<(14+d))) snprintf(t,sizeof(t),"(%s) ",u); else snprintf(t,sizeof(t),"%s ",u); if(o+strlen(t)<sz){ strcpy(out+o,t); o+=strlen(t); } }
  for(int h=12;h>=1;h--) if(m&(1UL<<(2+h))){ snprintf(u,sizeof(u),"%d%s",h,T_UH[l]); if(sl&(1UL<<(2+h))) snprintf(t,sizeof(t),"(%s) ",u); else snprintf(t,sizeof(t),"%s ",u); if(o+strlen(t)<sz){ strcpy(out+o,t); o+=strlen(t); } }
  for(int i=2;i>=0;i--) if(m&(1UL<<i)){ snprintf(u,sizeof(u),"%dmin",AV_MIN[i]); if(sl&(1UL<<i)) snprintf(t,sizeof(t),"(%s) ",u); else snprintf(t,sizeof(t),"%s ",u); if(o+strlen(t)<sz){ strcpy(out+o,t); o+=strlen(t); } }
  while(o>0 && out[o-1]==' ') out[--o]=0;
}

const unsigned char icon_btn_voz_24[] PROGMEM = {
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x03, 0x00, 0x40,
  0x07, 0x99, 0xe0,
  0x0f, 0xff, 0xf0,
  0x1c, 0xff, 0x38,
  0x18, 0x00, 0x18,
  0x38, 0x00, 0x0c,
  0x7c, 0x1c, 0x3e,
  0x7f, 0xff, 0xfe,
  0x33, 0xe7, 0xce,
  0x30, 0x00, 0x0c,
  0x38, 0x00, 0x1c,
  0x18, 0x00, 0x18,
  0x1c, 0x00, 0x38,
  0x0f, 0x81, 0xf0,
  0x07, 0xff, 0xe0,
  0x00, 0xff, 0x00,
  0x00, 0x18, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00
};
const unsigned char icon_btn_teclado_24[] PROGMEM = {
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x0f, 0xff, 0xf0,
  0x1f, 0xff, 0xf8,
  0x38, 0x00, 0x1c,
  0x30, 0x00, 0x0c,
  0x30, 0x18, 0x0c,
  0x30, 0x3c, 0x0c,
  0x30, 0x3c, 0x0c,
  0x30, 0x3c, 0x0c,
  0x30, 0x66, 0x0c,
  0x30, 0x66, 0x0c,
  0x30, 0xe7, 0x0c,
  0x30, 0xff, 0x0c,
  0x30, 0xff, 0x8c,
  0x31, 0x81, 0x8c,
  0x31, 0x81, 0x8c,
  0x30, 0x00, 0x0c,
  0x30, 0x00, 0x0c,
  0x38, 0x00, 0x1c,
  0x1f, 0xff, 0xf8,
  0x0f, 0xff, 0xf0,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00
};
const unsigned char icon_btn_editar_24[] PROGMEM = {
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x60,
  0x00, 0x00, 0xf0,
  0x00, 0x01, 0xf8,
  0x00, 0x03, 0xfc,
  0x00, 0x07, 0xfc,
  0x00, 0x0f, 0xf8,
  0x00, 0x1f, 0xc0,
  0x00, 0x3f, 0x80,
  0x00, 0x7f, 0x00,
  0x00, 0xfe, 0x00,
  0x01, 0xfc, 0x00,
  0x07, 0xf8, 0x00,
  0x07, 0xf0, 0x00,
  0x07, 0xe0, 0x00,
  0x0f, 0xc0, 0x00,
  0x0f, 0xc0, 0x00,
  0x1f, 0x00, 0x00,
  0x18, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00
};
const unsigned char icon_btn_borrar_24[] PROGMEM = {
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x01, 0xc0,
  0x00, 0x03, 0xc0,
  0x00, 0x0f, 0xe0,
  0x00, 0x1f, 0xf0,
  0x00, 0x7f, 0xf8,
  0x00, 0xff, 0xf8,
  0x03, 0xff, 0xfc,
  0x07, 0xff, 0xfe,
  0x0e, 0x3f, 0xfe,
  0x3c, 0x3f, 0xfe,
  0x78, 0x1f, 0xfc,
  0x70, 0x0f, 0xf0,
  0x70, 0x0f, 0xe0,
  0x38, 0x07, 0xc0,
  0x18, 0x0f, 0x00,
  0x0c, 0x1e, 0x00,
  0x0e, 0x38, 0x00,
  0x07, 0xf0, 0x00,
  0x03, 0xc0, 0x00,
  0x03, 0x80, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00
};
const unsigned char icon_btn_ver_24[] PROGMEM = {
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x18, 0x00,
  0x00, 0xff, 0x00,
  0x01, 0xff, 0x80,
  0x03, 0x81, 0xe0,
  0x07, 0x00, 0xf0,
  0x0e, 0x3c, 0x78,
  0x1c, 0x7e, 0x38,
  0x38, 0xff, 0x1c,
  0x30, 0xff, 0x0e,
  0x30, 0xff, 0x0e,
  0x38, 0xff, 0x1c,
  0x1c, 0x7e, 0x38,
  0x0e, 0x3c, 0x78,
  0x07, 0x00, 0xf0,
  0x03, 0x81, 0xe0,
  0x01, 0xff, 0x80,
  0x00, 0xff, 0x00,
  0x00, 0x18, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00
};
const unsigned char icon_btn_menu_24[] PROGMEM = {
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x3f, 0xff, 0xfc,
  0x3f, 0xff, 0xfc,
  0x3f, 0xff, 0xfc,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x3f, 0xff, 0xfc,
  0x3f, 0xff, 0xfc,
  0x3f, 0xff, 0xfc,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x3f, 0xff, 0xfc,
  0x3f, 0xff, 0xfc,
  0x3f, 0xff, 0xfc,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00
};
const unsigned char icon_btn_cal_24[] PROGMEM = {
  0x00, 0x00, 0x00,
  0x03, 0x00, 0xc0,
  0x03, 0x00, 0xc0,
  0x03, 0x00, 0xc0,
  0x3f, 0xff, 0xfc,
  0x3f, 0xff, 0xfc,
  0x3f, 0xff, 0xfc,
  0x3f, 0xff, 0xfc,
  0x3f, 0xff, 0xfc,
  0x30, 0x00, 0x0c,
  0x30, 0x00, 0x0c,
  0x30, 0x00, 0x0c,
  0x37, 0x39, 0xcc,
  0x37, 0x39, 0xcc,
  0x36, 0x31, 0x8c,
  0x30, 0x00, 0x0c,
  0x30, 0x00, 0x0c,
  0x37, 0x39, 0xcc,
  0x37, 0x39, 0xcc,
  0x36, 0x31, 0x8c,
  0x3f, 0xff, 0xfc,
  0x1f, 0xff, 0xf8,
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00
};
const unsigned char icon_btn_mover_24[] PROGMEM = {
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00,
  0x0c, 0x18, 0x00,
  0x0c, 0x18, 0x00,
  0x7f, 0xff, 0x00,
  0x7f, 0xff, 0x00,
  0x7f, 0xff, 0x00,
  0x7f, 0xff, 0x00,
  0x60, 0x03, 0x00,
  0x60, 0x01, 0x00,
  0x60, 0x01, 0x00,
  0x6c, 0xcd, 0x00,
  0x6c, 0xdd, 0x00,
  0x60, 0x01, 0x00,
  0x60, 0x01, 0x00,
  0x6c, 0xc1, 0x00,
  0x6c, 0xc1, 0x18,
  0x6c, 0xc1, 0x1c,
  0x60, 0x07, 0xfe,
  0x60, 0x07, 0xfe,
  0x60, 0x03, 0x1c,
  0x7f, 0xff, 0x18,
  0x3f, 0xfe, 0x00,
  0x00, 0x00, 0x00
};
// Boton con icono de 24x24 delante del nombre (icono + texto centrados juntos)
static void calBotonIcono(int x,int y,int w,int h,const char* s,int tam,const unsigned char* ic);
static void calBotonIcono(int x,int y,int w,int h,const char* s,int tam,const unsigned char* ic){
  display.drawRect(x,y,w,h,NEGRO); display.drawRect(x+1,y+1,w-2,h-2,NEGRO);
  int total=24+8+anchoTxt(s,tam); int x0=x+(w-total)/2; if(x0<x+4) x0=x+4;
  display.drawBitmap(x0,y+(h-24)/2,ic,24,24,NEGRO);
  txt(s,x0+32,y+(h-7*tam)/2,tam,true,NEGRO);
}
void dibujarDia(){
  int l=idioma(); char b[160];
  display.fillScreen(BLANCO);
  calCabeceraIcono();
  dibujarBateria(700,10,nivelBateria,cargando);
  calFechaTexto(b,sizeof(b)); txtCentrado(b,400,12,3,true);
  display.drawFastHLine(20,52,760,NEGRO);

  // hora / minuto / aviso
  int mk=diaPrimeraMarcada();                                          // con una nota marcada, hora/minutos/aviso son LOS DE ESA NOTA (botones en negro)
  snprintf(b,sizeof(b),"%s %02d:%02d",T_HORA[l],(mk>=0)?(int)notas[mk].hora:diaH,(mk>=0)?(int)notas[mk].min:diaM); calBoton(20,60,250,44,b,2,mk>=0);
  char av[48]; avisoTexto(mk>=0 ? notas[mk].aviso : diaAviso, mk>=0 ? notas[mk].silencio : diaSilencio, av, sizeof(av));
  snprintf(b,sizeof(b),"%s: %s",T_AVISO[l],av);
  char rec[64]; recortarTxt(b,rec,sizeof(rec),38); calBoton(282,60,498,44,rec,2,mk>=0);

  // lista de notas del dia
  int idx[NOTAS_MAX]; int n=notasDelDia(idx);
  if(diaScroll>n-DIA_FILAS){ diaScroll=n-DIA_FILAS; }
  if(diaScroll<0){ diaScroll=0; }
  display.drawRect(20,DIA_LY-2,760,DIA_FILAS*DIA_FILA_H+4,NEGRO);
  if(n==0) txtCentrado(T_SINNOT[l],370,DIA_LY+DIA_FILAS*DIA_FILA_H/2-8,2,false);
  for(int r=0;r<DIA_FILAS && diaScroll+r<n;r++){
    const Nota& nt=notas[idx[diaScroll+r]]; int y=DIA_LY+r*DIA_FILA_H;
    if(r>0) display.drawFastHLine(20,y,(n>DIA_FILAS)?704:760,NEGRO);
    display.drawRect(30,y+7,28,28,NEGRO); display.drawRect(31,y+8,26,26,NEGRO);        // casilla
    if(nt.marca){ for(int k=-1;k<=1;k++){ display.drawLine(34+k,y+11,53+k,y+30,NEGRO); display.drawLine(53+k,y+11,34+k,y+30,NEGRO); } }
    int xr=(n>DIA_FILAS)?716:772; int wm=0; char ab2[40]; ab2[0]=0;
    if(nt.aviso){                                                                       // avisos programados, a la derecha
      char am[48]; avisoTexto(nt.aviso,nt.silencio,am,sizeof(am)); char ab[56]; snprintf(ab,sizeof(ab),"[%s]",am);
      recortarTxt(ab,ab2,sizeof(ab2),18); wm=(int)strlen(ab2)*12+12;
    }
    char lin[200]; snprintf(lin,sizeof(lin),"%02d:%02d %s",nt.hora,nt.min,nt.txt);
    char rc[200]; recortarTxt(lin,rc,sizeof(rc),(xr-72-wm)/12);
    txt(rc,72,y+13,2,false,NEGRO);
    if(ab2[0]) txtDerecha(ab2,xr,y+13,2,false,NEGRO);
  }
  if(n>DIA_FILAS){                                                                      // flechas de desplazamiento
    display.drawFastVLine(724,DIA_LY-2,DIA_FILAS*DIA_FILA_H+4,NEGRO);                  // las flechas quedan dentro del cuadro
    display.drawFastHLine(724,DIA_LY+DIA_FILAS*DIA_FILA_H/2,56,NEGRO);
    display.fillTriangle(752,DIA_LY+30,738,DIA_LY+60,766,DIA_LY+60,NEGRO);
    display.fillTriangle(752,DIA_LY+180,738,DIA_LY+150,766,DIA_LY+150,NEGRO);
  }
  // botones
  calBotonIcono(20,332,144,56,T_VOZ[l],2,icon_btn_voz_24);   calBotonIcono(174,332,144,56,T_TECL[l],2,icon_btn_teclado_24);
  calBotonIcono(328,332,144,56,T_EDIT[l],2,icon_btn_editar_24); calBotonIcono(482,332,144,56,T_BORR[l],2,icon_btn_borrar_24);
  calBotonIcono(636,332,144,56,T_VER[l],2,icon_btn_ver_24);
  calBotonIcono(20,400,245,56,T_MOVER[l],2,icon_btn_mover_24); calBotonIcono(277,400,246,56,T_CAL_ETQ[l],2,icon_btn_cal_24); calBotonIcono(535,400,245,56,T_MENUB[l],2,icon_btn_menu_24);
  refrescar();
}

// ---- utilidades de dialogo ----
static bool calEsperarToque(int &x,int &y,unsigned long ms){
  unsigned long t0=millis();
  while(millis()-t0<ms){ int g=leerGesto(x,y); if(g==1) return true; delay(30); yield(); }
  return false;
}
static void calPantallaTexto(const char* a,const char* b){      // como "Actualizando datos": logo arriba y texto grande centrado, sin recuadro
  display.fillScreen(BLANCO);
  dibujarLogoEspera(20);
  int sz=4; while(sz>2 && anchoTxt(a,sz)>760) sz--;
  txtCentrado(a,400,220,sz,true);
  if(b && b[0]){ int s2=3; while(s2>2 && anchoTxt(b,s2)>760) s2--; txtCentrado(b,400,285,s2,false); }
  refrescar();
}
static void calMensaje(const char* a,const char* b,int ms){
  calPantallaTexto(a,b); delay(ms); vaciarToques();
}
static void diaAvisarDescartados(){                         // si al guardar se descartaron avisos que ya habian pasado, se avisa
  if(notasAvisosDescartados>0){ notasAvisosDescartados=0; calMensaje(T_AV_PASADO[idioma()],"",2200); }
}
// Selector en cuadricula. Devuelve el indice elegido o -1 si se cancela.
static int calSelector(const char* titulo,int n,const char* const* etq,int cols,int actual,int tam){
  int l=idioma(); int rows=(n+cols-1)/cols; int cw=760/cols; int ch=(330/rows<78)?330/rows:78;
  display.fillScreen(BLANCO);
  txtCentrado(titulo,400,14,3,true); display.drawFastHLine(20,52,760,NEGRO);
  for(int i=0;i<n;i++){
    int x=20+(i%cols)*cw, y=66+(i/cols)*ch;
    calBoton(x+2,y+2,cw-4,ch-4,etq[i],tam,i==actual);
  }
  calBoton(300,414,200,52,T_CANC[l],2);
  refPeso=3; refrescar(); vaciarToques();
  int tx,ty;
  while(calEsperarToque(tx,ty,45000)){
    if(ty>=414 && tx>=300 && tx<500) return -1;
    if(ty>=66 && ty<66+rows*ch && tx>=20 && tx<20+cols*cw){
      int i=((ty-66)/ch)*cols+(tx-20)/cw; if(i>=0 && i<n) return i;
    }
  }
  return -1;
}
// ---- hora y minutos en una sola pantalla: dos cuadros (horas 00-23 y minutos de 5 en 5) ----
static const char* const T_HM_HOR[6] = {"Hora","Hour","Hora","Heure","Ora","Stunde"};
static const char* const T_HM_MIN[6] = {"Minutos","Minutes","Minutos","Minutes","Minuti","Minuten"};
// elemento k: 0-23 horas, 24-35 minutos (0,5,...,55)
static void hmRect(int k,int &x,int &y,int &w,int &h){
  if(k<24){ w=84; h=50; x=30+(k%8)*93; y=84+(k/8)*58; }              // 8 columnas x 3 filas
  else { int i=k-24; w=114; h=50; x=30+(i%6)*125; y=294+(i/6)*58; }  // 6 columnas x 2 filas
}
static void hmBoton(int k,int h,int m){
  int x,y,w,hg; hmRect(k,x,y,w,hg); char b[8];
  bool sel=(k<24) ? (k==h) : ((k-24)*5==m);
  snprintf(b,sizeof(b),"%02d",(k<24)?k:(k-24)*5);
  calBoton(x,y,w,hg,b,3,sel);
}
static void hmDibujar(int h,int m){
  int l=idioma();
  display.fillScreen(BLANCO);
  txtCentrado(T_HORA[l],400,12,3,true); display.drawFastHLine(20,52,760,NEGRO);
  display.drawRect(20,58,760,202,NEGRO);  txt(T_HM_HOR[l],30,64,2,true,NEGRO);
  display.drawRect(20,268,760,144,NEGRO); txt(T_HM_MIN[l],30,274,2,true,NEGRO);
  for(int k=0;k<36;k++) hmBoton(k,h,m);
  calBoton(20,420,373,52,T_CANC[l],2); calBoton(407,420,373,52,T_ACEPT[l],2);
  refPeso=3; refrescar();
}
// Elegir una hora solo la marca; elegir unos minutos acepta directamente (hora y minutos). Aceptar sirve para cambiar solo la hora.
static bool calHoraMin(int &hh,int &mm){
  int h=hh, m=mm; hmDibujar(h,m); vaciarToques();
  int tx,ty;
  while(calEsperarToque(tx,ty,60000)){
    if(ty>=420 && ty<472){ if(tx<400) return false; hh=h; mm=m; return true; }     // Cancelar / Aceptar
    for(int k=0;k<36;k++){
      int x,y,w,hg; hmRect(k,x,y,w,hg);
      if(tx>=x && tx<x+w && ty>=y && ty<y+hg){
        if(k<24){ int viejo=h; h=k; hmBoton(viejo,h,m); hmBoton(h,h,m); display.updatePartial(20,58,760,202); }
        else { hh=h; mm=(k-24)*5; return true; }
        break;
      }
    }
  }
  return false;
}
static void diaAplicarMarcadasHM(int h,int m){                  // cambia hora y minutos de las notas marcadas del dia
  for(int i=0;i<nNotas;i++) if(notas[i].marca && notas[i].anio==calAnio && notas[i].mes==calMes && notas[i].dia==calSel){
    notas[i].hora=h; notas[i].min=m; notaPodarPorIndice(i);
  }
  notasOrdenar(); notasGuardar(); diaAvisarDescartados();
}
void diaElegirHoraMin(){
  int mk=diaPrimeraMarcada(); int h=(mk>=0)?(int)notas[mk].hora:diaH, m=(mk>=0)?(int)notas[mk].min:diaM;
  if(calHoraMin(h,m)){ if(mk>=0) diaAplicarMarcadasHM(h,m); else { diaH=h; diaM=m; } }
}
static const char* const T_AV_MIN[6] = {"Minutos antes","Minutes before","Minutos antes","Minutes avant","Minuti prima","Minuten vorher"};
static const char* const T_AV_HOR[6] = {"Horas antes","Hours before","Horas antes","Heures avant","Ore prima","Stunden vorher"};
static const char* const T_AV_DIA[6] = {"Dias antes","Days before","Dias antes","Jours avant","Giorni prima","Tage vorher"};
// elemento k: 0-2 minutos (15,30,45), 3-14 horas (1..12), 15-21 dias (1..7); el bit k de la mascara es su estado
static void avRect(int k,int &x,int &y,int &w,int &h){
  if(k<3){ w=114; h=48; x=30+k*125; y=88; }
  else if(k<15){ int i=k-3; w=114; h=46; x=30+(i%6)*125; y=176+(i/6)*52; }
  else { int i=k-15; w=98; h=48; x=33+i*106; y=316; }
}
static void calBotonGris(int x,int y,int w,int h,const char* t,int tam){     // casilla en gris medio (tramado) con numero con contorno blanco
  display.fillRect(x,y,w,h,BLANCO);
  for(int yy=y+2;yy<y+h-2;yy++) for(int xx=x+2+((yy&1)?1:0);xx<x+w-2;xx+=2) display.drawPixel(xx,yy,NEGRO);
  display.drawRect(x,y,w,h,NEGRO); display.drawRect(x+1,y+1,w-2,h-2,NEGRO);
  int tx0=x+(w-anchoTxt(t,tam))/2, ty0=y+(h-7*tam)/2;
  for(int dy=-2;dy<=2;dy+=2) for(int dx=-2;dx<=2;dx+=2) if(dx||dy) txt(t,tx0+dx,ty0+dy,tam,true,BLANCO);
  txt(t,tx0,ty0,tam,true,NEGRO);
}
static void avBoton(int k,uint32_t m,uint32_t sl){
  int x,y,w,h; avRect(k,x,y,w,h); char b[8];
  snprintf(b,sizeof(b),"%d",(k<3)?AV_MIN[k]:(k<15)?k-2:k-14);
  if(!((m>>k)&1)) calBoton(x,y,w,h,b,3,false);                // sin aviso: blanco
  else if((sl>>k)&1) calBotonGris(x,y,w,h,b,3);               // aviso sin sonido: gris
  else calBoton(x,y,w,h,b,3,true);                            // aviso con sonido: negro
}
static void avDibujar(uint32_t m,uint32_t sl){
  int l=idioma();
  display.fillScreen(BLANCO);
  txtCentrado(T_AVISO[l],400,12,3,true); display.drawFastHLine(20,52,760,NEGRO);
  display.drawRect(20,58,760,86,NEGRO);  txt(T_AV_MIN[l],30,64,2,true,NEGRO);     // tres cuadros diferenciados
  display.drawRect(20,150,760,134,NEGRO); txt(T_AV_HOR[l],30,156,2,true,NEGRO);
  display.drawRect(20,290,760,84,NEGRO);  txt(T_AV_DIA[l],30,296,2,true,NEGRO);
  for(int k=0;k<22;k++) avBoton(k,m,sl);
  txtCentrado(T_AV_LEY[l],400,379,2,false);
  calBoton(20,396,240,62,T_CANC[l],2); calBoton(280,396,240,62,T_SINAV[l],2); calBoton(540,396,240,62,T_ACEPT[l],2);
  refPeso=3; refrescar();
}
// Cada toque cambia el estado del boton: sin aviso -> con sonido (negro) -> sin sonido (gris) -> sin aviso.
// Solo se refresca ese boton. Devuelve true si se acepta.
static bool calAvisos(uint32_t &mask,uint32_t &sil){
  uint32_t m=mask, sl=sil&mask; avDibujar(m,sl); vaciarToques();
  int tx,ty;
  while(calEsperarToque(tx,ty,60000)){
    if(ty>=396 && ty<458){
      if(tx<266) return false;                                   // cancelar
      if(tx<526){ m=0; sl=0; avDibujar(m,sl); continue; }        // sin aviso: desmarca todo
      mask=m; sil=sl&m; return true;                             // aceptar
    }
    for(int k=0;k<22;k++){
      int x,y,w,h; avRect(k,x,y,w,h);
      if(tx>=x && tx<x+w && ty>=y && ty<y+h){
        uint32_t bit=1UL<<k;
        if(!(m&bit)){ m|=bit; sl&=~bit; }                        // pasa a con sonido
        else if(!(sl&bit)){ sl|=bit; }                           // pasa a sin sonido
        else { m&=~bit; sl&=~bit; }                              // pasa a sin aviso
        avBoton(k,m,sl); display.updatePartial(x,y,w,h); break;
      }
    }
  }
  return false;
}
void diaElegirAviso(){
  int mk=diaPrimeraMarcada();
  uint32_t m=(mk>=0) ? notas[mk].aviso : diaAviso, sl=(mk>=0) ? notas[mk].silencio : diaSilencio;     // nota marcada: se editan sus avisos
  if(calAvisos(m,sl)){
    if(mk>=0){
      for(int i=0;i<nNotas;i++) if(notas[i].marca && notas[i].anio==calAnio && notas[i].mes==calMes && notas[i].dia==calSel){
        notas[i].aviso=m; notas[i].silencio=sl; notaPodarPorIndice(i);
      }
      notasGuardar(); diaAvisarDescartados();
    } else { diaAviso=m; diaSilencio=sl; }
  }
}

// ---- teclado en pantalla ----
static const char* const KB_A[4][10] = {
  {"1","2","3","4","5","6","7","8","9","0"},
  {"q","w","e","r","t","y","u","i","o","p"},
  {"a","s","d","f","g","h","j","k","l","\xC3\xB1"},
  {"z","x","c","v","b","n","m",",",".","-"} };
static const char* const KB_B[4][10] = {
  {"!","?",":",";","(",")","/","+","=","%"},
  {"\xC3\xA1","\xC3\xA9","\xC3\xAD","\xC3\xB3","\xC3\xBA","\xC3\xA0","\xC3\xA8","\xC3\xB9","\xC3\xA2","\xC3\xAA"},
  {"\xC3\xA7","\xC3\xBC","\xC3\xA4","\xC3\xB6","\xC3\xAB","\xC3\xAF","\xC3\xAE","\xC3\xB4","\xC3\xBB","*"},
  {"@","#","&","'","\"","_","<",">","[","]"} };
static bool kbSimb=false, kbMay=false;
static const int KB_Y=160, KB_H=58;

static void kbUpper(const char* s,char* out){                 // mayuscula: ASCII y los acentos que la fuente sabe dibujar
  size_t o=0; for(const char* p=s;*p && o<7;p++){
    uint8_t c=(uint8_t)*p;
    if(c>='a' && c<='z') out[o++]=c-32;
    else if(c==0xC3 && p[1]){
      out[o++]=c; p++; uint8_t d=(uint8_t)*p;
      bool ok=(d==0xA1||d==0xA9||d==0xAD||d==0xB3||d==0xBA||d==0xB1||d==0xA4||d==0xB6||d==0xBC);
      out[o++]=ok?d-0x20:d;
    }
    else out[o++]=c;
  }
  out[o]=0;
}
static void kbCampo(const char* s,int l){
  display.fillRect(20,50,760,104,BLANCO); display.drawRect(20,50,760,104,NEGRO); display.drawRect(21,51,758,102,NEGRO);
  char lin[4][128]; int nl=calEnvolver(s,58,lin,4);
  int y=58; for(int i=0;i<nl && i<3;i++){ txt(lin[i],30,y,2,false,NEGRO); y+=30; }
  int ultW=(nl>0 && nl<=3)?anchoTxt(lin[nl-1],2):0; int cy=58+((nl>0?nl:1)-1)*30; if(nl>3){ cy=58+2*30; ultW=anchoTxt(lin[2],2); }
  display.fillRect(30+ultW,cy+16,12,3,NEGRO);                // cursor
  (void)l;
}
static void kbTeclas(int l){
  display.fillRect(0,KB_Y-2,800,300,BLANCO);
  for(int r=0;r<4;r++) for(int c=0;c<10;c++){
    char b[8]; const char* k=kbSimb?KB_B[r][c]:KB_A[r][c];
    if(kbMay && !kbSimb) kbUpper(k,b); else strlcpy(b,k,sizeof(b));
    int x=20+c*76, y=KB_Y+r*KB_H;
    display.drawRect(x+2,y+2,72,KB_H-4,NEGRO); txtCentrado(b,x+38,y+(KB_H-21)/2,3,false);
  }
  int y=KB_Y+4*KB_H;
  calBoton(22,y+2,86,KB_H-4,"Aa",2,kbMay);
  calBoton(112,y+2,86,KB_H-4,kbSimb?"abc":"#+",2);
  display.drawRect(202,y+2,296,KB_H-4,NEGRO);
  calBoton(502,y+2,86,KB_H-4,"<-",2);
  calBoton(592,y+2,186,KB_H-4,T_GUARD[l],2);
}
static void kbBorrarUno(char* buf){
  size_t n=strlen(buf); if(!n) return; n--; while(n>0 && ((uint8_t)buf[n]&0xC0)==0x80) n--; buf[n]=0;
}
// Devuelve true si se pulsa Guardar. buf contiene el texto.
bool calTeclado(char* buf,size_t cap){
  int l=idioma(); kbSimb=false; kbMay=false;      // buf trae el texto inicial (vacio al crear una nota)
  display.fillScreen(BLANCO);
  txt(T_ESCR[l],20,14,2,true,NEGRO);
  calBoton(620,8,160,36,T_CANC[l],2);
  kbCampo(buf,l); kbTeclas(l); refPeso=3; refrescar(); vaciarToques();
  int tx,ty;
  while(calEsperarToque(tx,ty,90000)){
    if(ty<48){ if(tx>=620) return false; continue; }
    if(ty>=KB_Y && ty<KB_Y+4*KB_H && tx>=20 && tx<780){
      int r=(ty-KB_Y)/KB_H, c=(tx-20)/76; if(r>3||c>9) continue;
      char b[8]; const char* k=kbSimb?KB_B[r][c]:KB_A[r][c];
      if(kbMay && !kbSimb) kbUpper(k,b); else strlcpy(b,k,sizeof(b));
      if(strlen(buf)+strlen(b)<cap){ strcat(buf,b); }
      if(kbMay){ kbMay=false; kbTeclas(l); kbCampo(buf,l); display.updatePartial(0,50,800,420); }
      else { kbCampo(buf,l); display.updatePartial(20,50,760,104); }
    } else if(ty>=KB_Y+4*KB_H && ty<KB_Y+5*KB_H){
      if(tx<110){ kbMay=!kbMay; kbTeclas(l); display.updatePartial(0,KB_Y-2,800,300); }
      else if(tx<200){ kbSimb=!kbSimb; kbTeclas(l); display.updatePartial(0,KB_Y-2,800,300); }
      else if(tx<500){ if(strlen(buf)+1<cap){ strcat(buf," "); kbCampo(buf,l); display.updatePartial(20,50,760,104); } }
      else if(tx<590){ kbBorrarUno(buf); kbCampo(buf,l); display.updatePartial(20,50,760,104); }
      else return buf[0]!=0;
    }
  }
  return false;
}

// ---- acciones de la pantalla del dia ----
void diaAnadirEscrita(){
  char buf[NOTA_TXT]; buf[0]=0;
  if(nNotas>=NOTAS_MAX){ calMensaje(T_LLENO[idioma()],"",1800); return; }
  if(calTeclado(buf,sizeof(buf))){ notasAnadir(calAnio,calMes,calSel,diaH,diaM,diaAviso,diaSilencio,0,buf); diaDefectosNota(); diaAvisarDescartados(); }
}
void diaEditarNota(){                                          // cambia el texto de la nota marcada
  int l=idioma(); int mk=diaPrimeraMarcada();
  if(mk<0){ calMensaje(T_NOMARC[l],"",1200); return; }
  char buf[NOTA_TXT]; strlcpy(buf,notas[mk].txt,sizeof(buf));
  if(calTeclado(buf,sizeof(buf))){ strlcpy(notas[mk].txt,buf,NOTA_TXT); notasGuardar(); }
}
void diaBorrarMarcadas(){
  int k=0;
  for(int i=0;i<nNotas;i++){
    bool delN = notas[i].marca && notas[i].anio==calAnio && notas[i].mes==calMes && notas[i].dia==calSel;
    if(!delN){ if(k!=i) notas[k]=notas[i]; k++; }
  }
  if(k!=nNotas){ nNotas=k; notasGuardar(); }
}
void diaVerNota(){
  int l=idioma(); int idx[NOTAS_MAX]; int n=notasDelDia(idx); int sel=-1;
  for(int i=0;i<n;i++) if(notas[idx[i]].marca){ sel=idx[i]; break; }
  if(sel<0){ calMensaje(T_NOMARC[l],"",1200); return; }
  const Nota& nt=notas[sel]; char b[160];
  display.fillScreen(BLANCO);
  calFechaTexto(b,sizeof(b)); txtCentrado(b,400,12,3,true); display.drawFastHLine(20,52,760,NEGRO);
  char av[48]; avisoTexto(nt.aviso,nt.silencio,av,sizeof(av));
  snprintf(b,sizeof(b),"%02d:%02d   -   %s",nt.hora,nt.min,av); txtCentrado(b,400,66,2,false);
  char lin[8][128]; int nl=calEnvolver(nt.txt,40,lin,8);
  for(int i=0;i<nl;i++) txt(lin[i],40,110+i*36,3,false,NEGRO);
  calBoton(300,414,200,52,T_ACEPT[l],2);
  refPeso=3; refrescar(); vaciarToques();
  int tx,ty; while(calEsperarToque(tx,ty,60000)){ if(ty>=414) break; }
}
// ---- Mover notas a otra fecha: calendario mensual para elegir el dia ----
static const char* const T_MOVIDA[6]     = {"Nota movida al:","Note moved to:","Nota movida para:","Note deplacee au :","Nota spostata al:","Notiz verschoben auf:"};
static const char* const T_FECHA_ANT[6]  = {"Fecha demasiado antigua","Date too old","Data demasiado antiga","Date trop ancienne","Data troppo vecchia","Datum zu alt"};
static const char* const T_FECHA_ANT2[6] = {"Maximo 7 dias atras","Max. 7 days back","Maximo 7 dias atras","7 jours max. en arriere","Max. 7 giorni indietro","Max. 7 Tage zurueck"};
static const char* const T_HOYB[6]       = {"Hoy","Today","Hoje","Auj.","Oggi","Heute"};
static void fechaTexto(int a,int m,int d,char* out,size_t sz);     // definida mas abajo

static int calDiaEnDe(int a,int m,int tx,int ty){               // dia (1..31) bajo el toque en el mes a/m, o 0
  int dm=calDiasMes(a,m);
  int off=(calDiaSemana1(a,m) - cfg.semana + 7) % 7;
  int filas=(off+dm+6)/7, rowH=CAL_GH/filas;
  if(tx<CAL_X0 || tx>=CAL_X0+7*CAL_COLW || ty<CAL_GY || ty>=CAL_GY+filas*rowH) return 0;
  int d=((ty-CAL_GY)/rowH)*7+(tx-CAL_X0)/CAL_COLW-off+1;
  return (d>=1 && d<=dm) ? d : 0;
}
// Dibuja el mes va/vm; (sa,sm,sd) es la fecha actual de la nota, que se marca con un marco doble
static void fpDibujar(int va,int vm,int sa,int sm,int sd){
  int l=idioma();
  display.fillScreen(BLANCO);
  calBoton(20,8,150,44,T_CANC[l],2); calBoton(190,8,60,44,"<",3); calBoton(550,8,60,44,">",3); calBoton(630,8,150,44,T_HOYB[l],2);
  char tit[40]; char mes[24]; strlcpy(mes,meses[l][vm],sizeof(mes)); if(mes[0]>='a' && mes[0]<='z') mes[0]-=32;
  snprintf(tit,sizeof(tit),"%s %d",mes,va); calTexto(tit,400,18,3,true,1);
  int dm=calDiasMes(va,vm), off=(calDiaSemana1(va,vm) - cfg.semana + 7) % 7, filas=(off+dm+6)/7, rowH=CAL_GH/filas;
  int hA=0,hM=0,hD=0; bool hayHoy=calHoy(hA,hM,hD) && hA==va && hM==vm;
  for(int c=0;c<7;c++){ int wd=(cfg.semana + c) % 7; calTexto(dcor[l][wd], CAL_X0 + c*CAL_COLW + CAL_COLW/2, 62, 2, true, 1); }
  display.drawFastHLine(CAL_X0,CAL_GY-2,7*CAL_COLW,NEGRO);
  for(int r=0;r<=filas;r++) display.drawFastHLine(CAL_X0, CAL_GY + r*rowH, 7*CAL_COLW+1, NEGRO);
  for(int c=0;c<=7;c++)     display.drawFastVLine(CAL_X0 + c*CAL_COLW, CAL_GY, filas*rowH, NEGRO);
  for(int d=1; d<=dm; d++){
    int idx=off+d-1; int c=idx%7, r=idx/7; int x=CAL_X0 + c*CAL_COLW, y=CAL_GY + r*rowH;
    char b[4]; snprintf(b,sizeof(b),"%d",d);
    int cx=x+CAL_COLW/2, ty=y+(rowH-28)/2;
    if(hayHoy && d==hD){ display.fillRect(cx-32,y+(rowH-40)/2,64,40,NEGRO); calTexto(b,cx,ty,4,false,1,BLANCO); }
    else calTexto(b,cx,ty,4,false,1);
    if(va==sa && vm==sm && d==sd){ display.drawRect(x+2,y+2,CAL_COLW-3,rowH-3,NEGRO); display.drawRect(x+3,y+3,CAL_COLW-5,rowH-5,NEGRO); }
  }
  refPeso=3; refrescar();
}
// Devuelve true si se elige un dia (a,m,d). Se cambia de mes con < > o deslizando; Hoy vuelve al mes actual.
static bool calElegirFecha(int &a,int &m,int &d){
  int l=idioma(); int va=a, vm=m;
  fpDibujar(va,vm,a,m,d); vaciarToques();
  unsigned long t0=millis(); int tx,ty;
  while(millis()-t0<60000UL){
    int g=leerGesto(tx,ty);
    if(!g){ delay(30); yield(); continue; }
    t0=millis(); int dm=0;
    if(g==2) dm=+1; else if(g==3) dm=-1;
    else if(g==1){
      if(ty<56){
        if(tx<180) return false;                                 // Cancelar
        else if(tx>=190 && tx<260) dm=-1;
        else if(tx>=540 && tx<620) dm=+1;
        else if(tx>=630){ int ha,hm,hd; if(calHoy(ha,hm,hd) && (ha!=va || hm!=vm)){ va=ha; vm=hm; fpDibujar(va,vm,a,m,d); } }
      } else {
        int dd=calDiaEnDe(va,vm,tx,ty);
        if(dd){
          if(astroHoraOk()){                                     // no se admiten fechas de hace mas de una semana (se borrarian solas)
            time_t ah=time(nullptr); struct tm t; localtime_r(&ah,&t);
            if(calOrdinal(t.tm_year+1900,t.tm_mon,t.tm_mday)-calOrdinal(va,vm,dd)>7){
              calMensaje(T_FECHA_ANT[l],T_FECHA_ANT2[l],1800); fpDibujar(va,vm,a,m,d); vaciarToques(); continue;
            }
          }
          a=va; m=vm; d=dd; return true;
        }
      }
    }
    if(dm!=0){ vm+=dm; if(vm<0){ vm=11; va--; } else if(vm>11){ vm=0; va++; } fpDibujar(va,vm,a,m,d); }
  }
  return false;
}
void diaMoverNota(){                                             // mueve las notas marcadas del dia a otra fecha
  int l=idioma(); int mk=diaPrimeraMarcada();
  if(mk<0){ calMensaje(T_NOMARC[l],"",1200); return; }
  int a=calAnio, m=calMes, d=calSel;
  if(!calElegirFecha(a,m,d)) return;
  if(a==calAnio && m==calMes && d==calSel) return;               // la misma fecha: nada que hacer
  for(int i=0;i<nNotas;i++) if(notas[i].marca && notas[i].anio==calAnio && notas[i].mes==calMes && notas[i].dia==calSel){
    notas[i].anio=a; notas[i].mes=m; notas[i].dia=d; notas[i].marca=0;
    notaPodarPorIndice(i);                                       // los avisos que ya hayan pasado con la nueva fecha se descartan
  }
  notasOrdenar(); notasGuardar();
  char f[48]; fechaTexto(a,m,d,f,sizeof(f));
  calMensaje(T_MOVIDA[l],f,1800);
  diaAvisarDescartados();
}

void diaNotaVoz();   // definida mas abajo
// Toque en la pantalla del dia. Devuelve la pantalla siguiente (o P_DIA).
int diaToque(int tx,int ty,bool &redib){   // devuelve la Pant siguiente
  int l=idioma(); (void)l; redib=false;
  if(tx<90 && ty<80) return P_MENU;
  if(ty>=60 && ty<104){
    if(tx<276) diaElegirHoraMin(); else diaElegirAviso();
    redib=true; return P_DIA;
  }
  int idx[NOTAS_MAX]; int n=notasDelDia(idx);
  if(ty>=DIA_LY && ty<DIA_LY+DIA_FILAS*DIA_FILA_H){
    if(n>DIA_FILAS && tx>=724){
      if(ty<DIA_LY+105){ if(diaScroll>0) diaScroll--; } else if(diaScroll<n-DIA_FILAS) diaScroll++;
      redib=true; refPesoSig=1;
    } else if(tx>=20 && tx<780){
      int r=(ty-DIA_LY)/DIA_FILA_H; if(diaScroll+r<n){ notas[idx[diaScroll+r]].marca^=1; redib=true; refPesoSig=1; }
    }
    return P_DIA;
  }
  if(ty>=332 && ty<388){
    if(tx<169){ diaLimpiarMarcas(); diaNotaVoz(); }                 // una nota nueva: se desmarca lo que hubiera
    else if(tx<323){ diaLimpiarMarcas(); diaAnadirEscrita(); }
    else if(tx<477) diaEditarNota();
    else if(tx<631) diaBorrarMarcadas();
    else diaVerNota();
    redib=true; return P_DIA;
  }
  if(ty>=400 && ty<456){
    if(tx<271){ diaMoverNota(); redib=true; return (int)P_DIA; }          // Mover: cambia la fecha de las notas marcadas
    if(tx<529) return (int)P_CAL;                                         // Calendario
    return (int)P_MENU;                                                   // Menu
  }
  return P_DIA;
}
// ===================== FIN NOTAS Y DIA =====================

#include "esp_heap_caps.h"
// ======================= NOTAS DE VOZ (microfono PDM + transcripcion) =======================
#define MIC_CLK 19
#define MIC_DATA 20
#define MIC_RATE 16000
#define MIC_GANANCIA 60       // ganancia maxima: se ajusta sola para que el pico llegue a ~60 % del maximo
#define MIC_UMBRAL 200        // pico minimo (0-32767) para considerar que hay voz; por debajo se considera silencio
#define VOZ_BOUNDARY "----AstroWeatherVoz7MA4YWxk"

#if __has_include("soc/usb_serial_jtag_reg.h")
  #include "soc/usb_serial_jtag_reg.h"
#endif
static int micClk=MIC_CLK, micDat=MIC_DATA, micNivelOn=1;     // por defecto GPIO19 = reloj, GPIO20 = datos
static void micCargarCfg(){                                      // orientacion y polaridad descubiertas con "Buscar"
  Preferences pe; if(pe.begin("tiempo",true)){ int sw=pe.getInt("mic_swap",0); micNivelOn=pe.getInt("mic_lvl",1); pe.end(); micClk=sw?MIC_DATA:MIC_CLK; micDat=sw?MIC_CLK:MIC_DATA; }
}
static void micLiberarPines(){
#if defined(USB_SERIAL_JTAG_CONF0_REG) && defined(USB_SERIAL_JTAG_USB_PAD_ENABLE)
  CLEAR_PERI_REG_MASK(USB_SERIAL_JTAG_CONF0_REG, USB_SERIAL_JTAG_USB_PAD_ENABLE);   // GPIO19/20 tambien son D-/D+ del USB: se sueltan para el micro
#endif
  pinMode(MIC_CLK,INPUT); pinMode(MIC_DATA,INPUT);
}
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  #include <ESP_I2S.h>
  static I2SClass micI2S; static bool micEstereo=false;
  static bool micIniciar(){                                   // estereo primero: el micro puede venir por el canal izquierdo o el derecho
    micLiberarPines();
    micI2S.setPinsPdmRx(micClk,micDat);
    if(micI2S.begin(I2S_MODE_PDM_RX,MIC_RATE,I2S_DATA_BIT_WIDTH_16BIT,I2S_SLOT_MODE_STEREO)){ micEstereo=true; return true; }
    micEstereo=false;
    return micI2S.begin(I2S_MODE_PDM_RX,MIC_RATE,I2S_DATA_BIT_WIDTH_16BIT,I2S_SLOT_MODE_MONO);
  }
  static size_t micLeer(uint8_t* b,size_t n){ return micI2S.readBytes((char*)b,n); }
  static void micParar(){ micI2S.end(); }
#else
  #include "driver/i2s.h"
  static bool micEstereo=false;
  static bool micInstalar(i2s_channel_fmt_t fmt){
    i2s_config_t ic; memset(&ic,0,sizeof(ic));
    ic.mode=(i2s_mode_t)(I2S_MODE_MASTER|I2S_MODE_RX|I2S_MODE_PDM);
    ic.sample_rate=MIC_RATE; ic.bits_per_sample=I2S_BITS_PER_SAMPLE_16BIT; ic.channel_format=fmt;
    ic.communication_format=I2S_COMM_FORMAT_STAND_I2S; ic.intr_alloc_flags=ESP_INTR_FLAG_LEVEL1; ic.dma_buf_count=6; ic.dma_buf_len=256;
    i2s_pin_config_t pins; memset(&pins,0,sizeof(pins));
    pins.mck_io_num=I2S_PIN_NO_CHANGE; pins.bck_io_num=I2S_PIN_NO_CHANGE; pins.ws_io_num=micClk; pins.data_out_num=I2S_PIN_NO_CHANGE; pins.data_in_num=micDat;
    if(i2s_driver_install(I2S_NUM_0,&ic,0,NULL)!=ESP_OK) return false;
    if(i2s_set_pin(I2S_NUM_0,&pins)!=ESP_OK){ i2s_driver_uninstall(I2S_NUM_0); return false; }
    return true;
  }
  static bool micIniciar(){ micLiberarPines(); if(micInstalar(I2S_CHANNEL_FMT_RIGHT_LEFT)){ micEstereo=true; return true; } micEstereo=false; return micInstalar(I2S_CHANNEL_FMT_ONLY_LEFT); }
  static size_t micLeer(uint8_t* b,size_t n){ size_t r=0; i2s_read(I2S_NUM_0,b,n,&r,100/portTICK_PERIOD_MS); return r; }
  static void micParar(){ i2s_driver_uninstall(I2S_NUM_0); }
#endif
static void micSoltarPines(){ pinMode(MIC_CLK,OUTPUT); digitalWrite(MIC_CLK,LOW); pinMode(MIC_DATA,INPUT); }   // estado que tenia al arrancar

// Pin de alimentacion/encendido del micro (por defecto GPIO38; "Buscar" en Test microfono puede cambiarlo; -1 = ninguno)
#define MIC_PWR_PIN 38        // Power Enable del micro segun Seeed (nivel alto = encendido)
static int micPinEnable(){ Preferences pe; int v=MIC_PWR_PIN; if(pe.begin("tiempo",true)){ v=pe.getInt("mic_en2",MIC_PWR_PIN); pe.end(); } return v; }
static void micEnergia(int pin,bool on){ if(pin<0) return; pinMode(pin,OUTPUT); digitalWrite(pin,on?micNivelOn:!micNivelOn); if(on) delay(200); }

static uint8_t micTmp[4096];
// Descarta el audio de arranque: el filtro del micro da un pico enorme al empezar
static void micCalentar(int ms){ unsigned long t0=millis(); while(millis()-t0<(unsigned long)ms){ micLeer(micTmp,micEstereo?4096:2048); } }
static int micVenMin=0, micVenMax=0;   // pico de la ventana de 100 ms mas tranquila / mas ruidosa (canal elegido)
// Lee audio durante 'ms' y devuelve el pico (0-32767, sin nivel continuo) de cada canal
static void micMedir(int ms,int &pL,int &pR){
  int mnL=32767,mxL=-32768,mnR=32767,mxR=-32768;
  int wnL=32767,wxL=-32768,wnR=32767,wxR=-32768; int wf=0;
  int minWL=32767,maxWL=0,minWR=32767,maxWR=0; bool hayVen=false;
  unsigned long t0=millis();
  while(millis()-t0<(unsigned long)ms){
    size_t got=micLeer(micTmp,micEstereo?4096:2048); const int16_t* st=(const int16_t*)micTmp;
    size_t fr=micEstereo?got/4:got/2;
    for(size_t i=0;i<fr;i++){
      int l=micEstereo?st[2*i]:st[i]; int r=micEstereo?st[2*i+1]:l;
      if(l<mnL) mnL=l; if(l>mxL) mxL=l; if(r<mnR) mnR=r; if(r>mxR) mxR=r;
      if(l<wnL) wnL=l; if(l>wxL) wxL=l; if(r<wnR) wnR=r; if(r>wxR) wxR=r;
      if(++wf>=1600){                                           // 100 ms a 16 kHz
        int ppL=(wxL-wnL)/2, ppR=(wxR-wnR)/2;
        if(ppL<minWL) minWL=ppL; if(ppL>maxWL) maxWL=ppL; if(ppR<minWR) minWR=ppR; if(ppR>maxWR) maxWR=ppR;
        hayVen=true; wf=0; wnL=32767; wxL=-32768; wnR=32767; wxR=-32768;
      }
    }
  }
  pL=(mxL>=mnL)?(mxL-mnL)/2:0; pR=micEstereo?((mxR>=mnR)?(mxR-mnR)/2:0):pL;
  if(!hayVen){ micVenMin=micVenMax=0; }
  else if(micEstereo && pR>pL){ micVenMin=minWR; micVenMax=maxWR; } else { micVenMin=minWL; micVenMax=maxWL; }
}
// La grabacion corre en el otro nucleo para que refrescar la pantalla no corte el audio
struct MicEstado { int16_t* dst; size_t nMax; int canal; volatile size_t n; volatile bool parar; volatile bool fin; };
static void micTarea(void* arg){
  MicEstado* e=(MicEstado*)arg; size_t n=0;
  while(!e->parar && n<e->nMax){
    size_t got=micLeer(micTmp,micEstereo?4096:2048); const int16_t* st=(const int16_t*)micTmp;
    if(micEstereo){ size_t fr=got/4; for(size_t i=0;i<fr && n<e->nMax;i++){ e->dst[n]=st[2*i+e->canal]; n++; } }
    else          { size_t fr=got/2; for(size_t i=0;i<fr && n<e->nMax;i++){ e->dst[n]=st[i]; n++; } }
    e->n=n;
  }
  e->n=n; e->fin=true; vTaskDelete(NULL);
}

static const char* const VOZ_LANG[6] = {"es","en","pt","fr","it","de"};
static const char* const T_REC[6]     = {"Grabando...","Recording...","Gravando...","Enregistrement...","Registrazione...","Aufnahme..."};
static const char* const T_STOP[6]    = {"Detener","Stop","Parar","Arreter","Ferma","Stopp"};
static const char* const T_TRANS[6]   = {"Transcribiendo...","Transcribing...","Transcrevendo...","Transcription...","Trascrizione...","Transkribiere..."};
static const char* const T_CONECT[6]  = {"Conectando WiFi...","Connecting WiFi...","A ligar WiFi...","Connexion WiFi...","Connessione WiFi...","WLAN verbinden..."};
static const char* const T_SINCLAVE[6]= {"Falta la clave de voz","Voice API key missing","Falta a chave de voz","Cle vocale manquante","Chiave vocale mancante","Sprach-Schluessel fehlt"};
static const char* const T_SINCLAVE2[6]={"Anadela en el portal de configuracion","Add it in the setup portal","Adicione-a no portal de configuracao","Ajoutez-la dans le portail","Aggiungila nel portale","Im Konfigurationsportal eintragen"};
static const char* const T_MICERR[6]  = {"Error de microfono","Microphone error","Erro de microfone","Erreur de micro","Errore microfono","Mikrofonfehler"};
static const char* const T_CORTO[6]   = {"Grabacion muy corta","Recording too short","Gravacao muito curta","Enregistrement trop court","Registrazione troppo breve","Aufnahme zu kurz"};
static const char* const T_NOENT[6]   = {"No se entendio nada","Nothing understood","Nada compreendido","Rien compris","Nulla compreso","Nichts verstanden"};
static const char* const T_GUARDADA[6]= {"Nota guardada","Note saved","Nota guardada","Note enregistree","Nota salvata","Notiz gespeichert"};
static const char* const T_ERRSTT[6]  = {"Error del servicio de voz","Voice service error","Erro do servico de voz","Erreur du service vocal","Errore servizio vocale","Sprachdienst-Fehler"};
static const char* const T_NOWIFIV[6] = {"Sin WiFi","No WiFi","Sem WiFi","Pas de WiFi","Nessun WiFi","Kein WLAN"};
static const char* const T_CLAVEMAL[6]= {"Clave no valida (401)","Invalid key (401)","Chave invalida (401)","Cle invalide (401)","Chiave non valida (401)","Schluessel ungueltig (401)"};
static const char* const T_SINSENAL[6]= {"No se oye nada","Nothing heard","Nao se ouve nada","Rien n'est audible","Nessun suono","Nichts zu hoeren"};
static const char* const T_MEMO[6]    = {"Sin memoria para grabar","Not enough memory","Sem memoria para gravar","Memoire insuffisante","Memoria insufficiente","Zu wenig Speicher"};

// Deja solo caracteres que la fuente de la pantalla sabe dibujar (el resto se transcribe a ASCII)
static void vozLimpiar(const char* in,char* out,size_t cap){
  size_t o=0;
  auto put=[&](const char* s){ size_t n=strlen(s); if(o+n+1<cap){ memcpy(out+o,s,n); o+=n; } };
  const uint8_t* p=(const uint8_t*)in;
  while(*p){
    uint8_t c=*p;
    if(c<0x80){ char b[2]={(char)((c>=32)?c:' '),0}; put(b); p++; }
    else if(c==0xC3 && p[1]){
      uint8_t d=p[1]; p+=2; const char* r=nullptr;
      switch(d){
        case 0xA1: case 0xA9: case 0xAD: case 0xB3: case 0xBA: case 0xB1: case 0x81: case 0x89: case 0x8D: case 0x93: case 0x9A: case 0x91:
        case 0xA0: case 0xA2: case 0xA4: case 0xA7: case 0xA8: case 0xAA: case 0xAB: case 0xAE: case 0xAF: case 0xB4: case 0xB6: case 0xB9: case 0xBB: case 0xBC:
        case 0x84: case 0x96: case 0x9C: { char b[3]={(char)0xC3,(char)d,0}; put(b); } break;
        case 0x80: case 0x82: case 0x83: case 0x85: r="A"; break;
        case 0x86: r="AE"; break;
        case 0x87: r="C"; break;
        case 0x88: case 0x8A: case 0x8B: r="E"; break;
        case 0x8C: case 0x8E: case 0x8F: r="I"; break;
        case 0x92: case 0x94: case 0x95: r="O"; break;
        case 0x99: case 0x9B: r="U"; break;
        case 0x9F: r="ss"; break;
        case 0xA3: case 0xA5: r="a"; break;
        case 0xA6: r="ae"; break;
        case 0xAC: r="i"; break;
        case 0xB2: case 0xB5: r="o"; break;
        case 0xBD: case 0xBF: r="y"; break;
        default: break;
      }
      if(r) put(r);
    }
    else if(c==0xC2 && p[1]){ uint8_t d=p[1]; p+=2; if(d==0xBF) put("?"); else if(d==0xA1) put("!"); else if(d==0xA0) put(" "); }
    else if(c==0xE2 && p[1] && p[2]){
      uint8_t m=p[1], d=p[2]; p+=3;
      if(m==0x80){ if(d==0x98||d==0x99) put("'"); else if(d==0x9C||d==0x9D) put("\""); else if(d==0x93||d==0x94) put("-"); else if(d==0xA6) put("..."); }
    }
    else { int len=(c<0xE0)?2:(c<0xF0)?3:4; for(int k=0;k<len && *p;k++) p++; }
  }
  out[o]=0;
  size_t a=0; while(out[a]==' ') a++;                                     // quitar espacios de los extremos
  size_t e=strlen(out); while(e>a && out[e-1]==' ') e--;
  memmove(out,out+a,e-a); out[e-a]=0;
}

static void wavCabecera(uint8_t* h,uint32_t pcmBytes){
  uint32_t v; uint16_t w;
  memcpy(h,"RIFF",4); v=36+pcmBytes; memcpy(h+4,&v,4); memcpy(h+8,"WAVEfmt ",8);
  v=16; memcpy(h+16,&v,4); w=1; memcpy(h+20,&w,2); w=1; memcpy(h+22,&w,2);
  v=MIC_RATE; memcpy(h+24,&v,4); v=MIC_RATE*2; memcpy(h+28,&v,4); w=2; memcpy(h+32,&w,2); w=16; memcpy(h+34,&w,2);
  memcpy(h+36,"data",4); memcpy(h+40,&pcmBytes,4);
}
static void wifiApagarVoz(){ WiFi.disconnect(true,true); WiFi.mode(WIFI_OFF); esp_wifi_stop(); delay(100); }

// Envia el audio a un servicio compatible con la API de OpenAI. Devuelve el codigo HTTP (200 = correcto).
static int vozEnviar(uint8_t* cuerpo,size_t len,const String& clave,int prov,String &texto){
  const char* url = (prov==1) ? "https://api.openai.com/v1/audio/transcriptions" : "https://api.groq.com/openai/v1/audio/transcriptions";
  WiFiClientSecure client; client.setInsecure(); client.setTimeout(30000);
  HTTPClient http; http.setTimeout(40000);
  if(!http.begin(client,url)) return -1;
  http.addHeader("Authorization",String("Bearer ")+clave);
  http.addHeader("Content-Type","multipart/form-data; boundary=" VOZ_BOUNDARY);
  int code=http.POST(cuerpo,len);
  String resp=http.getString(); http.end();
  if(code!=200) return code;
  DynamicJsonDocument doc(4096); if(deserializeJson(doc,resp)) return -2;
  texto=String((const char*)(doc["text"]|""));
  return 200;
}

static void calEstado(const char* a,const char* b){        // mensaje sin espera
  calPantallaTexto(a,b);
}
#define BUZZER_PIN 48          // buzzer (GPIO48, confirmado con el test del pitido)
static const char* const T_PREP[6] = {"Preparando...","Getting ready...","A preparar...","Preparation...","Preparazione...","Vorbereitung..."};
static const char* const T_PREP2[6]= {"Habla despues del pitido","Speak after the beep","Fale depois do sinal","Parlez apres le bip","Parla dopo il segnale","Nach dem Signalton sprechen"};
static void pitidoListo(){      // pitido corto: el micro ya esta listo, se puede hablar
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(BUZZER_PIN,2400,8); ledcWriteTone(BUZZER_PIN,2400); delay(110); ledcWriteTone(BUZZER_PIN,0); ledcDetach(BUZZER_PIN);
#else
  ledcSetup(7,2400,8); ledcAttachPin(BUZZER_PIN,7); ledcWriteTone(7,2400); delay(110); ledcWriteTone(7,0); ledcDetachPin(BUZZER_PIN);
#endif
  pinMode(BUZZER_PIN,INPUT);
}
void diaNotaVoz(){
  int l=idioma();
  Preferences pr; String clave=""; int prov=0;
  if(pr.begin("tiempo",true)){ clave=pr.getString("stt_key",""); prov=pr.getInt("stt_prov",0); pr.end(); }
  if(clave.length()<8){ calMensaje(T_SINCLAVE[l],T_SINCLAVE2[l],2500); return; }
  if(nNotas>=NOTAS_MAX){ calMensaje(T_LLENO[l],"",1800); return; }

  // cabecera multipart (se calcula antes para saber cuanto sitio reservar)
  char cab[720];
  int cabLen=snprintf(cab,sizeof(cab),
    "--" VOZ_BOUNDARY "\r\nContent-Disposition: form-data; name=\"model\"\r\n\r\n%s\r\n"
    "--" VOZ_BOUNDARY "\r\nContent-Disposition: form-data; name=\"language\"\r\n\r\n%s\r\n"
    "--" VOZ_BOUNDARY "\r\nContent-Disposition: form-data; name=\"response_format\"\r\n\r\njson\r\n"
    "--" VOZ_BOUNDARY "\r\nContent-Disposition: form-data; name=\"temperature\"\r\n\r\n0\r\n"
    "--" VOZ_BOUNDARY "\r\nContent-Disposition: form-data; name=\"file\"; filename=\"nota.wav\"\r\nContent-Type: audio/wav\r\n\r\n",
    (prov==1)?"gpt-4o-mini-transcribe":"whisper-large-v3-turbo", VOZ_LANG[l]);
  const char* pie="\r\n--" VOZ_BOUNDARY "--\r\n"; size_t pieLen=strlen(pie);
  const size_t RESERVA=780, WAVH=44;                         // 780 + 44 es multiplo de 4: el audio queda alineado

  // memoria: 10 s en PSRAM; si no hay, 3 s en memoria interna
  size_t pcmMax=(size_t)10*MIC_RATE*2;
  uint8_t* buf=(uint8_t*)heap_caps_malloc(RESERVA+WAVH+pcmMax+pieLen,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
  if(!buf){ pcmMax=(size_t)3*MIC_RATE*2; buf=(uint8_t*)malloc(RESERVA+WAVH+pcmMax+pieLen); }
  if(!buf){ calMensaje(T_MEMO[l],"",2000); return; }
  uint8_t* pcm=buf+RESERVA+WAVH;
  int maxSeg=(int)(pcmMax/(MIC_RATE*2));

  // pantalla de preparacion: "Grabando..." solo aparece cuando suena el pitido
  calPantallaTexto(T_PREP[l],T_PREP2[l]); vaciarToques();

  micCargarCfg(); int enPin=micPinEnable(); micEnergia(enPin,true);
  if(!micIniciar()){ micEnergia(enPin,false); micSoltarPines(); free(buf); calMensaje(T_MICERR[l],"",2000); return; }
  micCalentar(500);
  int pL=0,pR=0; micMedir(250,pL,pR);                          // elige el canal con senal
  int canal=(micEstereo && pR>pL)?1:0;
  pitidoListo(); micCalentar(60);                              // pitido y se vacia el audio acumulado durante el pitido
  int16_t* pcm16=(int16_t*)pcm;
  MicEstado est; est.dst=pcm16; est.nMax=pcmMax/2; est.canal=canal; est.n=0; est.parar=false; est.fin=false;
  xTaskCreatePinnedToCore(micTarea,"mic",6144,&est,5,NULL,0);
  unsigned long t0=millis(); int lastS=0; bool fallo=false;
  display.fillRect(0,174,800,306,BLANCO);                       // ahora si: pantalla de grabacion, debajo del logo (la captura ya corre en el otro nucleo)
  txtCentrado(T_REC[l],400,184,4,true);
  display.fillCircle(400,262,30,NEGRO);
  { char tb[24]; snprintf(tb,sizeof(tb),"0 / %d s",maxSeg); txtCentrado(tb,400,308,3,true); }
  calBoton(250,390,300,64,T_STOP[l],3);
  display.updatePartial(0,174,800,306); vaciarToques();
  while(!est.fin){
    int sg=(int)((millis()-t0)/1000);
    if(sg!=lastS){ lastS=sg; char tb[24]; snprintf(tb,sizeof(tb),"%d / %d s",sg,maxSeg);
      display.fillRect(300,304,200,36,BLANCO); txtCentrado(tb,400,308,3,true); display.updatePartial(300,304,200,36); }
    int tx,ty; if(leerGesto(tx,ty)==1 && ty>=380) est.parar=true;       // Detener
    if(est.n==0 && millis()-t0>3000){ est.parar=true; fallo=true; }     // el micro no entrega datos
    delay(10);
  }
  micParar(); micEnergia(enPin,false); micSoltarPines();
  size_t nm=est.n; size_t pcmLen=nm*2;
  if(fallo){ free(buf); calMensaje(T_MICERR[l],"",2000); return; }
  if(pcmLen<(size_t)MIC_RATE){ free(buf); calMensaje(T_CORTO[l],"",1500); return; }   // menos de 0,5 s

  // quitar el nivel continuo, medir el pico y ajustar la ganancia automaticamente
  { int16_t* sm=pcm16; size_t n=nm; long long suma=0;
    for(size_t i=0;i<n;i++) suma+=sm[i];
    int dc=(int)(suma/(long long)n); int pico=0;
    for(size_t i=0;i<n;i++){ int32_t v=(int32_t)sm[i]-dc; if(v>32767) v=32767; if(v<-32768) v=-32768; sm[i]=(int16_t)v; if(abs(v)>pico) pico=abs(v); }
    if(pico<MIC_UMBRAL){ char c[48]; snprintf(c,sizeof(c),"(%d)  L%d R%d  pin %d",pico,pL,pR,enPin); free(buf); calMensaje(T_SINSENAL[l],c,3500); return; }
    float g=20000.0f/(float)pico; if(g>MIC_GANANCIA) g=MIC_GANANCIA; if(g<1.0f) g=1.0f;
    for(size_t i=0;i<n;i++){ int32_t v=(int32_t)((float)sm[i]*g); if(v>32767) v=32767; if(v<-32768) v=-32768; sm[i]=(int16_t)v; }
  }

  // montar el cuerpo: cabecera multipart + WAV + audio + cierre
  uint8_t* inicio=buf+RESERVA-cabLen;
  memcpy(inicio,cab,cabLen);
  wavCabecera(buf+RESERVA,(uint32_t)pcmLen);
  memcpy(pcm+pcmLen,pie,pieLen);
  size_t total=cabLen+WAVH+pcmLen+pieLen;

  calEstado(T_CONECT[l],"");
  if(!conectarWifi(cfg.ssid,cfg.pass)){ wifiApagarVoz(); free(buf); calMensaje(T_NOWIFIV[l],"",2000); return; }
  calEstado(T_TRANS[l],"");
  String texto=""; int code=vozEnviar(inicio,total,clave,prov,texto);
  wifiApagarVoz(); free(buf);
  if(code==401 || code==403){                                  // clave rechazada: se muestra lo guardado (sin enseñar la clave entera)
    char c[64]; snprintf(c,sizeof(c),"%s  %.4s...  (%d)",(prov==1)?"OpenAI":"Groq",clave.c_str(),(int)clave.length());
    calMensaje(T_CLAVEMAL[l],c,5000); return;
  }
  if(code!=200){ char c[24]; snprintf(c,sizeof(c),"HTTP %d",code); calMensaje(T_ERRSTT[l],c,3000); return; }

  char limpio[NOTA_TXT]; vozLimpiar(texto.c_str(),limpio,sizeof(limpio));
  if(limpio[0]==0){ calMensaje(T_NOENT[l],"",1800); return; }
  notasAnadir(calAnio,calMes,calSel,diaH,diaM,diaAviso,diaSilencio,1,limpio);
  diaDefectosNota();                                           // la siguiente nota empieza con la hora y los avisos por defecto
  char rc[80]; recortarTxt(limpio,rc,sizeof(rc),52);
  calMensaje(T_GUARDADA[l],rc,1800);
  diaAvisarDescartados();
}
// ===================== FIN NOTAS DE VOZ =====================

// ======================= AVISOS: pantalla, pitido y atencion =======================
static void pitidoAviso(){                                  // tres pitidos
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(BUZZER_PIN,2400,8);
  for(int i=0;i<3;i++){ ledcWriteTone(BUZZER_PIN,2400); delay(170); ledcWriteTone(BUZZER_PIN,0); delay(120); }
  ledcDetach(BUZZER_PIN);
#else
  ledcSetup(7,2400,8); ledcAttachPin(BUZZER_PIN,7);
  for(int i=0;i<3;i++){ ledcWriteTone(7,2400); delay(170); ledcWriteTone(7,0); delay(120); }
  ledcDetachPin(BUZZER_PIN);
#endif
  pinMode(BUZZER_PIN,INPUT);
}
static void fechaTexto(int a,int m,int d,char* out,size_t sz){   // fecha segun el formato elegido en la configuracion
  int l=idioma(); char mes[24]; strlcpy(mes,meses[l][m],sizeof(mes)); if(mes[0]>='a' && mes[0]<='z') mes[0]-=32;
  if(cfg.fmt==1)      snprintf(out,sz,"%s %d, %d",mes,d,a);
  else if(cfg.fmt==2) snprintf(out,sz,"%04d-%02d-%02d",a,m+1,d);
  else                snprintf(out,sz,"%d %s %d",d,mes,a);
}
// Pantalla de aviso: no se cierra hasta que se acepta. Devuelve 0 = Aceptar, 1 = Menu, 2 = Calendario, -1 = sin respuesta (30 min)
static int avisoPantalla(int idx,int k){
  int l=idioma(); char b[160];
  bool sonido=!(notas[idx].silencio&(1UL<<k));
  display.fillScreen(BLANCO);
  txtCentrado(T_AVT[l],400,14,4,true); display.drawFastHLine(20,62,760,NEGRO);
  char f[48]; fechaTexto(notas[idx].anio,notas[idx].mes,notas[idx].dia,f,sizeof(f));
  snprintf(b,sizeof(b),"%s   %02d:%02d",f,notas[idx].hora,notas[idx].min); txtCentrado(b,400,76,3,true);
  char ln[32];
  if(k>=15) snprintf(ln,sizeof(ln),"%d %s",k-14,T_UD[l]); else if(k>=3) snprintf(ln,sizeof(ln),"%d %s",k-2,T_UH[l]); else snprintf(ln,sizeof(ln),"%d min",AV_MIN[k]);
  snprintf(b,sizeof(b),"%s: %s %s",T_AVISO[l],ln,T_ANTES[l]); txtCentrado(b,400,112,2,false);
  char lin[5][128]; int nl=calEnvolver(notas[idx].txt,40,lin,4);
  for(int i=0;i<nl;i++) txt(lin[i],40,150+i*34,3,false,NEGRO);
  calBoton(150,296,500,76,T_ACEPT[l],4);
  calBotonIcono(20,396,373,62,T_MENUB[l],2,icon_btn_menu_24); calBotonIcono(407,396,373,62,T_CAL_ETQ[l],2,icon_btn_cal_24);
  if(sonido) pitidoAviso();                                  // primero suena y luego se refresca la pantalla
  refrescar(); vaciarToques();
  unsigned long t0=millis(); int tx,ty;
  while(millis()-t0<1800000UL){
    if(!calEsperarToque(tx,ty,2000)) continue;
    if(ty>=296 && ty<372 && tx>=150 && tx<650) return 0;
    if(ty>=396 && ty<458) return (tx<400) ? 1 : 2;
  }
  return -1;
}
// Muestra los avisos vencidos uno a uno. Devuelve -2 = no habia ninguno, 0 = aceptados, 1 = Menu, 2 = Calendario, -1 = sin aceptar
int avisosAtender(){
  if(!astroHoraOk()) return -2;
  avisosLimpiarCaducados(time(nullptr));
  int idx,k; int ultimo=-2;
  while(avisoVencido(time(nullptr),idx,k)){
    int r=avisoPantalla(idx,k);
    if(r==-1){                                               // sin aceptar en 30 min: pasa a notificaciones (ya no se repite)
      notifAgregar(idx,k,avisoInstante(notas[idx].anio,notas[idx].mes,notas[idx].dia,notas[idx].hora,notas[idx].min,k));
      notas[idx].aviso&=~(1UL<<k); notas[idx].silencio&=~(1UL<<k); notasGuardar();
      return -1;
    }
    notas[idx].aviso&=~(1UL<<k); notas[idx].silencio&=~(1UL<<k);   // aceptar = se borra ese aviso
    int a=notas[idx].anio, m=notas[idx].mes, d=notas[idx].dia;
    notasGuardar();
    ultimo=r;
    if(r==2){ calAnio=a; calMes=m; calSel=d; return 2; }
    if(r==1) return 1;
  }
  return ultimo;
}
static void avisoNavegar(int acc){
  if(acc==1){ prevPantalla=pantalla; pantalla=P_MENU; menuPagina=0; }
  else if(acc==2){ prevPantalla=pantalla; pantalla=P_CAL; }
}
// ===================== FIN AVISOS =====================


// ======================= PRUEBA DEL PITIDO =======================
static const int PIT_PINS[11] = {48,38,39,40,9,10,11,16,17,18,7};
static const char* const T_PIT_TIT[6]  = {"Test pitido","Beep test","Teste de bipe","Test bip","Test cicalino","Piepton-Test"};
static const char* const T_PIT_AY1[6]  = {"Pulsa cada boton y escucha cual suena","Press each button and listen","Prima cada botao e oica qual toca","Appuyez et ecoutez lequel sonne","Premi ogni tasto e ascolta","Taste druecken und hoeren"};
static const char* const T_PIT_AY2[6]  = {"GPIO 48 = buzzer segun la ficha tecnica","GPIO 48 = buzzer per the datasheet","GPIO 48 = buzzer segundo a ficha","GPIO 48 = buzzer selon la fiche","GPIO 48 = buzzer da scheda","GPIO 48 = Buzzer laut Datenblatt"};

void pitidoPin(int pin){
  // 1) 2 kHz con PWM (zumbador pasivo)   2) nivel alto fijo (zumbador activo)
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(pin,2000,8); ledcWriteTone(pin,2000); delay(300); ledcWriteTone(pin,0); ledcDetach(pin);
#else
  ledcSetup(7,2000,8); ledcAttachPin(pin,7); ledcWriteTone(7,2000); delay(300); ledcWriteTone(7,0); ledcDetachPin(pin);
#endif
  delay(200);
  pinMode(pin,OUTPUT); digitalWrite(pin,HIGH); delay(300); digitalWrite(pin,LOW);
  pinMode(pin,INPUT);
}
static void pitCasilla(int i,bool inv){                    // i 0..10 = pines, 11 = menu
  int x=20+(i%4)*190, y=70+(i/4)*100; char b[24];
  if(i<11) snprintf(b,sizeof(b),"GPIO %d",PIT_PINS[i]); else strlcpy(b,T_MENUB[idioma()],sizeof(b));
  calBoton(x,y,180,88,b,2,inv);
}
void dibujarPitido(){
  int l=idioma();
  display.fillScreen(BLANCO);
  calCabeceraIcono();
  dibujarBateria(700,10,nivelBateria,cargando);
  txtCentrado(T_PIT_TIT[l],400,12,3,true); display.drawFastHLine(20,52,760,NEGRO);
  for(int i=0;i<12;i++) pitCasilla(i,false);
  txtCentrado(T_PIT_AY1[l],400,385,2,false); txtCentrado(T_PIT_AY2[l],400,420,2,false);
  refrescar();
}
int pitToque(int tx,int ty,bool &redib){                   // devuelve la Pant siguiente
  redib=false;
  if(tx<90 && ty<80) return P_MENU;
  if(tx>=20 && tx<780 && ty>=70 && ty<370){
    int c=(tx-20)/190, r=(ty-70)/100; int i=r*4+c; if(c>3||r>2||i>11) return P_PITIDO;
    if(i==11) return P_MENU;
    int x=20+(i%4)*190, y=70+(i/4)*100;
    pitCasilla(i,true); display.updatePartial(x,y,180,88);  // se marca la casilla pulsada
    pitidoPin(PIT_PINS[i]);
    pitCasilla(i,false); display.updatePartial(x,y,180,88);
  }
  return P_PITIDO;
}
// ===================== FIN PRUEBA DEL PITIDO =====================

// ======================= PRUEBA DEL MICROFONO =======================
static const int MIC_CAND[10] = {-1,38,39,40,9,10,11,16,17,18};          // -1 = sin pin de alimentacion
static char micInfo[3][80]; static int micTestSinPin=-1;   // nivel medido con "Sin pin" en esta sesion (-1 = sin medir)
static const char* const T_MIC_AY[6]   = {"Pulsa y habla durante 2 s","Press and speak for 2 s","Prima e fale durante 2 s","Appuyez et parlez 2 s","Premi e parla per 2 s","Druecken und 2 s sprechen"};
static const char* const T_MIC_HABLA[6]= {"Habla ahora...","Speak now...","Fale agora...","Parlez maintenant...","Parla ora...","Jetzt sprechen..."};
static const char* const T_MIC_SINPIN[6]={"Guardado","Saved","Guardado","Enregistre","Salvato","Gespeichert"};
static const char* const T_MIC_BUSCAR[6]={"Buscar","Search","Procurar","Chercher","Cerca","Suchen"};
static const char* const T_MIC_BUSCA[6]={"Buscando... (10 s)","Searching... (10 s)","A procurar... (10 s)","Recherche... (10 s)","Ricerca... (10 s)","Suche... (10 s)"};
static const char* const T_MIC_NADA[6]={"Ninguna combinacion responde","No combination responds","Nenhuma combinacao responde","Aucune combinaison ne repond","Nessuna combinazione risponde","Keine Kombination antwortet"};
static const char* const T_MIC_VIVO[6]={"Responde:","Responds:","Responde:","Repond:","Risponde:","Antwortet:"};
static const char* const T_MIC_NOHACE[6]={"(sin pin ya funciona)","(works without pin)","(funciona sem pin)","(marche sans pin)","(funziona senza pin)","(geht ohne Pin)"};
static const char* const T_MIC_GUARD[6]= {"-> guardado","-> saved","-> guardado","-> enregistre","-> salvato","-> gespeichert"};

static void micCasilla(int i,bool inv){                    // 0 = guardado, 1..9 candidatos, 10 = buscar, 11 = menu
  int x=20+(i%4)*190, y=70+(i/4)*100; char b[24];
  if(i==11) strlcpy(b,T_MENUB[idioma()],sizeof(b));
  else if(i==10) strlcpy(b,T_MIC_BUSCAR[idioma()],sizeof(b));
  else if(i==0) strlcpy(b,T_MIC_SINPIN[idioma()],sizeof(b));
  else snprintf(b,sizeof(b),"GPIO %d",MIC_CAND[i]);
  calBoton(x,y,180,88,b,2,inv);
}
static void micInfoDibujar(bool parcial){
  int l=idioma();
  display.fillRect(0,372,800,108,BLANCO);
  txtCentrado(T_MIC_AY[l],400,374,2,false);
  txtCentrado(micInfo[0],400,398,2,true);
  txtCentrado(micInfo[1],400,422,2,false);
  txtCentrado(micInfo[2],400,446,2,false);
  if(parcial) display.updatePartial(0,372,800,108);
}
void dibujarTestMic(){
  int l=idioma();
  display.fillScreen(BLANCO);
  calCabeceraIcono();
  dibujarBateria(700,10,nivelBateria,cargando);
  txtCentrado(T_MICTEST_ETQ[l],400,12,3,true); display.drawFastHLine(20,52,760,NEGRO);
  for(int i=0;i<12;i++) micCasilla(i,false);
  micInfoDibujar(false);
  refrescar();
}
static void micProbarPin(int pin){                          // pin -1 = usar la configuracion guardada
  int l=idioma(); char pt[24]; micCargarCfg();
  int usar=(pin<0)?micPinEnable():pin;
  if(pin<0) snprintf(pt,sizeof(pt),"%s",T_MIC_SINPIN[l]); else snprintf(pt,sizeof(pt),"GPIO %d",pin);
  snprintf(micInfo[0],sizeof(micInfo[0]),"%s",T_MIC_HABLA[l]); micInfo[1][0]=0; micInfo[2][0]=0; micInfoDibujar(true);
  micEnergia(usar,true);
  if(!micIniciar()){ micEnergia(usar,false); micSoltarPines(); snprintf(micInfo[0],sizeof(micInfo[0]),"%s",T_MICERR[l]); micInfo[1][0]=0; micInfo[2][0]=0; return; }
  micCalentar(500);
  int pL=0,pR=0; micMedir(2000,pL,pR);
  micParar(); micEnergia(usar,false); micSoltarPines();
  int nivel=(pL>pR)?pL:pR;
  snprintf(micInfo[0],sizeof(micInfo[0]),"%s -> %d",pt,nivel);
  snprintf(micInfo[1],sizeof(micInfo[1]),"%s  L=%d R=%d  (CLK GPIO%d)",micEstereo?"stereo":"mono",pL,pR,micClk);
  snprintf(micInfo[2],sizeof(micInfo[2]),"min %d / max %d  (100 ms)",micVenMin,micVenMax);
}
// Busqueda a bajo nivel, sin el sistema de audio: genera un reloj de 1 MHz en un pin y mira si el otro cambia.
// Prueba cada pin candidato como alimentacion (nivel alto y bajo) y las dos orientaciones de reloj/datos.
static void micBitsMedir(int clk,int dat,int &unos,int &cambios){
  const int N=20000;
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(clk,1000000,2); ledcWrite(clk,2);
#else
  ledcSetup(6,1000000,2); ledcAttachPin(clk,6); ledcWrite(6,2);
#endif
  pinMode(dat,INPUT); delayMicroseconds(300);
  unos=0; cambios=0; int prev=-1;
  for(int i=0;i<N;i++){ int v=digitalRead(dat); unos+=v; if(prev>=0 && v!=prev) cambios++; prev=v; }
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcDetach(clk);
#else
  ledcDetachPin(clk);
#endif
  pinMode(clk,INPUT);
}
static void micBuscar(){
  int l=idioma();
  snprintf(micInfo[0],sizeof(micInfo[0]),"%s",T_MIC_BUSCA[l]); micInfo[1][0]=0; micInfo[2][0]=0; micInfoDibujar(true);
  micLiberarPines();
  int bPin=-2,bLv=1,bSw=0,bUnos=0,bCam=0,hallados=0;
  for(int c=0;c<10;c++){
    for(int lv=1;lv>=0;lv--){
      if(c==0 && lv==0) continue;                                   // sin pin: una sola vez
      int pin=MIC_CAND[c];
      if(pin>=0){ pinMode(pin,OUTPUT); digitalWrite(pin,lv); delay(250); }
      for(int sw=0;sw<2;sw++){
        int unos=0,cam=0; micBitsMedir(sw?MIC_DATA:MIC_CLK, sw?MIC_CLK:MIC_DATA, unos, cam);
        if(cam>=200 && unos>2000 && unos<18000){ hallados++; if(cam>bCam){ bPin=pin; bLv=lv; bSw=sw; bUnos=unos; bCam=cam; } }
      }
      if(pin>=0) pinMode(pin,INPUT);
    }
  }
  micSoltarPines();
  if(hallados==0){ snprintf(micInfo[0],sizeof(micInfo[0]),"%s",T_MIC_NADA[l]); snprintf(micInfo[1],sizeof(micInfo[1]),"19/20 + 38 39 40 9 10 11 16 17 18"); micInfo[2][0]=0; return; }
  Preferences pg; if(pg.begin("tiempo",false)){ pg.putInt("mic_en2",bPin); pg.putInt("mic_lvl",bLv); pg.putInt("mic_swap",bSw); pg.end(); }
  micCargarCfg();
  char pt[24]; if(bPin<0) strlcpy(pt,"sin pin",sizeof(pt)); else snprintf(pt,sizeof(pt),"GPIO %d %s",bPin,bLv?"H":"L");
  snprintf(micInfo[0],sizeof(micInfo[0]),"%s %s  CLK GPIO%d",T_MIC_VIVO[l],pt,bSw?MIC_DATA:MIC_CLK);
  snprintf(micInfo[1],sizeof(micInfo[1]),"%d%% / %d cambios",bUnos/200,bCam);
  snprintf(micInfo[2],sizeof(micInfo[2]),"%d combos  -> %s",hallados,T_MIC_GUARD[l]);
}
int micTestToque(int tx,int ty,bool &redib){               // devuelve la Pant siguiente
  redib=false;
  if(tx<90 && ty<80) return P_MENU;
  if(tx>=20 && tx<780 && ty>=70 && ty<370){
    int c=(tx-20)/190, r=(ty-70)/100; int i=r*4+c; if(c>3||r>2||i>11) return P_MICTEST;
    if(i==11) return P_MENU;
    int x=20+(i%4)*190, y=70+(i/4)*100;
    micCasilla(i,true); display.updatePartial(x,y,180,88);
    if(i==10) micBuscar(); else micProbarPin(MIC_CAND[i]);
    micCasilla(i,false); display.updatePartial(x,y,180,88);
    micInfoDibujar(true);
  }
  return P_MICTEST;
}
// ===================== FIN PRUEBA DEL MICROFONO =====================


RTC_DATA_ATTR int rtc_pant=-1, rtc_det=-1, rtc_menuPag=0, rtc_prevPant=0, rtc_calA=0, rtc_calM=0, rtc_calS=1;   // pantalla al dormir


const unsigned char icon_notif_80x80[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x07, 0xe0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x0f, 0xf0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x1f, 0xf8, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3f, 0xfc, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3f, 0xfc, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3f, 0xfc, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3f, 0xfc, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x1f, 0xf8, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x1f, 0xf8, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0x80, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xe0, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x1f, 0xff, 0xff, 0xf8, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x3f, 0xff, 0xff, 0xfc, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7f, 0xff, 0xff, 0xfe, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x80, 0x00, 0x00,
  0x00, 0x00, 0x01, 0xff, 0xff, 0xff, 0xff, 0xc0, 0x00, 0x00,
  0x00, 0x00, 0x03, 0xff, 0xff, 0xff, 0xff, 0xc0, 0x00, 0x00,
  0x00, 0x00, 0x07, 0xff, 0xff, 0xff, 0xff, 0xe0, 0x00, 0x00,
  0x00, 0x00, 0x0f, 0xff, 0xff, 0xff, 0xff, 0xf0, 0x00, 0x00,
  0x00, 0x00, 0x1f, 0xff, 0xff, 0xff, 0xff, 0xf8, 0x00, 0x00,
  0x00, 0x00, 0x1f, 0xff, 0xff, 0xff, 0xff, 0xf8, 0x00, 0x00,
  0x00, 0x00, 0x3f, 0xff, 0xff, 0xff, 0xff, 0xfc, 0x00, 0x00,
  0x00, 0x00, 0x3f, 0xff, 0xff, 0xff, 0xff, 0xfc, 0x00, 0x00,
  0x00, 0x00, 0x3f, 0xff, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x00,
  0x00, 0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x00,
  0x00, 0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x00,
  0x00, 0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00,
  0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00,
  0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00,
  0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00,
  0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00,
  0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00,
  0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00,
  0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x80, 0x00,
  0x00, 0x01, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x80, 0x00,
  0x00, 0x01, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x80, 0x00,
  0x00, 0x01, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x80, 0x00,
  0x00, 0x03, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xc0, 0x00,
  0x00, 0x03, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xc0, 0x00,
  0x00, 0x03, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xc0, 0x00,
  0x00, 0x03, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xc0, 0x00,
  0x00, 0x07, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xe0, 0x00,
  0x00, 0x07, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xe0, 0x00,
  0x00, 0x07, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xe0, 0x00,
  0x00, 0x07, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xf0, 0x00,
  0x00, 0x0f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xf0, 0x00,
  0x00, 0x0f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xf0, 0x00,
  0x00, 0x0f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xf0, 0x00,
  0x00, 0x1f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xf8, 0x00,
  0x00, 0x1f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xf8, 0x00,
  0x00, 0x1f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xf8, 0x00,
  0x00, 0x1f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfc, 0x00,
  0x01, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x80,
  0x03, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xc0,
  0x03, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xc0,
  0x03, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xc0,
  0x03, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xc0,
  0x03, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xc0,
  0x03, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xc0,
  0x01, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x80,
  0x00, 0x00, 0x00, 0x00, 0x3f, 0xfc, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3f, 0xfc, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7f, 0xfe, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7f, 0xfe, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7f, 0xfe, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7f, 0xfe, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7f, 0xfe, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x7f, 0xfe, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3f, 0xfc, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x1f, 0xfc, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x0f, 0xf8, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x07, 0xe0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

// ======================= NOTIFICACIONES: avisos que no se han leido =======================
// Entra todo aviso que salta y no se acepta (30 min sin tocar, equipo apagado, CrossPoint...).
// Al abrirla y pulsar Aceptar (o Calendario) se borra. Caduca a los 7 dias.
#define NOTIF_MAX 20
#define NOTIF_DIAS 7
struct NotifItem { uint32_t cuando; uint16_t anio; uint8_t mes, dia, hora, min; uint8_t k; uint8_t sil; char txt[NOTA_TXT]; };
static NotifItem notifs[NOTIF_MAX]; static int nNotifs=0; static int notifPag=0;
static const char* const T_NOTIF_ETQ[6]   = {"Avisos","Alerts","Avisos","Alertes","Avvisi","Erinnerungen"};
static const char* const T_NOTIF_VACIA[6] = {"Sin notificaciones","No notifications","Sem notificacoes","Aucune notification","Nessuna notifica","Keine Benachrichtigungen"};
static const char* const T_NOTIF_BORR[6]  = {"Borrar todas","Clear all","Apagar todas","Tout effacer","Cancella tutte","Alle loeschen"};
static const char* const T_NOTIF_SALTO[6] = {"Aviso a las","Alert at","Aviso as","Alerte a","Avviso alle","Erinnerung um"};

static void notifGuardar(){
  Preferences p; if(!p.begin("notif",false)) return;
  p.putInt("c",nNotifs); if(nNotifs>0) p.putBytes("n",notifs,nNotifs*sizeof(NotifItem)); p.end();
}
void notifCargar(){
  nNotifs=0; Preferences p; if(!p.begin("notif",false)) return;
  int c=p.getInt("c",0);
  if(c>0 && c<=NOTIF_MAX){ size_t g=p.getBytes("n",notifs,c*sizeof(NotifItem)); if(g==(size_t)c*sizeof(NotifItem)) nNotifs=c; }
  p.end();
}
void notifPurgar(){                                          // quita las de mas de 7 dias
  if(!astroHoraOk()) return;
  time_t ah=time(nullptr); int j=0;
  for(int i=0;i<nNotifs;i++) if((time_t)notifs[i].cuando + NOTIF_DIAS*86400L >= ah){ if(j!=i) notifs[j]=notifs[i]; j++; }
  if(j!=nNotifs){ nNotifs=j; notifGuardar(); }
}
static void notifAgregar(int i,int k,time_t cuando){         // i = indice en notas[], k = bit del aviso
  if(i<0 || i>=nNotas || k<0 || k>21) return;
  if(nNotifs>=NOTIF_MAX){ for(int j=1;j<nNotifs;j++) notifs[j-1]=notifs[j]; nNotifs--; }   // si esta llena, sale la mas antigua
  NotifItem& n=notifs[nNotifs++]; memset(&n,0,sizeof(n));
  n.cuando=(uint32_t)cuando; n.anio=notas[i].anio; n.mes=notas[i].mes; n.dia=notas[i].dia; n.hora=notas[i].hora; n.min=notas[i].min;
  n.k=(uint8_t)k; n.sil=(uint8_t)((notas[i].silencio>>k)&1); strlcpy(n.txt,notas[i].txt,NOTA_TXT);
  notifGuardar();
}
static void notifBorrar(int i){
  if(i<0 || i>=nNotifs) return;
  for(int j=i+1;j<nNotifs;j++) notifs[j-1]=notifs[j];
  nNotifs--; notifGuardar();
}
static void notifEtiqueta(int k,char* out,size_t sz){        // "15 min antes", "2 horas antes", "1 dias antes"
  int l=idioma();
  if(k>=15) snprintf(out,sz,"%d %s %s",k-14,T_UD[l],T_ANTES[l]);
  else if(k>=3) snprintf(out,sz,"%d %s %s",k-2,T_UH[l],T_ANTES[l]);
  else snprintf(out,sz,"%d min %s",AV_MIN[k],T_ANTES[l]);
}
static void notifFechaCorta(int mes,int dia,char* out,size_t sz){   // mes 0-11
  if(cfg.fmt==1) snprintf(out,sz,"%02d/%02d",mes+1,dia);
  else if(cfg.fmt==2) snprintf(out,sz,"%02d-%02d",mes+1,dia);
  else snprintf(out,sz,"%02d/%02d",dia,mes+1);
}
// Boton "Notificaciones" del menu: blanco si no hay ninguna, gris (tramado) si hay alguna sin leer
static void menuBotonNotif(int x,int y,int w,int h){
  int l=idioma(); bool hay=nNotifs>0;
  const int tx0=x+90, tw=w-90-10, cx=tx0+tw/2, maxW=tw-4;      // mismo hueco de texto que txtBoton
  char lin[3][40]; int nl=0;
  const char* name=T_NOTIF_ETQ[l];
  if(anchoTxt(name,3)<=maxW){ strlcpy(lin[nl++],name,40); }
  else { int n=strlen(name), mid=n/2; snprintf(lin[nl++],40,"%.*s-",mid,name); strlcpy(lin[nl++],name+mid,40); }   // "Notifi-caciones"
  if(hay){ snprintf(lin[nl++],40,"(%d)",nNotifs); }
  display.drawRect(x,y,w,h,NEGRO); display.drawRect(x+1,y+1,w-2,h-2,NEGRO);
  if(hay){
    for(int yy=y+2;yy<y+h-2;yy++) for(int xx=x+2+((yy&1)?1:0);xx<x+w-2;xx+=2) display.drawPixel(xx,yy,NEGRO);
  }
  if(hay){                                                  // contorno blanco alrededor del icono (el fondo queda transparente)
    for(int dy=-3;dy<=3;dy+=3) for(int dx=-3;dx<=3;dx+=3) if(dx||dy) display.drawBitmap(x+12+dx,y+(h-80)/2+dy,icon_notif_80x80,80,80,BLANCO);
  }
  display.drawBitmap(x+12,y+(h-80)/2,icon_notif_80x80,80,80,NEGRO);
  int top = (nl==1) ? y+h/2-12 : (nl==2) ? y+h/2-22 : y+h/2-32;   // las mismas alturas que txtBoton
  for(int i=0;i<nl;i++){
    int yy=top+i*24;
    if(hay){ for(int dy=-2;dy<=2;dy+=2) for(int dx=-2;dx<=2;dx+=2) if(dx||dy) txtCentrado(lin[i],cx+dx,yy+dy,3,true,BLANCO); }
    txtCentrado(lin[i],cx,yy,3,true,NEGRO);
  }
}
// Pantalla de la lista
void dibujarNotif(){
  int l=idioma(); char b[200];
  display.fillScreen(BLANCO);
  calCabeceraIcono();
  dibujarBateria(700,10,nivelBateria,cargando);
  txtCentrado(T_NOTIF_ETQ[l],400,12,3,true); display.drawFastHLine(20,52,760,NEGRO);
  const int FIL=5, FH=60, LY=64;
  if(notifPag>nNotifs-FIL) notifPag=nNotifs-FIL;
  if(notifPag<0) notifPag=0;
  if(nNotifs==0) txtCentrado(T_NOTIF_VACIA[l],400,200,3,false);
  display.drawRect(20,LY-2,760,FIL*FH+4,NEGRO);
  for(int r=0;r<FIL && notifPag+r<nNotifs;r++){
    const NotifItem& n=notifs[notifPag+r]; int y=LY+r*FH;
    if(r>0) display.drawFastHLine(20,y,(nNotifs>FIL)?704:760,NEGRO);
    char f[24]; notifFechaCorta(n.mes,n.dia,f,sizeof(f));
    char lin[200]; snprintf(lin,sizeof(lin),"%s %02d:%02d  %s",f,n.hora,n.min,n.txt);
    char rc[200]; recortarTxt(lin,rc,sizeof(rc),(nNotifs>FIL)?54:58);
    txt(rc,36,y+18,2,false,NEGRO);
  }
  if(nNotifs>FIL){
    display.drawFastVLine(724,LY-2,FIL*FH+4,NEGRO);
    display.drawFastHLine(724,LY+FIL*FH/2,56,NEGRO);
    display.fillTriangle(752,LY+40,738,LY+70,766,LY+70,NEGRO);
    display.fillTriangle(752,LY+FIL*FH-40,738,LY+FIL*FH-70,766,LY+FIL*FH-70,NEGRO);
  }
  calBoton(20,400,373,56,T_NOTIF_BORR[l],2);
  calBotonIcono(407,400,373,56,T_MENUB[l],2,icon_btn_menu_24);
  refPeso=0; refrescar();
}
// Detalle de una notificacion. Devuelve 0 = Aceptar (leida), 1 = Calendario (leida), -1 = volver sin leer
static int notifDetalle(int i){
  int l=idioma(); NotifItem n=notifs[i]; char b[200];
  display.fillScreen(BLANCO);
  calCabeceraIcono();
  dibujarBateria(700,10,nivelBateria,cargando);
  char f[48]; fechaTexto(n.anio,n.mes,n.dia,f,sizeof(f)); txtCentrado(f,400,12,3,true); display.drawFastHLine(20,52,760,NEGRO);
  char ab[48]; notifEtiqueta(n.k,ab,sizeof(ab));
  snprintf(b,sizeof(b),"%02d:%02d   -   %s: %s",n.hora,n.min,T_AVISO[l],ab); txtCentrado(b,400,66,2,false);
  time_t cu=(time_t)n.cuando; struct tm tt; localtime_r(&cu,&tt);
  snprintf(b,sizeof(b),"%s %02d:%02d",T_NOTIF_SALTO[l],tt.tm_hour,tt.tm_min); txtCentrado(b,400,92,2,false);
  char lin[6][128]; int nl=calEnvolver(n.txt,40,lin,6);
  for(int k=0;k<nl;k++) txt(lin[k],40,130+k*36,3,false,NEGRO);
  calBotonIcono(20,400,373,56,T_CAL_ETQ[l],2,icon_btn_cal_24);
  calBoton(407,400,373,56,T_ACEPT[l],2);
  refPeso=0; refrescar();
  vaciarToques();
  int tx,ty; unsigned long t0=millis();
  while(millis()-t0<600000UL){
    if(!calEsperarToque(tx,ty,2000)) continue;
    if(ty>=400 && ty<456) return (tx<400) ? 1 : 0;
    if(ty<80 && tx<90) return -1;
  }
  return -1;
}
// Toques en la lista. Devuelve la pantalla siguiente.
int notifToque(int tx,int ty,bool &redib){
  redib=false;
  if(tx<90 && ty<80) return P_MENU;
  if(ty>=64 && ty<364){
    if(nNotifs>5 && tx>=724){
      if(ty<214){ if(notifPag>0) notifPag--; } else if(notifPag<nNotifs-5) notifPag++;
      redib=true; return P_NOTIF;
    }
    int i=notifPag+(ty-64)/60;
    if(i<nNotifs && tx<720){
      int a=notifs[i].anio, m=notifs[i].mes, d=notifs[i].dia;
      int acc=notifDetalle(i);
      if(acc==0 || acc==1) notifBorrar(i);                   // leida: se borra
      redib=true;
      if(acc==1){ calAnio=a; calMes=m; calSel=d; return P_CAL; }
    }
    redib=true; return P_NOTIF;
  }
  if(ty>=400 && ty<456){
    if(tx<400){ if(nNotifs>0){ nNotifs=0; notifGuardar(); } redib=true; return P_NOTIF; }
    return P_MENU;
  }
  return P_NOTIF;
}
// ===================== FIN NOTIFICACIONES =====================

void dibujarMenu(){
  if(menuPagina==1){ dibujarMenuPagina2(); return; }
  int l=idioma();
  display.fillScreen(BLANCO);
  txtCentrado(M_TIT[l], 400, 14, 3, true);
  if(iconoLunaVisible) dibujarLunaMenguante(32,18,8);   // lunita de suspension (arriba izquierda)
  dibujarBateria(700, 10, nivelBateria, cargando);
  for(int i=0;i<6;i++){
    int a = MENU_P0[i];   // accion que va en esta casilla
    int x=20+(i%2)*390, y=58+(i/2)*140, w=370, h=124;
    display.drawRect(x,y,w,h,NEGRO); display.drawRect(x+1,y+1,w-2,h-2,NEGRO);
    if(a==11){ menuBotonNotif(x,y,w,h); continue; }
    int icx = x + 12;
    int icy = y + (h - 80)/2;
    // Dibujar icono izquierda grande 80x80
    switch(a){
      case 0: display.drawBitmap(icx, icy, icon_tiempo_80x80, 80, 80, NEGRO); break; // tiempo - naturaleza
      case 1: display.drawBitmap(icx, icy, icon_astro_80x80, 80, 80, NEGRO); break; // astro - noche
      case 2: display.drawBitmap(icx, icy, icon_actualizar_80x80, 80, 80, NEGRO); break; // actualizar datos
      case 3: display.drawBitmap(icx, icy, icon_buscar_80x80, 80, 80, NEGRO); break; // buscar actualizaciones
      case 4: display.drawBitmap(icx, icy, icon_sd_80x80, 80, 80, NEGRO); break; // sd
      case 6: display.drawBitmap(icx, icy, icon_crosspoint_80x80, 80, 80, NEGRO); break; // CrossPoint
      case 7: display.drawBitmap(icx, icy, icon_calendario_80x80, 80, 80, NEGRO); break; // Calendario
      case 10: display.drawBitmap(icx, icy, icon_recuperar_80x80, 80, 80, NEGRO); break; // Recuperar notas
    }
    txtBoton((a==6) ? T_CP_ETQ[l] : (a==7) ? T_CAL_ETQ[l] : (a==10) ? T_RECUP_ETQ[l] : M_LBL[l][a], x, y, w, h);
  }
  dibujarPuntosMenu(0);
  refrescar();
}
// Devuelve la accion: 0 tiempo, 1 astro, 2 actualizar datos, 3 buscar actualizaciones, 4 SD, 5 configuracion, 6 CrossPoint (o -1)
int menuBoton(int tx,int ty){
  int col=-1, fila=-1;
  if(tx>=20 && tx<390) col=0; else if(tx>=410 && tx<780) col=1;
  if(ty>=58 && ty<182) fila=0; else if(ty>=198 && ty<322) fila=1; else if(ty>=338 && ty<462) fila=2;
  if(col<0 || fila<0) return -1;
  int idx = fila*2+col;
  if(menuPagina==1) return (idx==0) ? 4 : (idx==1 ? 5 : (idx==2 ? 2 : (idx==3 ? 3 : -1)));   // pagina 2: SD, Configuracion, Actualizar datos, Buscar
  return (idx>=0 && idx<6) ? MENU_P0[idx] : -1;
}

void redibujar(){
  switch(pantalla){
    case P_TIEMPO: dibujar(); break;
    case P_DET_TIEMPO: dibujarDetalle(detalleActual); break;
    case P_MENU: dibujarMenu(); break;
    case P_ASTRO: dibujarAstroResumen(); break;
    case P_SOL: dibujarSolDetallado(); break;
    case P_LUNA: dibujarLunaDetallada(); break;
    case P_ESTRELLAS: dibujarEstrellas(); break;
    case P_CAL: dibujarCalendario(); break;
    case P_DIA: dibujarDia(); break;
    case P_PITIDO: dibujarPitido(); break;
    case P_MICTEST: dibujarTestMic(); break;
    case P_NOTIF: dibujarNotif(); break;
  }
}
void pantallaMensaje(const char* l1,const char* l2){ display.fillScreen(BLANCO); engranaje(752,26,17); display.fillTriangle(744,46,760,46,752,54,NEGRO); txtCentrado(l1,400,180,4,true); txtCentrado(l2,400,250,2,false); txtCentrado("Configuracion activa / Configuration mode",400,330,2,false); refrescar(); }
bool configCancelada=false;   // true si se salio del portal con el boton Cancelar
void pantallaConfig(){ display.fillScreen(BLANCO); engranaje(70,70,40); txtSimple("Configuracion / Setup",140,40,5,true); display.fillRect(20,118,760,3,NEGRO); txtSimple("1. Conecta a la red / Connect to WiFi:",40,145,3,false); txtSimple(AP_NOMBRE,80,185,4,true); txtSimple("2. Abre el navegador / Open browser:",40,245,3,false); txtSimple("192.168.4.1",80,285,4,true); txtSimple("3. Elige WiFi, Idioma y Ciudad",40,345,3,false);
  display.drawRect(150,396,500,74,NEGRO); display.drawRect(151,397,498,72,NEGRO); txtCentrado("Cancelar / Cancel",400,422,3,true);   // salir sin configurar nada
  refrescar(); }

WebServer servidor(80); DNSServer dns; String tmpSsid, tmpPass; int wifiEstado=0; unsigned long wifiInicio=0; bool terminado=false;
const char PAGINA[] PROGMEM = R"rawliteral(<!DOCTYPE html><html><head><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'><title>Reader+</title><style>body{font-family:sans-serif;max-width:600px;margin:20px auto;padding:0 16px;background:#fafafa}h2{border-bottom:2px solid #333;padding-bottom:8px}button,select,input{padding:10px;margin:6px 0;width:100%;box-sizing:border-box}.sec{background:#fff;border:1px solid #ddd;padding:12px;margin:12px 0;border-radius:8px}.msg{color:#080;margin:8px 0}</style></head><body><div style='text-align:center;border-bottom:2px solid #333;padding-bottom:8px'><img src='data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAASwAAAEsAQAAAABRBrPYAAAFJUlEQVR42u1azYrrNhT+3BMYCoZjuK/QbcEPEJBgtvdlC90GNEy2xYb7BH2AAZnRUuJ0IcmWkylESqAXmkAmjnX8zfn/kdIJbngtv+Cm15PsSfYke5I9yf47sqXrusN+qeu6rg1tGdAj7OC69U812qDkUyQM28JbWqhCg4iICMcPKEkvm5bjgr0Rba8r/5KvhnusMMYPOumkxzabRkl9ltBTEjmCA1QlaUm2AHTasWbaJF0fOw4AMMcvfZukVkSUWBEREhEPkAEgPq/X8LborCbgBMABAQD06nc1vBkrIiyfIixeiWS5yQBWVVuBkurCCJojT3f42wzgt2SNP6KUSKLqarRXIGrKARjhskcHAP3clLh69PgBoNfzqrQ2Sb9jBuGAHgDNUbjj3BhZxPIuYlLCmAAGKEVXzxU2hYh4ZvHKZ1eOaOxTSqJqDxlBZwdAJ2e1NmUVUy+p75VEl2XPIhOggJwvqZY3N+Ywcmeb/I9WilOLhwQACGpLlnNDLBwAwE1X9/vmyJoNABJ/tRhDV7fEwhuZi3insUlSQnj50PRR3B/bc8gM188I3y/WYrHWcx3aK8AfGvgBhE5fqq6vlXQzIPlvu2Vq0Ju2cACcLAwLgNfifDzW6i30yVcD+NIOs8MPV99xxSZruOwb3Fwv6Yjhuv3o13ir4s39vqFcVSsdw76toZ23i2xO11QBv4zS+liY3facKy7GQtoK3symrtBdJaUw3jEI6DV5km3q36hU0byhsjTUU3qXAo1lAig24zF/HrmpU92pbCltUiNpX+ZGl71jAAb0qR25WVLPXJYElmkrplAgw1TbDYqUusOQh4+/EHRTx6W+KFqr5m5GcyFrjcSkCNiPMqGGtxHoUjlQZu0Bt8TpTJWkoQPeYqZUvhhs2irgWYmIWQ5Xi3HIMjUeYmwa2dLDMmE3m4pYVeEhnFS1G50BKNtW67uu6wZA0oQEC8R/khYqJCW7ORxFSW3UWV6wfHsXXYgmlle9lcFRiZbGZSWU0VhsNIMFQDej+WxKEUCsSmjiV5P6GrT8kIgYFopoXGxmiLzXTB+S1SZG2YgmlrPiKmcZX2Z1zzIB7Gm1KKhqXnDF1tHH658AMJ79MpS9/+28mShljC22MoGEsxHiYlXupaQiOQ1/9xroF3tIcZWSyu28gbIhWIxSPEFNRuU74sE1VqDC7YXkfYJ4tluASBWaFMFFXj4nks9dEauyadnJhG/4FT36InMuh6p6uv+uhNWuGgJUIanN6okhTjJtQ3levB3NFDlbJAbY7kYV2spHeprjW4odTK6wAu0O77xDoKIixM2HW9EC7c1AQZ8v66C7Fa27OlXsALYX99pPFW2qWXfs0JZ62s1uDRPlv1ax+3n72cne7kPruk4/lLf5AWiHnCXDyyN5o/BQSQ3CACxD3KMJAwC9Hlo02PS8aAzLG84LcF708ta2pxrrlqTs42M8sIXK5zUNM2Ag7xxZgDwCeVfuH1ejvbqegCPDHQnxGsE1oYWuA0ac5myRESdgOeTqWJ1DeizDYgwMDICl22W5akntPC9bUMwADPtcM+rQ6OufiVDfyJvRoxKBBkYdq/U9sTDOAA5j3BDRl1m51ns9e/Zk2cOTh2dPNp1HVZ4IxKfIF7HgAbbb2WV9LAQCRgJMeo/r/IaG81MjlkQsG7FkxVI8eqvjrXv+guhRZOGhaO6haLNuRsM6IK/DRpFQSJrrwuVm6h39W5HgLF+3cD+Lh/AzZJ5kT7In2ZPs/0v2D6u9feEbk3ovAAAAAElFTkSuQmCC' width='120' height='120' alt='Reader+'></div><div class='sec'><h3>1. WiFi</h3><select id='redes'></select><button onclick='buscarRedes()' style='background:#eee'>🔄 Re-escanear redes</button><input id='clave' placeholder='Contrasena WiFi' type='password'><button onclick='conectar()'>Conectar WiFi</button><div class='msg' id='mWifi'></div></div><div class='sec'><h3>2. Idioma / Language</h3><select id='lang'><option value='0'>Espanol</option><option value='1'>English</option><option value='2'>Portugues</option><option value='3'>Francais</option><option value='4'>Italiano</option><option value='5'>Deutsch</option></select><h3>3. Unidades / Units</h3><select id='unidad'><option value='0'>Celsius C - km/h</option><option value='1'>Fahrenheit F - mph</option></select><h3>4. Formato Fecha / Date</h3><select id='fmtFecha'><option value='0'>ES: lunes, 14 de octubre</option><option value='1'>US: October - Wednesday 14</option><option value='2'>ISO: 2026-10-14</option></select><h3>5. La semana empieza / Week starts</h3><select id='semana'><option value='1'>Lunes / Monday</option><option value='0'>Domingo / Sunday</option></select><h3>6. Ciudad / City</h3><input id='q' placeholder='Escribe tu ciudad'><button onclick='buscarCiudad()'>Buscar ciudad</button><div id='lista'></div><div class='msg' id='mCiudad'></div></div><div class='sec'><h3>7. Voz a texto / Speech to text</h3><select id='sttprov'><option value='0'>Groq (Whisper, plan gratis / free)</option><option value='1'>OpenAI</option></select><div style='display:flex;align-items:center;gap:8px'><input id='sttkey' placeholder='API key' type='password' style='flex:1 1 auto;width:auto;min-width:0;height:46px;font-size:16px'><span id='sttok' style='display:none;flex:0 0 auto;color:#1f9d3a;font-size:26px;font-weight:bold'>&#10004;</span><button id='sttedit' style='display:none;flex:0 0 46px;width:46px;height:46px;padding:0;margin:6px 0;font-size:22px;line-height:1' onclick='editarStt()' title='Editar / Edit'>&#9998;</button></div><button id='sttsave' onclick='guardarStt()'>Guardar clave / Save key</button><div class='msg' id='mStt'></div></div><div class='sec'><h3>8. Refresco de pantalla / Screen refresh</h3><div style='font-size:14px;margin:4px 0'>Refresco total (con parpadeo) cada N cambios. Menos = pantalla mas limpia; mas = mas rapido.<br>Full refresh (flashing) every N changes. Lower = cleaner; higher = faster.</div><select id='refn' onchange='guardarRef()'><option value='1'>1 - Siempre total / Always full</option><option value='5'>5</option><option value='8'>8</option><option value='10'>10</option><option value='15'>15</option><option value='20'>20</option></select><div class='msg' id='mRef'></div></div><div class='sec'><button onclick='terminar()' style='width:100%;padding:14px;font-size:18px'>Aceptar / OK</button><div class='msg' id='mFin'></div></div><script>let ciudades=[], t=null;const $=id=>document.getElementById(id);async function buscarRedes(){$('redes').innerHTML='<option>Buscando redes...</option>';try{const r=await fetch('/redes');const l=await r.json();const sel=$('redes');sel.innerHTML='';if(!l.length){sel.innerHTML='<option>No se encontraron redes</option>';return;}l.forEach(x=>{const o=document.createElement('option');o.value=x.s;o.textContent=x.s+(x.l?' (con clave)':' (abierta)')+'  '+x.r+' dBm';sel.appendChild(o);});}catch(e){$('redes').innerHTML='<option>Error al buscar</option>';}}async function conectar(){const s=$('redes').value;if(!s)return;$('mWifi').textContent='Conectando...';try{await fetch('/wifi',{method:'POST',body:new URLSearchParams({ssid:s,pass:$('clave').value})});}catch(e){}sondeo();}function sondeo(){clearInterval(t);t=setInterval(async()=>{try{const j=await (await fetch('/estado')).json();if(j.wifi==1){$('mWifi').textContent='Conectando...';}if(j.wifi==2){$('mWifi').textContent='Conectada a '+j.ssid;clearInterval(t);}if(j.wifi==3){$('mWifi').textContent='No se pudo conectar.';clearInterval(t);}}catch(e){}},1500);}async function buscarCiudad(){const q=$('q').value.trim();if(!q)return;$('mCiudad').textContent='Buscando...';$('lista').innerHTML='';try{const ln=$('lang').value;const langs=['es','en','pt','fr','it','de'];const j=await (await fetch('/ciudades?q='+encodeURIComponent(q)+'&l='+langs[ln])).json();if(j.error){$('mCiudad').textContent=j.error;return;}ciudades=j;if(!j.length){$('mCiudad').textContent='Sin resultados';return;}$('mCiudad').textContent='Elige:';j.forEach((c,i)=>{const b=document.createElement('button');b.className='sec';b.textContent=[c.n,c.r,c.p].filter(Boolean).join(', ');b.onclick=()=>elegir(i);$('lista').appendChild(b);});}catch(e){$('mCiudad').textContent='Error';}}async function elegir(i){const c=ciudades[i];const ln=$('lang').value;const uni=$('unidad').value;const fmt=$('fmtFecha').value;try{await fetch('/guardar',{method:'POST',body:new URLSearchParams({n:c.n,la:c.la,lo:c.lo,lang:ln,unidad:uni,fmtFecha:fmt,semana:$('semana').value})});$('mCiudad').textContent='Guardado / Saved';$('lista').innerHTML='';}catch(e){$('mCiudad').textContent='Error al guardar';}}async function terminar(){try{await fetch('/fin',{method:'POST'});}catch(e){}$('mFin').textContent='OK. Reiniciando / Restarting...';}async function cargarStt(){try{const r=await fetch('/sttinfo');const j=await r.json();$('sttprov').value=j.prov;if(j.set){$('sttkey').type='text';$('sttkey').value=j.mask;$('sttkey').disabled=true;$('sttprov').disabled=true;$('sttok').style.display='inline';$('sttedit').style.display='inline-block';$('sttsave').style.display='none';}else{$('sttkey').type='password';$('sttkey').value='';$('sttkey').disabled=false;$('sttprov').disabled=false;$('sttok').style.display='none';$('sttedit').style.display='none';$('sttsave').style.display='inline-block';}}catch(e){}}
function editarStt(){$('sttkey').type='password';$('sttkey').value='';$('sttkey').disabled=false;$('sttprov').disabled=false;$('sttok').style.display='none';$('sttedit').style.display='none';$('sttsave').style.display='inline-block';$('sttkey').focus();}
async function guardarStt(){if(!$('sttkey').value.trim()){$('mStt').textContent='Falta la clave / Key missing';return;}try{await fetch('/stt',{method:'POST',body:new URLSearchParams({p:$('sttprov').value,k:$('sttkey').value})});$('mStt').textContent='OK';cargarStt();}catch(e){$('mStt').textContent='Error';}}
async function cargarRef(){try{const r=await fetch('/refinfo');const j=await r.json();$('refn').value=j.n;}catch(e){}}async function guardarRef(){try{await fetch('/ref',{method:'POST',body:new URLSearchParams({n:$('refn').value})});$('mRef').textContent='OK';}catch(e){$('mRef').textContent='Error';}}cargarStt();cargarRef();buscarRedes();sondeo();</script></body></html>)rawliteral";
void hRaiz(){ servidor.send(200,"text/html; charset=utf-8", PAGINA); }
void hRedes(){ int n=WiFi.scanNetworks(false,false,false,300); DynamicJsonDocument doc(8192); JsonArray arr=doc.to<JsonArray>(); for(int i=0;i<n && (int)arr.size()<15;i++){ String s=WiFi.SSID(i); if(!s.length()) continue; bool dup=false; for(JsonVariant v:arr){ JsonObject o=v.as<JsonObject>(); if(o["s"]==s){dup=true;break;}} if(dup) continue; JsonObject o=arr.add<JsonObject>(); o["s"]=s; o["r"]=WiFi.RSSI(i); o["l"]=WiFi.encryptionType(i)!=WIFI_AUTH_OPEN; } WiFi.scanDelete(); String out; serializeJson(doc,out); servidor.send(200,"application/json; charset=utf-8", out); }
void hWifi(){ tmpSsid=servidor.arg("ssid"); tmpPass=servidor.arg("pass"); WiFi.begin(tmpSsid.c_str(), tmpPass.c_str()); wifiEstado=1; wifiInicio=millis(); servidor.send(200,"application/json","{\"ok\":true}"); }
void hEstado(){ String s="{\"wifi\":"+String(wifiEstado)+",\"ssid\":\""; s+=(wifiEstado==2?tmpSsid:cfg.ssid); s+="\"}"; servidor.send(200,"application/json; charset=utf-8",s); }
void hCiudades(){ if(WiFi.status()!=WL_CONNECTED){ servidor.send(200,"application/json; charset=utf-8","{\"error\":\"Conecta primero la WiFi\"}"); return; } String apiLang = servidor.arg("l"); if(apiLang.length() == 0) apiLang = "es"; String url="https://geocoding-api.open-meteo.com/v1/search?name="+urlEnc(servidor.arg("q"))+"&count=20&language="+apiLang+"&format=json"; WiFiClientSecure cl; cl.setInsecure(); HTTPClient http; http.begin(cl,url); int cod=http.GET(); if(cod!=200){http.end(); servidor.send(200,"application/json; charset=utf-8","{\"error\":\"No se pudo buscar.\"}"); return;} DynamicJsonDocument in(4096); deserializeJson(in,http.getString()); http.end(); DynamicJsonDocument out(4096); JsonArray arr=out.to<JsonArray>(); if(in.containsKey("results")) { JsonArray _results = in["results"].as<JsonArray>(); for(JsonObject r: _results){ JsonObject o=arr.add<JsonObject>(); o["n"]=r["name"]|""; o["r"]=r["admin1"]|""; o["p"]=r["country"]|""; o["la"]=r["latitude"]; o["lo"]=r["longitude"]; } } String s; serializeJson(out,s); servidor.send(200,"application/json; charset=utf-8",s); }
void hRefInfo(){ int n=10; prefs.begin("tiempo",true); n=prefs.getInt("ref_n",10); prefs.end(); servidor.send(200,"application/json",String("{\"n\":")+String(n)+"}"); }
void hRef(){ int n=servidor.arg("n").toInt(); if(n>=1 && n<=40){ prefs.begin("tiempo",false); prefs.putInt("ref_n",n); prefs.end(); refLimite=n; } servidor.send(200,"application/json","{\"ok\":true}"); }
void hSttInfo(){                                            // dice si hay clave guardada (sin enviarla): solo las 4 primeras letras
  prefs.begin("tiempo",true); String k=prefs.getString("stt_key",""); int pv=prefs.getInt("stt_prov",0); prefs.end();
  String m=""; if(k.length()>=8){ m=k.substring(0,4); m+="************"; }
  String j="{\"set\":"; j+=(k.length()>=8)?"true":"false"; j+=",\"prov\":"; j+=String(pv); j+=",\"mask\":\""; j+=m; j+="\"}";
  servidor.send(200,"application/json",j);
}
void hStt(){ int pv=servidor.arg("p").toInt(); String k=servidor.arg("k"); k.trim(); prefs.begin("tiempo",false); prefs.putInt("stt_prov",pv); if(k.length()>0) prefs.putString("stt_key",k); prefs.end(); servidor.send(200,"application/json","{\"ok\":true}"); }
void hGuardar(){ String n=servidor.arg("n"); float la=servidor.arg("la").toFloat(); float lo=servidor.arg("lo").toFloat(); int ln=servidor.arg("lang").toInt(); int uni=servidor.arg("unidad").toInt(); if(servidor.hasArg("uni")) uni=servidor.arg("uni").toInt(); int fmt=servidor.arg("fmtFecha").toInt(); if(servidor.hasArg("fmt")) fmt=servidor.arg("fmt").toInt(); if(n.length()==0){servidor.send(400,"text/plain","falta ciudad"); return;} guardarCiudad(n,la,lo,ln,uni,fmt); if(servidor.hasArg("semana")) guardarSemana(servidor.arg("semana").toInt()); servidor.send(200,"application/json","{\"ok\":true}"); }
void hFin(){ servidor.send(200,"application/json","{\"ok\":true}"); terminado=true; }   // boton Aceptar: cierra el portal y reinicia
void hOtros(){ servidor.sendHeader("Location","http://192.168.4.1/"); servidor.send(302,"text/plain",""); }
void procesarWifi(){ if(wifiEstado!=1) return; if(WiFi.status()==WL_CONNECTED){wifiEstado=2; guardarWifi(tmpSsid,tmpPass);} else if(millis()-wifiInicio>20000){wifiEstado=3; WiFi.disconnect(false);} }
void modoConfiguracion(){
  pantallaConfig(); WiFi.mode(WIFI_AP_STA); WiFi.softAP(AP_NOMBRE); delay(500); dns.start(53,"*",WiFi.softAPIP()); servidor.on("/",hRaiz); servidor.on("/redes",hRedes); servidor.on("/wifi",HTTP_POST,hWifi); servidor.on("/estado",hEstado); servidor.on("/ciudades",hCiudades); servidor.on("/guardar",HTTP_POST,hGuardar); servidor.on("/stt",HTTP_POST,hStt); servidor.on("/sttinfo",HTTP_GET,hSttInfo); servidor.on("/refinfo",HTTP_GET,hRefInfo); servidor.on("/ref",HTTP_POST,hRef); servidor.on("/fin",HTTP_POST,hFin); servidor.onNotFound(hOtros); servidor.begin();
  if(cfg.ssid.length()){ tmpSsid=cfg.ssid; tmpPass=cfg.pass; WiFi.begin(tmpSsid.c_str(), tmpPass.c_str()); wifiEstado=1; wifiInicio=millis(); }
  configCancelada=false;
  unsigned long t0=millis();
  while(!terminado && !configCancelada && millis()-t0<TIEMPO_PORTAL_MS){
    dns.processNextRequest(); servidor.handleClient(); procesarWifi();
    int ctx,cty; if(leerGesto(ctx,cty)==1 && ctx>=150 && ctx<650 && cty>=392) configCancelada=true;   // boton Cancelar
    delay(5);
  }
  servidor.stop(); dns.stop(); WiFi.softAPdisconnect(true);
  if(terminado){delay(2000); ESP.restart();}
  if(configCancelada){ WiFi.disconnect(true,true); WiFi.mode(WIFI_OFF); esp_wifi_stop(); }
}
void apagarTodoAntesDormir(){
  // Apagado real para bajo consumo
  Serial.println("Apagando perifericos...");
  // EPD OFF
  pinMode(PIN_EPD_PWR, OUTPUT); digitalWrite(PIN_EPD_PWR, LOW);
  // TOUCH OFF
  pinMode(PIN_TOUCH_PWR, OUTPUT); digitalWrite(PIN_TOUCH_PWR, LOW);
  pinMode(PIN_TOUCH_RST, OUTPUT); digitalWrite(PIN_TOUCH_RST, LOW);
  pinMode(PIN_TOUCH_INT, INPUT_PULLDOWN);
  // I2C OFF
  Wire.end();
  sensorWire.end();
  // SDA/SCL en flotante para no chupar
  pinMode(PIN_TOUCH_SDA, INPUT); pinMode(PIN_TOUCH_SCL, INPUT);
  pinMode(PIN_SDA, INPUT); pinMode(PIN_SCL, INPUT);
  // WiFi OFF total
  WiFi.disconnect(true, true);
  WiFi.mode(WIFI_OFF);
  esp_wifi_stop();
  delay(100);
}

uint64_t calcularSegHastaManana(){
  time_t ahora=time(nullptr);
  if(ahora<1700000000) return INTERVALO_MIN*60ULL;
  struct tm ti; localtime_r(&ahora,&ti);
  int h=ti.tm_hour;
  if(h>=HORA_NOCHE_INI || h<HORA_NOCHE_FIN){
    int segHoy = ti.tm_hour*3600 + ti.tm_min*60 + ti.tm_sec;
    int seg7 = 7*3600;
    uint64_t seg;
    if(h>=HORA_NOCHE_INI) seg = (24*3600 - segHoy) + seg7;
    else seg = seg7 - segHoy;
    if(seg<60) seg=60;
    return seg;
  }
  return INTERVALO_MIN*60ULL;
}

#define HORA_COPIA 3                         // hora (local) de la copia nocturna de notas a la SD
RTC_DATA_ATTR time_t rtc_proxCopia=0;        // proxima copia programada (0 = ninguna)
static time_t proximaHoraCopia(time_t ahora){   // proxima aparicion de HORA_COPIA:00 posterior a 'ahora'
  struct tm t; localtime_r(&ahora,&t); t.tm_hour=HORA_COPIA; t.tm_min=0; t.tm_sec=0; t.tm_isdst=-1;
  time_t c=mktime(&t);
  if(c<=ahora+30){ t.tm_mday++; t.tm_isdst=-1; c=mktime(&t); }
  return c;
}
void dormirSeg(uint64_t seg){
  if(seg<30) seg=30;
  uint64_t segReal = seg; uint64_t segTimer = 0;
  time_t ahora=time(nullptr);
  if(ahora>1700000000){
    struct tm ti; localtime_r(&ahora,&ti);
    if(ti.tm_hour>=HORA_NOCHE_INI || ti.tm_hour<HORA_NOCHE_FIN){
      segReal = calcularSegHastaManana();
      Serial.printf("Noche (%dh) durmiendo hasta las 7h: %llu s\n", ti.tm_hour, segReal);
    }
    proximaAct = ahora+(time_t)segReal;
    segTimer = segReal;
    uint32_t sa=avisosSegHasta(ahora);                         // si hay un aviso antes del proximo refresco, se despierta para el
    if(sa>0 && sa<segTimer){ segTimer=(sa<3)?3:sa; Serial.printf("Aviso en %u s\n",(unsigned)sa); }
    if(notasSucias && notasCopiaIntentos<3){                   // hay notas sin copiar a la SD: se despierta de madrugada para hacerlo
      time_t pc=proximaHoraCopia(ahora); rtc_proxCopia=pc;
      uint32_t sc=(uint32_t)(pc-ahora);
      if(sc<segTimer){ segTimer=(sc<3)?3:sc; Serial.printf("Copia de notas en %u s\n",(unsigned)sc); }
    } else rtc_proxCopia=0;
  } else {
    proximaAct=0; rtc_proxCopia=0;
  }
  Serial.printf("Durmiendo %llu s - wake ARRIBA (GPIO%d) largo\n", segReal, PIN_BTN_UP);
  Serial.flush();
  apagarTodoAntesDormir();
  { unsigned long tw=millis(); while((digitalRead(PIN_BTN_UP)==LOW || digitalRead(PIN_BTN_DOWN)==LOW || digitalRead(PIN_BTN_AI)==LOW) && millis()-tw<5000) delay(20); }
  delay(150);
  // Wake SOLO con ARRIBA (ahora GPIO4) - con hold
  pinMode(PIN_BTN_UP, INPUT_PULLUP);
  rtc_gpio_init((gpio_num_t)PIN_BTN_UP);
  rtc_gpio_set_direction((gpio_num_t)PIN_BTN_UP, RTC_GPIO_MODE_INPUT_ONLY);
  rtc_gpio_pullup_en((gpio_num_t)PIN_BTN_UP);
  rtc_gpio_pulldown_dis((gpio_num_t)PIN_BTN_UP);
  rtc_gpio_hold_dis((gpio_num_t)PIN_BTN_UP);
  rtc_gpio_hold_en((gpio_num_t)PIN_BTN_UP);
  uint64_t mascara = (1ULL<<PIN_BTN_UP);
  uint64_t status = esp_sleep_get_ext1_wakeup_status();
  Serial.printf("Mascara wake: 0x%llx status previo: 0x%llx\n", mascara, status);
  esp_sleep_enable_ext1_wakeup_io(mascara, ESP_EXT1_WAKEUP_ALL_LOW);
  esp_sleep_enable_timer_wakeup((segTimer?segTimer:segReal)*1000000ULL);
  esp_deep_sleep_start();
}
void dormir(uint64_t minutos){ dormirSeg(minutos*60ULL); }
void esperarSoltar(int pin){ unsigned long t=millis(); while(digitalRead(pin)==LOW && millis()-t<5000) delay(20); delay(60); }

// ================= SD - Explorador de firmwares =================
// ---- Flujo "Actualizar desde SD" por FASES con reinicio ----
// La EPD y la SD comparten SCK/MOSI y Seeed_GFX no se recupera si se le quita el bus
// a mitad de ejecucion. Solucion: nunca usar pantalla y SD en el mismo arranque
// despues de tocar la SD. La EPD conserva la ultima imagen aunque reiniciemos.
//   fase 1: (arranque) leer SD -> guardar lista en NVS -> reiniciar
//   fase 2: (arranque normal) dibujar explorador desde NVS; si se elige .bin -> fase 3
//   fase 3: (arranque) montar SD e instalar el .bin sin tocar la pantalla -> reiniciar
//   fase 4: (arranque normal) mostrar el error de la fase 3
int sdFaseLeer(){ Preferences pp; pp.begin("sdmode", true); int f = pp.getInt("fase", 0); pp.end(); return f; }
void sdFaseGuardar(int f){ Preferences pp; pp.begin("sdmode", false); pp.putInt("fase", f); pp.end(); }

// Sonda: intenta leer el sector 0 en crudo y dice si la tarjeta responde en este punto
static bool probeSD(const char* tag){
  static uint8_t pb[512];
  bool ok = sdFat.card()->readSector(0, pb);
  Serial.printf("PROBE %s: readSector(0) %s  err=0x%x data=0x%x\n", tag, ok ? "OK" : "FALLO", sdFat.sdErrorCode(), sdFat.sdErrorData());
  Serial.flush();
  return ok;
}

bool iniciarSD(){
  if(sdIniciada) return true;
  Serial.println("Iniciando SD (FAT32/exFAT)...");
  pinMode(15, OUTPUT); digitalWrite(15, HIGH);
  pinMode(PIN_SD_CS, OUTPUT); digitalWrite(PIN_SD_CS, HIGH);
  pinMode(PIN_SD_MISO, INPUT_PULLUP);
  SPI.end(); delay(50);
  SPI.begin(PIN_SD_SCK, PIN_SD_MISO, PIN_SD_MOSI, PIN_SD_CS);
  delay(50);

  // 1) Intenta SdFat (soporta FAT32 y exFAT 64GB) - como CrossPoint
  Serial.println("Try SdFat exFAT/FAT32...");
  SdSpiConfig cfg(PIN_SD_CS, DEDICATED_SPI, SD_SCK_MHZ(4), &SPI);
  if(sdFat.begin(cfg)){
    sdIniciada = true;
    usandoSdFat = true;
    Serial.println("SdFat OK - FAT32/exFAT OK");
    probeSD("1 tras-begin");
    // info
    uint64_t total = (uint64_t)sdFat.clusterCount()*sdFat.bytesPerCluster();
    Serial.printf("Card size: %llu MB\n", total/(1024*1024));
    probeSD("2 tras-size");
    // OJO: NO tocar pinMode()/digitalWrite() de CS (ni otros pines del bus) con la SD montada:
    // el pinMode() sobre un pin ya asignado a SPI hace que el core suelte el bus y SdFat deja de leer.
    // El flujo por fases (sdFase1/sdFase3Instalar) reinicia el ESP antes de volver a usar la pantalla.
    probeSD("3 final-iniciarSD");
    return true;
  }
  Serial.printf("SdFat fail: 0x%x 0x%x\n", sdFat.sdErrorCode(), sdFat.sdErrorData());

  // 2) Fallback libreria SD oficial (solo FAT32)
  SPI.end(); delay(50);
  SPI.begin(PIN_SD_SCK, PIN_SD_MISO, PIN_SD_MOSI, PIN_SD_CS);
  delay(50);
  Serial.println("Try SD.h FAT32...");
  if(SD.begin(PIN_SD_CS, SPI, 1000000)){
    sdIniciada = true;
    usandoSdFat = false;
    Serial.println("SD.h OK FAT32");
    return true;
  }
  SPI.end();
  sdIniciada = false;
  usandoSdFat = false;
  Serial.println("SD FAIL - no card");
  return false;
}

// Copia nocturna: escribe /AstroWeather/notas.txt en la SD. Se llama en un arranque dedicado: despues NO se usa la pantalla
// (la SD y la pantalla comparten bus), solo se vuelve a dormir.
bool sdCopiarNotas(){
  if(!iniciarSD()) return false;
  static char buf[NOTAS_MAX*(NOTA_TXT+130)+400];
  size_t o=0; time_t ahora=time(nullptr); struct tm t; localtime_r(&ahora,&t);
  o+=snprintf(buf+o,sizeof(buf)-o,"# AstroWeather - copia de notas %04d-%02d-%02d %02d:%02d\r\n# fecha;hora;origen (T=teclado V=voz);avisos;mascara_avisos;mascara_sin_sonido;texto\r\n",t.tm_year+1900,t.tm_mon+1,t.tm_mday,t.tm_hour,t.tm_min);
  for(int i=0;i<nNotas && o+NOTA_TXT+140<sizeof(buf);i++){
    char av[64]; av[0]=0; if(notas[i].aviso) avisoTexto(notas[i].aviso,notas[i].silencio,av,sizeof(av));
    char tx[NOTA_TXT]; strlcpy(tx,notas[i].txt,sizeof(tx));
    for(char* q=tx;*q;q++){ if(*q==';') *q=','; else if((uint8_t)*q<32) *q=' '; }          // el texto no puede romper las columnas
    o+=snprintf(buf+o,sizeof(buf)-o,"%04d-%02d-%02d;%02d:%02d;%c;%s;%lu;%lu;%s\r\n",notas[i].anio,notas[i].mes+1,notas[i].dia,notas[i].hora,notas[i].min,
                notas[i].origen?'V':'T',av,(unsigned long)notas[i].aviso,(unsigned long)notas[i].silencio,tx);
  }
  bool ok=false;
  if(usandoSdFat){
    if(!sdFat.exists("/AstroWeather")) sdFat.mkdir("/AstroWeather");
    FsFile f=sdFat.open("/AstroWeather/notas.txt",O_WRONLY|O_CREAT|O_TRUNC);
    if(f.isOpen()){ ok=(f.write((const uint8_t*)buf,o)==o); f.close(); }
  } else {
    if(!SD.exists("/AstroWeather")) SD.mkdir("/AstroWeather");
    SD.remove("/AstroWeather/notas.txt");
    File f=SD.open("/AstroWeather/notas.txt",FILE_WRITE);
    if(f){ ok=(f.write((const uint8_t*)buf,o)==o); f.close(); }
  }
  Serial.printf("Copia de notas a la SD: %s (%u bytes, %d notas)\n",ok?"OK":"FALLO",(unsigned)o,nNotas); Serial.flush();
  return ok;
}

static void hexDumpSD(const uint8_t* b, int n){
  for(int i=0;i<n;i+=16){
    Serial.printf("  %03x: ", i);
    for(int j=0;j<16 && i+j<n;j++) Serial.printf("%02x ", b[i+j]);
    Serial.println();
  }
  Serial.flush();
}

// Diagnostico: lee sectores en crudo y decodifica el directorio raiz exFAT
void diagExfatRoot(){
  uint8_t* b=(uint8_t*)malloc(512);
  if(!b){ Serial.println("DIAG: malloc fail"); return; }
  auto rd32=[&](int o)->uint32_t{ return (uint32_t)b[o]|((uint32_t)b[o+1]<<8)|((uint32_t)b[o+2]<<16)|((uint32_t)b[o+3]<<24); };

  Serial.println("DIAG: leyendo sector 0 de la tarjeta"); Serial.flush();
  if(!sdFat.card()->readSector(0, b)){
    Serial.printf("DIAG: readSector(0) FALLO err=0x%x data=0x%x\n", sdFat.sdErrorCode(), sdFat.sdErrorData()); Serial.flush();
    free(b); return;
  }
  hexDumpSD(b, 64);
  Serial.printf("DIAG: bytes 510/511 = %02x %02x (esperado 55 aa) | tipo particion1=0x%02x\n", b[510], b[511], b[450]); Serial.flush();

  uint32_t part = 0;
  if(b[3]=='E' && b[4]=='X' && b[5]=='F'){ part = 0; Serial.println("DIAG: sin MBR, el sector 0 ya es boot exFAT"); }
  else { part = rd32(446+8); Serial.printf("DIAG: particion1 empieza en sector %u, tamano %u sectores\n", (unsigned)part, (unsigned)rd32(446+12)); }
  Serial.flush();

  if(!sdFat.card()->readSector(part, b)){
    Serial.printf("DIAG: readSector(boot=%u) FALLO err=0x%x\n", (unsigned)part, sdFat.sdErrorCode()); Serial.flush();
    free(b); return;
  }
  char sig[9]; memcpy(sig, b+3, 8); sig[8]=0;
  Serial.printf("DIAG: boot sector firma='%s'\n", sig);
  uint32_t fatOff   = rd32(80);
  uint32_t fatLen   = rd32(84);
  uint32_t heapOff  = rd32(88);
  uint32_t nClust   = rd32(92);
  uint32_t rootClu  = rd32(96);
  uint8_t  bpsShift = b[108];
  uint8_t  spcShift = b[109];
  Serial.printf("DIAG: fatOff=%u fatLen=%u heapOff=%u clusters=%u rootCluster=%u bpsShift=%u spcShift=%u\n",
                (unsigned)fatOff,(unsigned)fatLen,(unsigned)heapOff,(unsigned)nClust,(unsigned)rootClu,(unsigned)bpsShift,(unsigned)spcShift);
  Serial.flush();

  uint64_t rootSector = (uint64_t)part + heapOff + ((uint64_t)(rootClu-2) << spcShift);
  Serial.printf("DIAG: primer sector del directorio raiz = %u\n", (unsigned)rootSector); Serial.flush();
  if(!sdFat.card()->readSector((uint32_t)rootSector, b)){
    Serial.printf("DIAG: readSector(raiz) FALLO err=0x%x\n", sdFat.sdErrorCode()); Serial.flush();
    free(b); return;
  }
  Serial.println("DIAG: primeros 128 bytes del directorio raiz:"); hexDumpSD(b, 128);
  Serial.print("DIAG: tipos de entrada (1er byte de cada 32): ");
  for(int i=0;i<512;i+=32) Serial.printf("%02x ", b[i]);
  Serial.println(); Serial.flush();
  free(b);
}

std::vector<String> listarBinsSD(){
  std::vector<String> lista;
  if(!iniciarSD()) return lista;
  auto esBin = [](String n){ n.toLowerCase(); return n.endsWith(".bin"); };
  Serial.println("listarBinsSD start");
  Serial.flush();

  if(usandoSdFat){
    Serial.printf("LST: fatType=%d (64=exFAT, 32=FAT32)\n", (int)sdFat.fatType()); Serial.flush();
    probeSD("4 pre-ls");
    Serial.println("LST: contenido de la raiz segun SdFat.ls():"); Serial.flush();
    sdFat.ls(&Serial, "/", LS_SIZE);
    Serial.println("LST: fin ls()"); Serial.flush();
    FsFile root = sdFat.open("/", O_RDONLY);
    Serial.printf("LST: root.isOpen=%d isDir=%d\n", (int)root.isOpen(), (int)root.isDir()); Serial.flush();
    if(root.isOpen()){
      FsFile f;
      int cnt=0;
      while(f.openNext(&root, O_RDONLY)){
        cnt++;
        if(cnt>100){ Serial.println("limit 100 files"); f.close(); break; }
        if(!f.isDir()){
          char name[128];
          if(f.getName(name, sizeof(name))){
            String sName = String(name);
            // ignora archivos del sistema
            if(sName.startsWith("System Volume") || sName.startsWith(".")) { f.close(); continue; }
            Serial.printf("File %d: %s\n", cnt, name);
            if(esBin(sName)){
              String path = "/";
              path += sName;
              lista.push_back(path);
              Serial.printf(" -> BIN added\n");
            }
          }
        }
        f.close();
        yield();
        delay(5);
      }
      if(cnt==0){
        // Plan B: si openNext no devuelve nada, rebobinar y usar openNextFile()
        Serial.println("LST: openNext dio 0 entradas, probando rewind + openNextFile"); Serial.flush();
        root.rewind();
        FsFile g = root.openNextFile();
        while(g){
          cnt++;
          char nm[128]; nm[0]=0;
          g.getName(nm, sizeof(nm));
          bool esDir = g.isDir();
          Serial.printf("LST2: %s %s\n", esDir ? "[DIR] " : "[FILE]", nm); Serial.flush();
          if(!esDir){
            String sName = String(nm);
            if(!(sName.startsWith("System Volume") || sName.startsWith(".")) && esBin(sName)){
              lista.push_back(String("/") + sName);
              Serial.println("LST2:  -> BIN added"); Serial.flush();
            }
          }
          g.close();
          if(cnt>100) break;
          g = root.openNextFile();
        }
        Serial.printf("LST: tras plan B cnt=%d sdErrorCode=0x%x data=0x%x\n", cnt, sdFat.sdErrorCode(), sdFat.sdErrorData()); Serial.flush();
        if(cnt==0) diagExfatRoot();
      }
      root.close();
      Serial.printf("Root done %d files %d bins\n", cnt, (int)lista.size()); Serial.flush();
    } else {
      Serial.println("root open FAIL");
    }
  } else {
    File root = SD.open("/");
    if(root){
      File f = root.openNextFile();
      while(f){
        if(!f.isDirectory()){
          String name = String(f.name());
          if(name.startsWith("/")) name = name.substring(1);
          if(esBin(name)){
            lista.push_back("/"+name);
          }
        }
        f = root.openNextFile();
      }
      root.close();
    }
  }
  Serial.println("LST: antes de sort"); Serial.flush();
  std::sort(lista.begin(), lista.end());
  Serial.println("LST: despues de sort"); Serial.flush();
  Serial.printf("listarBinsSD end %d bins\n", (int)lista.size());
  Serial.flush();
  return lista;
}

// FASE 1: se ejecuta al arrancar (tras display.begin) SIN dibujar nada. No vuelve.
void sdFase1(){
  Serial.println("SDF1: leyendo SD sin tocar la pantalla"); Serial.flush();
  setCpuFrequencyMhz(240);
  String lista="", tamS="", msg="";
  sdIniciada = false;
  if(!iniciarSD()){
    msg = "nosd";
  } else {
    std::vector<String> bins = listarBinsSD();
    if(bins.empty()) msg = "nobin";
    for(size_t i=0; i<bins.size() && i<30; i++){
      uint32_t fsz=0;
      if(usandoSdFat){
        FsFile tf = sdFat.open(bins[i].c_str(), O_RDONLY);
        if(tf.isOpen()){ fsz=(uint32_t)tf.fileSize(); tf.close(); }
      } else {
        File tf = SD.open(bins[i], FILE_READ);
        if(tf){ fsz=(uint32_t)tf.size(); tf.close(); }
      }
      lista += bins[i]; lista += "\n";
      tamS  += String(fsz); tamS += "\n";
    }
  }
  sdFat.end();
  Preferences pp; pp.begin("sdmode", false);
  pp.putInt("fase", 2); pp.putString("lista", lista); pp.putString("tam", tamS); pp.putString("msg", msg);
  pp.end();
  Serial.printf("SDF1: guardado (msg='%s'), reiniciando a fase 2\n", msg.c_str()); Serial.flush();
  delay(300);
  ESP.restart();
}

// FASE 3: se ejecuta al arrancar SIN usar la pantalla (conserva la imagen "Instalando").
// Si todo va bien reinicia con el firmware nuevo; si falla guarda el error y reinicia (fase 4).
void sdFase3Instalar(){
  Preferences pp; pp.begin("sdmode", true);
  String path = pp.getString("ruta", "");
  pp.end();
  Serial.printf("SDF3: instalar '%s'\n", path.c_str()); Serial.flush();
  setCpuFrequencyMhz(240);
  String errTxt = "";

  do {
    if(path.length() < 2){ errTxt = "Sin ruta"; break; }
    sdIniciada = false;
    if(!iniciarSD()){ errTxt = "No monta la SD"; break; }

    File f; FsFile ff; size_t sz = 0; bool useFat = usandoSdFat;
    if(useFat){
      ff = sdFat.open(path.c_str(), O_RDONLY);
      if(!ff.isOpen()){ String p2=path; if(p2.startsWith("/")) p2=p2.substring(1); ff = sdFat.open(p2.c_str(), O_RDONLY); }
      if(!ff.isOpen()){ errTxt = "No abre el archivo"; break; }
      sz = ff.fileSize();
    } else {
      f = SD.open(path, FILE_READ);
      if(!f){ String p2=path; if(p2.startsWith("/")) p2=p2.substring(1); f = SD.open(p2, FILE_READ); }
      if(!f){ errTxt = "No abre el archivo"; break; }
      sz = f.size();
    }
    if(sz < 100000){ if(f) f.close(); if(ff.isOpen()) ff.close(); errTxt = "Archivo muy pequeno"; break; }
    Serial.printf("SDF3: %u bytes\n", (unsigned)sz); Serial.flush();

    // Fix para bins grandes + OTA dual: usa UNKNOWN y comprueba particiones
    if(!Update.begin(UPDATE_SIZE_UNKNOWN)){
      if(f) f.close(); if(ff.isOpen()) ff.close();
      int e = Update.getError();
      if(e==5) errTxt = "Particion 3MB pequena! Usa 2x7MB OTA";
      else if(e==10) errTxt = "NO_PARTITION: falta ota_1! Usa partitions 2x7MB OTA";
      else errTxt = String("Update.begin err ") + String(e);
      break;
    }
    uint8_t* buf = (uint8_t*)malloc(OTA_BUFFER_BYTES);
    if(!buf){ Update.abort(); if(f) f.close(); if(ff.isOpen()) ff.close(); errTxt = "Sin memoria"; break; }

    size_t written = 0; int lastPct = -1;
    while(true){
      size_t toRead = 0;
      if(useFat){ if(!ff.isOpen() || ff.available()==0) break; toRead = ff.read(buf, OTA_BUFFER_BYTES); }
      else      { if(!f || !f.available()) break;               toRead = f.read(buf, OTA_BUFFER_BYTES);  }
      if(toRead == 0) break;
      size_t w = Update.write(buf, toRead);
      if(w != toRead){ Serial.println("SDF3: Update.write fallo"); break; }
      written += w;
      int pct = (int)(written*100 / sz);
      if(pct != lastPct && pct % 10 == 0){
        Serial.printf("SDF3 progreso %d%%  %u/%u KB\n", pct, (unsigned)(written/1024), (unsigned)(sz/1024)); Serial.flush();
        lastPct = pct;
      }
      yield();
    }
    free(buf);
    if(f) f.close();
    if(ff.isOpen()) ff.close();
    Serial.printf("SDF3: copia terminada written=%u sz=%u\n", (unsigned)written, (unsigned)sz); Serial.flush();

    if(written == sz && Update.end(true)){
      Serial.println("SDF3: OK, reiniciando con el firmware nuevo"); Serial.flush();
      delay(500);
      ESP.restart();
    }
    if(written != sz) Update.abort();
        if(Update.getError()==9){
      errTxt = "BIN factory, usa USB. Solo OTA vale por SD";
    } else {
      errTxt = String("Fallo Update err ") + String((int)Update.getError());
    }
  } while(false);

  Serial.printf("SDF3: FALLO '%s'\n", errTxt.c_str()); Serial.flush();
  sdFat.end();
  Preferences p2; p2.begin("sdmode", false); p2.putInt("fase", 4); p2.putString("msg", errTxt); p2.end();
  delay(300);
  ESP.restart();
}

// Pinta la pantalla "Instalando" (con el tiempo estimado) y reinicia a la fase 3 (la imagen se conserva).
// Mientras se copia el archivo la pantalla no puede actualizarse (comparte bus con la SD), por eso se avisa del tiempo.
void sdIniciarInstalacion(const String& path, uint32_t sizeBytes){
  // Estimacion: ~8 s de arranque y verificacion + copia a unos 160 KB/s; se redondea hacia arriba a multiplos de 5 s
  int seg = 8 + (int)(sizeBytes / (160UL * 1024UL));
  seg = ((seg + 4) / 5) * 5;
  char estim[64]; snprintf(estim, sizeof(estim), "Tardara unos %d s / About %d s", seg, seg);
  display.fillScreen(BLANCO);
  dibujarLogoEspera(10);
  char tit[64]; snprintf(tit, sizeof(tit), "%s", path.c_str());
  if(strlen(tit) > 28){ String s2=String(tit); s2=s2.substring(s2.length()-28); snprintf(tit, sizeof(tit), "%s", s2.c_str()); }
  txtCentrado("Instalando desde SD", 400, 180, 3, true);
  txtCentrado(tit, 400, 220, 2, false);
  txtCentrado("No apagues / Do not power off", 400, 265, 2, false);
  txtCentrado(estim, 400, 310, 2, true);
  txtCentrado("La pantalla no cambiara hasta terminar", 400, 350, 2, false);
  txtCentrado("Se reiniciara solo / Will reboot", 400, 390, 2, false);
  refrescar();
  Serial.printf("SDI: pantalla Instalando pintada (estimado %d s), reiniciando a fase 3\n", seg); Serial.flush();
  Preferences pp; pp.begin("sdmode", false); pp.putInt("fase", 3); pp.putString("ruta", path); pp.end();
  delay(500);
  ESP.restart();
}

// Explorador de firmwares en SD con seleccion tactil
void explorarSDFase2(){
  int l=idioma(); (void)l;
  sdFaseGuardar(0);   // evita bucles de arranque si algo falla
  Preferences pp; pp.begin("sdmode", true);
  String lista = pp.getString("lista", "");
  String tamS  = pp.getString("tam", "");
  String msg   = pp.getString("msg", "");
  pp.end();
  std::vector<String> bins; std::vector<uint32_t> tam;
  { int i0=0; while(true){ int i1=lista.indexOf('\n', i0); if(i1<0) break; bins.push_back(lista.substring(i0, i1)); i0=i1+1; } }
  { int i0=0; while(true){ int i1=tamS.indexOf('\n', i0);  if(i1<0) break; tam.push_back((uint32_t)tamS.substring(i0, i1).toInt()); i0=i1+1; } }
  while(tam.size() < bins.size()) tam.push_back(0);
  Serial.printf("SDF2: %d bins cargados, msg='%s'\n", (int)bins.size(), msg.c_str()); Serial.flush();
  if(msg == "nosd"){
    pantallaAviso("No hay SD / No SD card","Inserta tarjeta");
    delay(2500);
    return;
  }

  if(bins.empty()){
    pantallaAviso("No hay .bin en SD","No .bin on SD");
    delay(2500);
    setCpuFrequencyMhz(80);
    return;
  }

  int pagina=0;
  const int porPagina=5;
  int totalPag = (bins.size()+porPagina-1)/porPagina;
  int sel=-1;
  while(true){
    display.fillScreen(BLANCO);
    txtSimple("Firmwares SD / SD Firmwares", 20, 10, 3, true);
    char pg[32]; snprintf(pg,sizeof(pg),"%d/%d", pagina+1, totalPag);
    txtDerecha(pg, 780, 12, 2, false);
    // lista
    int y0=50;
    for(int i=0;i<porPagina;i++){
      int idx = pagina*porPagina + i;
      if(idx >= (int)bins.size()) break;
      int y = y0 + i*72;
      int x=20, w=760, h=62;
      // caja
      display.drawRect(x,y,w,h,NEGRO);
      display.drawRect(x+1,y+1,w-2,h-2,NEGRO);
      // nombre corto
      String full = bins[idx];
      String nombre = full;
      int slash = nombre.lastIndexOf('/');
      if(slash>=0) nombre = nombre.substring(slash+1);
      // recorta si muy largo
      while(anchoTxt(nombre.c_str(),2) > 700 && nombre.length()>10){
        nombre = nombre.substring(0, nombre.length()-1);
      }
      txtSimple(nombre.c_str(), 30, y+8, 2, true);
      // tamano
      size_t fsz = tam[idx];
      if(fsz>0){
        char tb[64]; snprintf(tb,sizeof(tb),"%u KB  %s", (unsigned)(fsz/1024), full.c_str());
        txtSimple(tb, 30, y+34, 2, false);
      }
    }
    // botones navegacion
    if(totalPag>1){
      if(pagina>0){ display.fillRect(20, y0+porPagina*72+10, 180, 40, NEGRO); txtCentrado("< ANTERIOR",110, y0+porPagina*72+18, 2, true, BLANCO); }
      if(pagina<totalPag-1){ display.fillRect(600, y0+porPagina*72+10, 180, 40, NEGRO); txtCentrado("SIGUIENTE >",690, y0+porPagina*72+18, 2, true, BLANCO); }
      display.drawRect(220, y0+porPagina*72+10, 360, 40, NEGRO); txtCentrado("CANCELAR / CANCEL",400, y0+porPagina*72+18, 2, true, NEGRO);
    } else {
      display.drawRect(220, y0+porPagina*72+10, 360, 40, NEGRO); txtCentrado("CANCELAR / CANCEL",400, y0+porPagina*72+18, 2, true, NEGRO);
    }
    Serial.printf("DBG 13: dibujando lista pagina %d\n", pagina+1); Serial.flush();
    refrescar();
    Serial.println("DBG 14: lista pintada, esperando toque"); Serial.flush();
    // espera toque
    vaciarToques();
    unsigned long t0=millis();
    bool salir=false;
    while(millis()-t0 < 30000){
      int tx,ty; int g=leerGesto(tx,ty);
      if(g==1){
        // cancelar
        if(ty >= y0+porPagina*72+10 && ty <= y0+porPagina*72+50){
          if(tx>=220 && tx<=580){ sel=-1; salir=true; break; }
          if(totalPag>1){
            if(tx>=20 && tx<=200 && pagina>0){ pagina--; break; }
            if(tx>=600 && tx<=780 && pagina<totalPag-1){ pagina++; break; }
          }
        }
        // seleccion de fila
        for(int i=0;i<porPagina;i++){
          int idx = pagina*porPagina + i;
          if(idx >= (int)bins.size()) break;
          int y = y0 + i*72;
          if(ty>=y && ty<=y+62 && tx>=20 && tx<=780){
            sel=idx;
            salir=true;
            break;
          }
        }
        if(salir) break;
      } else if(g==2){ // swipe izq -> siguiente
        if(pagina<totalPag-1){ pagina++; break; }
      } else if(g==3){ // swipe der -> anterior
        if(pagina>0){ pagina--; break; }
      }
      delay(30);
    }
    if(sel>=0) break;
    if(salir && sel==-1){ // cancelado
      setCpuFrequencyMhz(80);
      return;
    }
    // si timeout, sigue
  }

  // Confirmacion
  String elegido = bins[sel];
  String nombreCorto = elegido; int sl = nombreCorto.lastIndexOf('/'); if(sl>=0) nombreCorto = nombreCorto.substring(sl+1);
  display.fillScreen(BLANCO);
  char b1[64]; snprintf(b1,sizeof(b1),"%s ?", nombreCorto.c_str());
  txtCentrado("Instalar firmware?",400,100,3,true);
  txtCentrado(b1,400,150,2,true);
  txtCentrado(elegido.c_str(),400,185,2,false);
  dibujarAvisoSustituye(235);
  display.fillRect(40,300,350,100,NEGRO);
  display.drawRect(410,300,350,100,NEGRO); display.drawRect(411,301,348,98,NEGRO);
  txtCentrado("INSTALAR",215,338,3,true,BLANCO);
  txtCentrado("CANCELAR",585,338,3,true,NEGRO);
  txtCentrado("Se reiniciara solo / Will reboot",400,430,2,false);
  refrescar();
  vaciarToques();
  unsigned long t0=millis(); int decision=0;
  while(millis()-t0<30000 && !decision){
    int tx,ty; int g=leerGesto(tx,ty);
    if(g==1 && ty>=290 && ty<=410){ if(tx>=40 && tx<390) decision=1; else if(tx>=410 && tx<=760) decision=2; }
    delay(30);
  }
  vaciarToques();
  Serial.printf("DBG 15: decision=%d archivo=%s\n", decision, elegido.c_str()); Serial.flush();
  if(decision==1){
    sdIniciarInstalacion(elegido, tam[sel]);   // reinicia: no vuelve
  }
  setCpuFrequencyMhz(80);
}

// Abre la aplicacion del otro hueco OTA (p.ej. CrossPoint): la marca como arranque y reinicia
void accionAbrirOtraApp(){
  int l=idioma();
  const esp_partition_t* p = esp_ota_get_next_update_partition(NULL);
  esp_app_desc_t d;
  Serial.printf("OTRA APP: otro hueco = %s @0x%x\n", p ? p->label : "NULL", p ? (unsigned)p->address : 0u); Serial.flush();
  if(!p || !leerDescApp(p, &d)){
    Serial.println("OTRA APP: el otro hueco no tiene una imagen valida"); Serial.flush();
    pantallaAviso(T_CP_NOAPP[l], T_CP_INSTALA[l]);
    delay(3000);
    return;
  }
  const esp_app_desc_t* yo = esp_app_get_description();
  if(yo && strcmp(d.project_name, yo->project_name)==0 && strcmp(d.version, yo->version)==0 &&
     strcmp(d.date, yo->date)==0 && strcmp(d.time, yo->time)==0){
    Serial.println("OTRA APP: el otro hueco contiene este mismo programa"); Serial.flush();
    pantallaAviso(T_CP_MISMA[l], "");
    delay(3000);
    return;
  }
  char sub[56]; snprintf(sub,sizeof(sub),"%.11s %.5s", d.date, d.time);
  Serial.printf("OTRA APP: abriendo '%s' v%s en %s\n", d.project_name, d.version, p->label); Serial.flush();
  pantallaAviso(T_CP_ABRIENDO[l], sub);
  esp_err_t e = esp_ota_set_boot_partition(p);
  if(e != ESP_OK){
    Serial.printf("OTRA APP: esp_ota_set_boot_partition error %d (%s)\n", (int)e, esp_err_to_name(e)); Serial.flush();
    pantallaAviso("Error", esp_err_to_name(e));
    delay(3000);
    return;
  }
  delay(800);
  ESP.restart();
}

// Boton "Actualizar desde SD" del menu: marca la fase 1 y reinicia
void accionActualizarDesdeSD(){
  Serial.println("accionActualizarDesdeSD -> fase 1 (reinicio)"); Serial.flush();
  pantallaAviso("Conectando SD... / Connecting SD...","SD...");
  sdFaseGuardar(1);
  delay(300);
  ESP.restart();
}

// FASE 4: mostrar el error que dejo la fase 3
void sdMostrarErrorFase4(){
  Preferences pp; pp.begin("sdmode", false);
  String msg = pp.getString("msg", "?");
  pp.putInt("fase", 0);
  pp.end();
  display.fillScreen(BLANCO);
  txtCentrado("Fallo SD Update", 400, 200, 4, true);
  txtCentrado(msg.c_str(), 400, 260, 2, false);
  refrescar();
  delay(4000);
}

// ================= RECUPERAR NOTAS DESDE LA COPIA DE LA SD (por fases, como "Actualizar desde SD") =================
//   fase 5: (arranque) leer /AstroWeather/notas.txt -> guardar la lista en NVS -> reiniciar
//   fase 6: (arranque normal) pantalla con las notas a recuperar (todas o solo las marcadas); si se acepta -> fase 7
//   fase 7: (arranque) volver a leer el archivo e importar las marcadas -> reiniciar
//   fase 8: (arranque normal) mostrar el resultado
struct CandNota { uint16_t anio; uint8_t mes,dia,hora,min,origen,pad; char txt[48]; };      // lo justo para mostrar la lista
static char sdNotasBuf[12288];

static const char* const T_REC_CUENTA[6]  = {"Notas a recuperar: %d","Notes to restore: %d","Notas a recuperar: %d","Notes a recuperer : %d","Note da recuperare: %d","Wiederherzustellen: %d"};
static const char* const T_REC_SD[6]      = {"En la SD: %d | Ya existen: %d | Caducadas: %d","On SD: %d | Already here: %d | Expired: %d","No SD: %d | Ja existem: %d | Expiradas: %d","Sur SD : %d | Deja la : %d | Perimees : %d","Su SD: %d | Gia presenti: %d | Scadute: %d","Auf SD: %d | Schon da: %d | Abgelaufen: %d"};
static const char* const T_REC_DUP[6]     = {"[ya existe]","[exists]","[ja existe]","[existe]","[esiste]","[vorhanden]"};
static const char* const T_REC_CAD[6]     = {"[caducada]","[expired]","[expirada]","[perimee]","[scaduta]","[abgelaufen]"};
static const char* const T_REC_TODAS[6]   = {"Todas","All","Todas","Toutes","Tutte","Alle"};
static const char* const T_REC_NINGUNA[6] = {"Ninguna","None","Nenhuma","Aucune","Nessuna","Keine"};
static const char* const T_REC_NOSD[6]    = {"No se encuentra la SD","SD card not found","SD nao encontrado","Carte SD introuvable","SD non trovata","SD-Karte nicht gefunden"};
static const char* const T_REC_NOFILE[6]  = {"No hay copia de notas en la SD","No notes backup on the SD","Nao ha copia de notas no SD","Aucune sauvegarde de notes","Nessun backup delle note","Keine Notiz-Sicherung"};
static const char* const T_REC_HACIENDO[6]={"Recuperando notas...","Restoring notes...","Recuperando notas...","Restauration des notes...","Ripristino note...","Notizen werden geladen..."};
static const char* const T_REC_HECHO[6]   = {"Notas recuperadas: %d","Notes restored: %d","Notas recuperadas: %d","Notes restaurees : %d","Note recuperate: %d","Wiederhergestellt: %d"};
static const char* const T_REC_HECHO2[6]  = {"Ya existian: %d   Sin hueco: %d","Already there: %d   No room: %d","Ja existiam: %d   Sem espaco: %d","Deja la : %d   Plein : %d","Gia presenti: %d   Pieno: %d","Schon da: %d   Voll: %d"};

// Lee /AstroWeather/notas.txt en sdNotasBuf. Devuelve los bytes leidos, -1 = no hay SD, -2 = no hay archivo
static int sdLeerCopiaNotas(){
  if(!iniciarSD()) return -1;
  int n=-2;
  if(usandoSdFat){
    FsFile f=sdFat.open("/AstroWeather/notas.txt",O_RDONLY);
    if(f.isOpen()){ n=f.read(sdNotasBuf,sizeof(sdNotasBuf)-1); f.close(); if(n<0) n=-2; }
  } else {
    File f=SD.open("/AstroWeather/notas.txt",FILE_READ);
    if(f){ n=f.read((uint8_t*)sdNotasBuf,sizeof(sdNotasBuf)-1); f.close(); }
  }
  if(n>=0) sdNotasBuf[n]=0;
  return n;
}
static char* sdSiguienteLinea(char* &cursor){                // siguiente linea del buffer (terminada en 0) o NULL
  if(!cursor || !*cursor) return NULL;
  char* ini=cursor; char* fin=strchr(cursor,'\n');
  if(fin){ *fin=0; cursor=fin+1; } else cursor=ini+strlen(ini);
  size_t l=strlen(ini); while(l>0 && ini[l-1]=='\r') ini[--l]=0;
  return ini;
}
// Interpreta una linea de la copia: fecha;hora;origen;avisos;mascara;mascara_sin_sonido;texto
static bool notaDeLinea(char* ln,int &a,int &m,int &d,int &h,int &mi,int &org,uint32_t &av,uint32_t &sl,char* &tx){
  if(ln[0]=='#' || ln[0]==0) return false;
  char* f[7]; int n=0; char* q=ln; f[n++]=q;
  while(*q && n<7){ if(*q==';'){ *q=0; f[n++]=q+1; } q++; }
  if(n<7) return false;
  if(sscanf(f[0],"%d-%d-%d",&a,&m,&d)!=3) return false;
  if(sscanf(f[1],"%d:%d",&h,&mi)!=2) return false;
  if(a<2000 || a>2100 || m<1 || m>12 || d<1 || d>31 || h<0 || h>23 || mi<0 || mi>59) return false;
  org=(f[2][0]=='V')?1:0; av=(uint32_t)strtoul(f[4],NULL,10); sl=(uint32_t)strtoul(f[5],NULL,10);
  av&=0x3FFFFFUL; sl&=av;                                     // solo los 22 bits validos
  tx=f[6]; m-=1;
  return true;
}
static void cortarUtf8(char* dst,size_t cap,const char* src){    // copia sin partir un caracter UTF-8
  size_t n=strlen(src);
  if(n>cap-1){ n=cap-1; while(n>0 && ((uint8_t)src[n]&0xC0)==0x80) n--; }
  memcpy(dst,src,n); dst[n]=0;
}
static void sdNotasZonaHoraria(){ setenv("TZ","CET-1CEST,M3.5.0,M10.5.0/3",1); tzset(); }

// FASE 5: leer la copia y guardar la lista de candidatas en NVS
void sdFaseNotas1(){
  Serial.println("SDN1: leyendo la copia de notas sin tocar la pantalla"); Serial.flush();
  sdIniciada=false;
  int r=sdLeerCopiaNotas();
  static CandNota cl[NOTAS_MAX]; int nc=0; const char* msg="";
  if(r==-1) msg="nosd"; else if(r==-2) msg="nofile";
  else {
    char* cur=sdNotasBuf; char* ln;
    while((ln=sdSiguienteLinea(cur))!=NULL && nc<NOTAS_MAX){
      int a,m,d,h,mi,org; uint32_t av,sl; char* tx;
      if(!notaDeLinea(ln,a,m,d,h,mi,org,av,sl,tx)) continue;
      CandNota& c=cl[nc]; memset(&c,0,sizeof(c));
      c.anio=a; c.mes=m; c.dia=d; c.hora=h; c.min=mi; c.origen=org; cortarUtf8(c.txt,sizeof(c.txt),tx);
      nc++;
    }
    if(nc==0) msg="nofile";
  }
  sdFat.end();
  Preferences pp; pp.begin("sdmode",false);
  pp.putInt("fase",6); pp.putString("msg",msg); pp.putInt("ncand",nc);
  if(nc>0) pp.putBytes("cand",cl,nc*sizeof(CandNota));
  pp.end();
  Serial.printf("SDN1: %d candidatas (msg='%s'), reiniciando a fase 6\n",nc,msg); Serial.flush();
  delay(300);
  ESP.restart();
}

// ---- FASE 6: pantalla de recuperacion ----
static CandNota recCand[NOTAS_MAX]; static uint8_t recEst[NOTAS_MAX];   // estado: 0 recuperable, 1 ya existe, 2 caducada
static int recN=0, recScroll=0; static uint64_t recMarca=0;
static const int REC_FILAS=5, REC_FILA_H=42, REC_LY=134;
static int recContar(){ int c=0; for(int i=0;i<recN;i++) if(recMarca&(1ULL<<i)) c++; return c; }
static void fechaCorta(int m,int d,char* out){                 // dd/mm, mm/dd o mm-dd segun el formato elegido
  if(cfg.fmt==1) snprintf(out,12,"%02d/%02d",m+1,d); else if(cfg.fmt==2) snprintf(out,12,"%02d-%02d",m+1,d); else snprintf(out,12,"%02d/%02d",d,m+1);
}
static void recDibujar(int peso){
  int l=idioma(); char b[160];
  display.fillScreen(BLANCO);
  txtCentrado(T_RECUP_ETQ[l],400,12,3,true); display.drawFastHLine(20,52,760,NEGRO);
  int nSel=recContar(), nDup=0, nCad=0;
  for(int i=0;i<recN;i++){ if(recEst[i]==1) nDup++; else if(recEst[i]==2) nCad++; }
  snprintf(b,sizeof(b),T_REC_CUENTA[l],nSel); txtCentrado(b,400,62,3,true);
  snprintf(b,sizeof(b),T_REC_SD[l],recN,nDup,nCad); txtCentrado(b,400,100,2,false);
  if(recScroll>recN-REC_FILAS){ recScroll=recN-REC_FILAS; }
  if(recScroll<0){ recScroll=0; }
  display.drawRect(20,REC_LY-2,760,REC_FILAS*REC_FILA_H+4,NEGRO);
  int xr=(recN>REC_FILAS)?716:772;
  for(int r=0;r<REC_FILAS && recScroll+r<recN;r++){
    int i=recScroll+r; int y=REC_LY+r*REC_FILA_H;
    if(r>0) display.drawFastHLine(20,y,(recN>REC_FILAS)?704:760,NEGRO);
    if(recEst[i]==0){
      display.drawRect(30,y+7,28,28,NEGRO); display.drawRect(31,y+8,26,26,NEGRO);
      if(recMarca&(1ULL<<i)){ for(int k=-1;k<=1;k++){ display.drawLine(34+k,y+11,53+k,y+30,NEGRO); display.drawLine(53+k,y+11,34+k,y+30,NEGRO); } }
    }
    char mk[16]; mk[0]=0; if(recEst[i]==1) strlcpy(mk,T_REC_DUP[l],sizeof(mk)); else if(recEst[i]==2) strlcpy(mk,T_REC_CAD[l],sizeof(mk));
    int wm=mk[0]?(int)strlen(mk)*12+12:0;
    char fc[12]; fechaCorta(recCand[i].mes,recCand[i].dia,fc);
    char lin[120]; snprintf(lin,sizeof(lin),"%s %02d:%02d %s",fc,recCand[i].hora,recCand[i].min,recCand[i].txt);
    int maxc=(xr-72-wm)/12; if(maxc<8) maxc=8;
    char rc[140]; recortarTxt(lin,rc,sizeof(rc),maxc);
    txt(rc,72,y+13,2,false,NEGRO);
    if(mk[0]) txtDerecha(mk,xr,y+13,2,false,NEGRO);
  }
  if(recN>REC_FILAS){
    display.drawFastVLine(724,REC_LY-2,REC_FILAS*REC_FILA_H+4,NEGRO);
    display.drawFastHLine(724,REC_LY+REC_FILAS*REC_FILA_H/2,56,NEGRO);
    display.fillTriangle(752,REC_LY+30,738,REC_LY+60,766,REC_LY+60,NEGRO);
    display.fillTriangle(752,REC_LY+180,738,REC_LY+150,766,REC_LY+150,NEGRO);
  }
  calBoton(20,356,373,44,T_REC_TODAS[l],2); calBoton(407,356,373,44,T_REC_NINGUNA[l],2);
  calBoton(20,410,373,60,T_CANC[l],3); calBoton(407,410,373,60,T_ACEPT[l],3,nSel>0);
  refPeso=peso; refrescar();
}
static bool recUI(){                                          // true = aceptado
  recDibujar(0); vaciarToques();
  int tx,ty;
  while(calEsperarToque(tx,ty,120000)){
    bool redib=false;
    if(ty>=410){ if(tx<400) return false; if(recContar()>0) return true; continue; }
    if(ty>=356 && ty<400){
      if(tx<400){ recMarca=0; for(int i=0;i<recN;i++) if(recEst[i]==0) recMarca|=(1ULL<<i); } else recMarca=0;
      redib=true;
    } else if(ty>=REC_LY && ty<REC_LY+REC_FILAS*REC_FILA_H){
      if(recN>REC_FILAS && tx>=724){
        if(ty<REC_LY+105){ if(recScroll>0) recScroll--; } else if(recScroll<recN-REC_FILAS) recScroll++;
        redib=true;
      } else if(tx>=20 && tx<780){
        int i=recScroll+(ty-REC_LY)/REC_FILA_H;
        if(i<recN && recEst[i]==0){ recMarca^=(1ULL<<i); redib=true; }
      }
    }
    if(redib) recDibujar(1);
  }
  return false;
}
void recuperarNotasFase6(){
  sdFaseGuardar(0);                                           // evita bucles de arranque si algo falla
  int l=idioma();
  Preferences pp; pp.begin("sdmode",false);
  String msg=pp.getString("msg",""); int nc=pp.getInt("ncand",0);
  if(nc<0 || nc>NOTAS_MAX) nc=0;
  if(nc>0){ size_t got=pp.getBytes("cand",recCand,nc*sizeof(CandNota)); if(got!=(size_t)nc*sizeof(CandNota)) nc=0; }
  pp.remove("cand"); pp.remove("ncand"); pp.end();           // se libera el espacio temporal
  if(nc==0){ calMensaje((msg=="nosd")?T_REC_NOSD[l]:T_REC_NOFILE[l],"",3000); return; }
  recN=nc; recScroll=0; recMarca=0;
  bool horaOk=astroHoraOk(); long hoy=0;
  if(horaOk){ time_t ah=time(nullptr); struct tm t; localtime_r(&ah,&t); hoy=calOrdinal(t.tm_year+1900,t.tm_mon,t.tm_mday); }
  for(int i=0;i<recN;i++){
    recEst[i]=0;
    size_t lc=strlen(recCand[i].txt);
    for(int j=0;j<nNotas && recEst[i]==0;j++){
      if(notas[j].anio==recCand[i].anio && notas[j].mes==recCand[i].mes && notas[j].dia==recCand[i].dia && notas[j].hora==recCand[i].hora && notas[j].min==recCand[i].min){
        bool igual=(lc<sizeof(recCand[i].txt)-1) ? (strcmp(notas[j].txt,recCand[i].txt)==0) : (strncmp(notas[j].txt,recCand[i].txt,lc)==0);
        if(igual) recEst[i]=1;
      }
    }
    if(recEst[i]==0 && horaOk && hoy-calOrdinal(recCand[i].anio,recCand[i].mes,recCand[i].dia)>7) recEst[i]=2;     // mas de una semana: se borraria sola
    if(recEst[i]==0) recMarca|=(1ULL<<i);                                                                          // por defecto, todas las recuperables
  }
  if(!recUI()) return;                                         // cancelado: se sigue con el arranque normal
  calPantallaTexto(T_REC_HACIENDO[l],"");
  Preferences p2; p2.begin("sdmode",false); p2.putULong64("sel",recMarca); p2.putInt("fase",7); p2.end();
  delay(300);
  ESP.restart();
}
// FASE 7: volver a leer el archivo e importar las notas marcadas (sin usar la pantalla)
void sdFaseNotas3(){
  Serial.println("SDN3: importando notas sin tocar la pantalla"); Serial.flush();
  sdNotasZonaHoraria();
  Preferences pp; pp.begin("sdmode",false); uint64_t sel=pp.getULong64("sel",0); pp.remove("sel"); pp.end();
  sdIniciada=false;
  int r=sdLeerCopiaNotas();
  int add=0, dup=0, full=0; const char* msg="";
  if(r<0) msg=(r==-1)?"nosd":"nofile";
  else {
    notasCargar();
    bool horaOk=astroHoraOk(); long hoy=0;
    if(horaOk){ time_t ah=time(nullptr); struct tm t; localtime_r(&ah,&t); hoy=calOrdinal(t.tm_year+1900,t.tm_mon,t.tm_mday); }
    char* cur=sdNotasBuf; char* ln; int idx=0;
    while((ln=sdSiguienteLinea(cur))!=NULL){
      int a,m,d,h,mi,org; uint32_t av,sl; char* tx;
      if(!notaDeLinea(ln,a,m,d,h,mi,org,av,sl,tx)) continue;
      int i=idx++; if(i>=NOTAS_MAX) break;
      if(!(sel&(1ULL<<i))) continue;
      char tn[NOTA_TXT]; cortarUtf8(tn,sizeof(tn),tx);
      bool igual=false;
      for(int j=0;j<nNotas && !igual;j++)
        if(notas[j].anio==a && notas[j].mes==m && notas[j].dia==d && notas[j].hora==h && notas[j].min==mi && strcmp(notas[j].txt,tn)==0) igual=true;
      if(igual){ dup++; continue; }
      if(horaOk && hoy-calOrdinal(a,m,d)>7) continue;           // caducada
      if(notasInsertar(a,m,d,h,mi,av,sl,org,tn)) add++; else full++;
    }
    if(add>0) notasGuardar();
  }
  sdFat.end();
  Preferences p2; p2.begin("sdmode",false);
  p2.putInt("fase",8); p2.putString("msg",msg); p2.putInt("radd",add); p2.putInt("rdup",dup); p2.putInt("rfull",full);
  p2.end();
  Serial.printf("SDN3: anadidas=%d duplicadas=%d sin_hueco=%d (msg='%s')\n",add,dup,full,msg); Serial.flush();
  delay(300);
  ESP.restart();
}
// FASE 8: resultado
void recuperarNotasFase8(){
  int l=idioma(); char b1[80], b2[80];
  Preferences pp; pp.begin("sdmode",false);
  String msg=pp.getString("msg",""); int add=pp.getInt("radd",0), dup=pp.getInt("rdup",0), full=pp.getInt("rfull",0);
  pp.putInt("fase",0); pp.end();
  if(msg=="nosd"){ calMensaje(T_REC_NOSD[l],"",3000); return; }
  if(msg=="nofile"){ calMensaje(T_REC_NOFILE[l],"",3000); return; }
  snprintf(b1,sizeof(b1),T_REC_HECHO[l],add); snprintf(b2,sizeof(b2),T_REC_HECHO2[l],dup,full);
  calMensaje(b1,b2,3500);
}
// Boton "Recuperar notas" del menu: marca la fase 5 y reinicia
void accionRecuperarNotas(){
  Serial.println("accionRecuperarNotas -> fase 5 (reinicio)"); Serial.flush();
  pantallaAviso("Leyendo copia... / Reading backup...","SD...");
  sdFaseGuardar(5);
  delay(300);
  ESP.restart();
}

// ================= ACCIONES DEL MENU =================
static const char* const T_CONECTANDO
[6]  = {"Conectando WiFi...","Connecting WiFi...","Conectando WiFi...","Connexion WiFi...","Connessione WiFi...","Verbinde WLAN..."};
static const char* const T_DESCARGANDO[6] = {"Descargando datos...","Downloading data...","Baixando dados...","Telechargement...","Scaricando dati...","Lade Daten..."};
static const char* const T_ITEMS[6]       = {"Tiempo + Astro + ISS","Weather + Astro + ISS","Tempo + Astro + ISS","Meteo + Astro + ISS","Meteo + Astro + ISS","Wetter + Astro + ISS"};
static const char* const T_ACTUALIZANDO[6]= {"Actualizando datos...","Updating data...","Atualizando dados...","Mise a jour des donnees...","Aggiornamento dati...","Daten werden aktualisiert..."};
static const char* const T_ACTUALIZADO[6] = {"Actualizado!","Updated!","Atualizado!","Mis a jour!","Aggiornato!","Aktualisiert!"};
static const char* const T_ERROR[6]       = {"Error WiFi/datos","WiFi/data error","Erro WiFi/dados","Erreur WiFi/donnees","Errore WiFi/dati","WLAN/Datenfehler"};
static const char* const T_ERRFALLO[6]    = {"Error en:","Error in:","Erro em:","Erreur:","Errore in:","Fehler bei:"};
static const char* const T_SINWIFI[6]     = {"Sin WiFi","No WiFi","Sem WiFi","Pas de WiFi","Nessun WiFi","Kein WLAN"};
static const char* const T_BUSCANDO[6]    = {"Buscando actualizaciones...","Checking for updates...","Procurando atualizacoes...","Recherche de mises a jour...","Ricerca aggiornamenti...","Suche nach Updates..."};
static const char* const T_ULTIMA[6]      = {"Ya tienes la ultima version","You have the latest version","Voce tem a ultima versao","Version a jour","Versione aggiornata","Neueste Version vorhanden"};
static const char* const T_UPD_DISP[6]    = {"Update %s disponible","Update %s available","Update %s disponivel","Mise a jour %s dispo","Aggiornamento %s disponibile","Update %s verfuegbar"};
static const char* const T_BTN_ACT[6]     = {"ACTUALIZAR","UPDATE","ATUALIZAR","METTRE A JOUR","AGGIORNA","UPDATEN"};
static const char* const T_BTN_CANC[6]    = {"CANCELAR","CANCEL","CANCELAR","ANNULER","ANNULLA","ABBRECHEN"};
static const char* const T_REBOOT[6]      = {"Se reiniciara solo","Will reboot alone","Reiniciara sozinho","Redemarrage auto","Riavvio automatico","Neustart automatisch"};

void pantallaAviso(const char* l1,const char* l2){
  display.fillScreen(BLANCO);
  dibujarLogoEspera(20);
  int s=4; while(s>2 && anchoTxt(l1,s)>760) s--;
  txtCentrado(l1,400,220,s,true); if(l2 && l2[0]) txtCentrado(l2,400,280,2,false);
  refrescar();
}
void wifiOffSiProcede(){
  if(!hayActualizacion){ WiFi.disconnect(true,true); WiFi.mode(WIFI_OFF); esp_wifi_stop(); }
}
// Descarga TIEMPO + ASTRO + ISS con la misma conexion.
// Devuelve bits: 1=tiempo OK, 2=astro OK, 4=ISS OK; 0x80 = no hay WiFi.
int descargarTodo(bool avisos){
  int l=idioma(); int r=0;
  if(WiFi.status()!=WL_CONNECTED){
    if(avisos) pantallaAviso(T_CONECTANDO[l],"");
    if(!conectarWifi(cfg.ssid,cfg.pass)) return 0x80;
  }
  configTzTime("CET-1CEST,M3.5.0,M10.5.0/3", "pool.ntp.org", "time.google.com"); struct tm ti; getLocalTime(&ti, 800);
  if(avisos) pantallaAviso(T_DESCARGANDO[l],T_ITEMS[l]);
  if(obtenerTiempo()){ guardarTiempoRTC(); r|=1; }
  if(obtenerAstro()) r|=2;
  if(obtenerISS()) r|=4;
  if(r&6) guardarAstroRTC();
  if(r&1) checkVersionOTA();
  Serial.printf("descargarTodo: tiempo=%d astro=%d iss=%d\n", (r&1)?1:0, (r&2)?1:0, (r&4)?1:0);
  return r;
}
// Boton "Actualizar datos". No cambia de pantalla; el llamador decide.
void accionActualizarDatos(){
  int l=idioma(); setCpuFrequencyMhz(240);
  int r=descargarTodo(true);
  wifiOffSiProcede(); setCpuFrequencyMhz(80);
  if(r==7){ pantallaAviso(T_ACTUALIZADO[l],""); delay(1000); }
  else if(r==0x80){ pantallaAviso(T_ERROR[l],""); delay(1500); }
  else {
    char lst[64]; lst[0]=0;
    if(!(r&1)){ strlcat(lst,M_LBL[l][0],sizeof(lst)); }
    if(!(r&2)){ if(lst[0]) strlcat(lst,", ",sizeof(lst)); strlcat(lst,"Astro",sizeof(lst)); }
    if(!(r&4)){ if(lst[0]) strlcat(lst,", ",sizeof(lst)); strlcat(lst,"ISS",sizeof(lst)); }
    pantallaAviso(T_ERRFALLO[l],lst); delay(2500);
  }
  leerBateria(); leerSHT40();
}
// Boton "Configuracion": portal desde el movil. Si se guarda algo, el aparato se reinicia solo.
void accionConfiguracion(){
  modoConfiguracion(); cargarConfig();
  if(configCancelada) return;                // cancelado: no se descargan datos
  accionActualizarDatos();
}
// Pantalla "hay actualizacion" con dos botones tactiles: ACTUALIZAR (izquierda) / CANCELAR (derecha)
void pantallaUpdateBotones(String ver){
  int l=idioma(); char b1[64], b2[64];
  snprintf(b1,sizeof(b1),T_UPD_DISP[l],ver.c_str()); snprintf(b2,sizeof(b2),T_ACTUAL[l],VERSION_FIRMWARE,ver.c_str());
  display.fillScreen(BLANCO);
  int s=3; while(s>2 && anchoTxt(b1,s)>760) s--;
  txtCentrado(b1,400,110,s,true); txtCentrado(b2,400,165,2,false);
  dibujarAvisoSustituye(225);
  // Boton ACTUALIZAR negro con texto blanco visible
  display.fillRect(40,300,350,100,NEGRO);
  display.drawRect(40,300,350,100,NEGRO); display.drawRect(41,301,348,98,NEGRO);
  // Boton CANCELAR blanco con borde negro
  display.drawRect(410,300,350,100,NEGRO); display.drawRect(411,301,348,98,NEGRO);
  txtCentrado(T_BTN_ACT[l],215,338,3,true,BLANCO);
  txtCentrado(T_BTN_CANC[l],585,338,3,true,NEGRO);
  txtCentrado(T_REBOOT[l],400,430,2,false);
  refrescar();
}
// Boton "Buscar actualizaciones": consulta OTA ahora mismo (ignora el intervalo de 7 dias) - v13d FIX robusto
void accionBuscarOTA(){
  int l=idioma(); setCpuFrequencyMhz(240); WiFi.setSleep(false);
  pantallaAviso(T_CONECTANDO[l],"");
  Serial.printf("accionBuscarOTA WiFi status %d\n", WiFi.status());
  if(WiFi.status()!=WL_CONNECTED){
    bool ok = conectarWifi(cfg.ssid,cfg.pass);
    Serial.printf("conectarWifi result %d status %d\n", ok, WiFi.status());
    if(!ok){ pantallaAviso(T_ERROR[l],"WiFi"); delay(2000); setCpuFrequencyMhz(80); wifiOffSiProcede(); return; }
  }
  // NTP: hasta 10s
  configTzTime("CET-1CEST,M3.5.0,M10.5.0/3", "pool.ntp.org", "time.google.com", "time.nist.gov");
  struct tm ti; bool horaOk=false;
  for(int i=0;i<20;i++){
    if(getLocalTime(&ti, 500)){ horaOk=true; break; }
    Serial.printf("NTP intento %d...\n", i);
    delay(500);
  }
  Serial.printf("NTP horaOk=%d\n", horaOk);
  if(!horaOk){
    // sin hora no podemos comparar versiones, pero seguimos intentando mostrar error claro
    pantallaAviso("Sin hora / No time","NTP");
    delay(1000);
  }
  pantallaAviso(T_BUSCANDO[l],"");
  // Fuerza: borra version ignorada para probar
  prefs.begin("tiempo", false); prefs.remove("ota_ignore"); prefs.end();
  Serial.println("accionBuscarOTA: ota_ignore borrado para prueba");
  ultimoCheckOTA=0; 
  bool res = checkVersionOTA();
  bool consultaOk = (ultimoCheckOTA!=0);
  Serial.printf("accionBuscarOTA consultaOk=%d res=%d hayUpdate=%d ultimoCheck=%ld\n", consultaOk, res, hayActualizacion, (long)ultimoCheckOTA);
  if(!consultaOk){
    // fallo real de red o de hora
    if(!horaOk) pantallaAviso(T_ERROR[l],"NTP/Hora");
    else pantallaAviso(T_ERROR[l],"GitHub");
    delay(2500);
  }
  else if(!hayActualizacion){ pantallaAviso(T_ULTIMA[l],"v" VERSION_FIRMWARE); delay(2000); }
  else {
    pantallaUpdateBotones(versionRemotaDisponible);
    vaciarToques();
    unsigned long t0=millis(); int decision=0;
    while(millis()-t0<30000UL && !decision){
      int tx,ty; int g=leerGesto(tx,ty);
      if(g==1 && ty>=290 && ty<=410){ if(tx>=40 && tx<390) decision=1; else if(tx>=410 && tx<=760) decision=2; }
      delay(30); yield();
    }
    vaciarToques();
    if(decision==1){ String url=urlFirmwareRemoto; if(url.length()<10) url="https://estebangel-crypto.github.io/sticky-weather/firmware.bin"; realizarOTA(url); }
  }
  wifiOffSiProcede(); setCpuFrequencyMhz(80);
}

void setup(){
  pinMode(3, OUTPUT); pinMode(19, OUTPUT); digitalWrite(3, HIGH); digitalWrite(19, LOW);
  Serial.begin(115200);
  // CPU a 80MHz para ahorrar bateria, 240 solo para OTA
  setCpuFrequencyMhz(80);
  pinMode(PIN_BTN_DOWN, INPUT_PULLUP); pinMode(PIN_BTN_UP, INPUT_PULLUP); pinMode(PIN_BTN_AI, INPUT_PULLUP);
  stickyPowerLatch(); delay(200);
  pinMode(PIN_EPD_PWR, OUTPUT); digitalWrite(PIN_EPD_PWR, HIGH);
  pinMode(PIN_TOUCH_PWR, OUTPUT); digitalWrite(PIN_TOUCH_PWR, HIGH); delay(100);
  // I2C sensores en Wire1 (1/0)
  sensorWire.begin(PIN_SDA, PIN_SCL); sensorWire.setClock(100000);
  I2C_SENS = sensorWire;
  // Tactil en Wire (3/2)
  tactilInit();
  if(!display.begin()){ Serial.println(display.lastResult().message); dormir(5); }
  // --- "Actualizar desde SD" por fases (ver comentario en sdFaseLeer) ---
  int faseSD = sdFaseLeer();
  Serial.printf("SD fase al arrancar = %d\n", faseSD); Serial.flush();
  if(faseSD==1){ sdFaseGuardar(0); sdFase1(); }          // no vuelve (reinicia)
  if(faseSD==3){ sdFaseGuardar(0); sdFase3Instalar(); }  // no vuelve (reinicia)
  if(faseSD==5){ sdFaseGuardar(0); sdFaseNotas1(); }     // recuperar notas, fase 5: no vuelve (reinicia)
  if(faseSD==7){ sdFaseGuardar(0); sdFaseNotas3(); }     // recuperar notas, fase 7: no vuelve (reinicia)
  cargarConfig(); refCargar();
  setenv("TZ","CET-1CEST,M3.5.0,M10.5.0/3",1); tzset();   // el calendario necesita la hora local aunque no haya WiFi
  notasCargar(); notasPurgar(); notifCargar(); notifPurgar();
  sensorWire.begin(PIN_SDA, PIN_SCL); sensorWire.setClock(100000);
  delay(200);
  leerBateriaForzada();
  if(faseSD==2) explorarSDFase2();
  else if(faseSD==4) sdMostrarErrorFase4();
  else if(faseSD==6) recuperarNotasFase6();
  else if(faseSD==8) recuperarNotasFase8();
  bool abrirConfig=false, despBoton=false;
  if(esp_sleep_get_wakeup_cause()==ESP_SLEEP_WAKEUP_EXT1){
    uint64_t wakeMask = esp_sleep_get_ext1_wakeup_status();
    Serial.printf("Wake EXT1 mask=0x%llx UP=%d AI=%d DOWN=%d\n", wakeMask, digitalRead(PIN_BTN_UP), digitalRead(PIN_BTN_AI), digitalRead(PIN_BTN_DOWN));
    unsigned long t0=millis(); unsigned long dur=0;
    while(digitalRead(PIN_BTN_UP)==LOW && millis()-t0 < 2500){ delay(20); dur=millis()-t0; }
    Serial.printf("Duracion UP: %lu ms\n", dur);
    if(dur < 800){
      Serial.println("Corta -> dormir");
      time_t ahora=time(nullptr); uint64_t seg=INTERVALO_MIN*60ULL;
      if(ahora>1700000000 && proximaAct>ahora) seg=(uint64_t)(proximaAct-ahora);
      dormirSeg(seg);
    }
    despBoton=true;
    esperarSoltar(PIN_BTN_UP);
    rtc_gpio_hold_dis((gpio_num_t)PIN_BTN_UP);
  }
  if(faseSD==2 || faseSD==4 || faseSD==6 || faseSD==8) despBoton=true;   // volver al menu con los datos del RTC, sin descargar
  delay(200);
  if(!cfg.valida) abrirConfig=true;
  if(digitalRead(PIN_BTN_DOWN)==LOW) abrirConfig=true;
  if(abrirConfig){ modoConfiguracion(); if(!cfg.valida){ pantallaMensaje("Sin configurar",""); dormir(60);} }
  bool cicloTimer = (esp_sleep_get_wakeup_cause()==ESP_SLEEP_WAKEUP_TIMER);   // despertar automatico = silencioso
  if(cicloTimer && notasSucias && rtc_proxCopia>0){          // despertar nocturno para copiar las notas a la SD
    time_t ah=time(nullptr);
    if(ah>1700000000 && ah+45>=rtc_proxCopia){
      Serial.println("Copia nocturna de notas a la SD..."); Serial.flush();
      bool okCopia=sdCopiarNotas();
      notasCopiaResultado(okCopia);
      rtc_proxCopia=0;
      ah=time(nullptr); uint64_t segC=(proximaAct>ah) ? (uint64_t)(proximaAct-ah) : 30ULL;
      dormirSeg(segC);                                         // despues de usar la SD no se toca la pantalla
    }
  }
  bool soloAviso=false, avisoSinAceptar=false; int avisoAcc=-2;
  if(cicloTimer){ time_t ah=time(nullptr); if(ah>1700000000 && proximaAct>0 && ah+45<proximaAct) soloAviso=true; }   // despierta por un aviso, no por el refresco de datos
  if(soloAviso){
    avisoAcc=avisosAtender();
    time_t ah=time(nullptr); uint64_t segR=(proximaAct>ah) ? (uint64_t)(proximaAct-ah) : 60ULL;
    if(avisoAcc==-2 || avisoAcc==-1) dormirSeg(segR);          // nada que mostrar, o sin aceptar: la pantalla se deja como esta
    despBoton=true;                                             // aceptado: se vuelve a la pantalla anterior sin descargar datos
  }
  // Si despierta por boton ARRIBA (manual), NO descargar datos, solo mostrar lo que hay en RTC
  if(despBoton){
    Serial.println("Despertar manual por ARRIBA: sin descarga, solo RTC");
    otaSinRed = true;
    if(rtc_astroValido) restaurarAstroRTC();
    if(datosValidosRTC){
      codeAhora = rtc_codeAhora; tempAhora = rtc_tempAhora; sensacion = rtc_sensacion; humedad = rtc_humedad; viento = rtc_viento;
      for(int i=0;i<4;i++) dias[i]=rtc_dias[i];
      currExt=rtc_currExt;
      Serial.println("Datos restaurados desde RTC");
    }
    // No WiFi, no descarga
    leerBateria(); leerSHT40(); iconoLunaVisible = false; pantalla = P_MENU; detalleActual = -1;
    if((esp_sleep_get_wakeup_cause()==ESP_SLEEP_WAKEUP_EXT1 || soloAviso) && faseSD==0 && rtc_pant>=0 && rtc_pant<=(int)P_DIA){
      // se queda en la pantalla en la que estaba al dormirse (no vuelve al menu)
      pantalla=(Pant)rtc_pant; detalleActual=rtc_det; menuPagina=rtc_menuPag; prevPantalla=(Pant)rtc_prevPant;
      if(rtc_calA>2000){ calAnio=rtc_calA; calMes=rtc_calM; calSel=rtc_calS; } else calIrHoy();
      if(pantalla==P_DET_TIEMPO && (detalleActual<0 || detalleActual>3)){ pantalla=P_TIEMPO; detalleActual=-1; }
      if(pantalla==P_DIA) diaEntrar();
    }
    if(soloAviso && (avisoAcc==1 || avisoAcc==2)) avisoNavegar(avisoAcc);
    if(!(soloAviso && avisoAcc==0)) redibujar();               // tras aceptar un aviso se dibuja una sola vez, al final, con la lunita
  } else {
    otaSinRed = !cicloTimer;
    if(!cicloTimer) pantallaAviso(T_ACTUALIZANDO[idioma()], T_ITEMS[idioma()]);
    if(!conectarWifi(cfg.ssid,cfg.pass)){ pantallaAviso(T_SINWIFI[idioma()],""); dormir(5); }
    configTzTime("CET-1CEST,M3.5.0,M10.5.0/3", "pool.ntp.org", "time.google.com"); struct tm ti; for(int i=0;i<20 && !getLocalTime(&ti,500); i++){}
    if(rtc_astroValido) restaurarAstroRTC();
    bool tiempoOk = obtenerTiempo();
    bool astroOk = obtenerAstro();
    bool issOk = obtenerISS();
    if(tiempoOk) checkVersionOTA();
    otaSinRed = false;
    if(!hayActualizacion){
      Serial.println("WiFi OFF tras datos");
      WiFi.disconnect(true,true);
      WiFi.mode(WIFI_OFF);
      esp_wifi_stop();
      delay(200);
    }
    if(!tiempoOk && datosValidosRTC){ codeAhora = rtc_codeAhora; tempAhora = rtc_tempAhora; sensacion = rtc_sensacion; humedad = rtc_humedad; viento = rtc_viento; for(int i=0;i<4;i++) dias[i]=rtc_dias[i]; currExt=rtc_currExt; }
    else if(tiempoOk){ guardarTiempoRTC(); }
    if(astroOk || issOk) guardarAstroRTC();
    leerBateria(); leerSHT40(); iconoLunaVisible = false; pantalla = P_MENU; detalleActual = -1; redibujar();
  }
  if(hayActualizacion){ pantallaUpdateDisponible(versionRemotaDisponible); delay(10000); redibujar(); }
  vaciarToques();
  unsigned long tUltimaActividad = millis();
  const unsigned long TIEMPO_INACTIVIDAD_MS = 40000UL; // 40s sin tocar -> dormir

  if(despBoton){
    Serial.println("Despertar manual: 40s inactividad para dormir");
  }

  while(true){
    if((soloAviso && avisoAcc==0) || millis() - tUltimaActividad > TIEMPO_INACTIVIDAD_MS){
      Serial.println("40s sin actividad -> dormir");
      break;
    }
    { static unsigned long tAv=0;                              // cada 4 s se mira si ha llegado la hora de algun aviso
      if(millis()-tAv>4000UL){
        tAv=millis();
        int acc=notasHayAvisos() ? avisosAtender() : -2;          // sin avisos programados no se busca nada
        if(acc==-1){ avisoSinAceptar=true; break; }
        if(acc!=-2){ avisoNavegar(acc); redibujar(); vaciarToques(); tUltimaActividad=millis(); }
      }
    }
    // Botones V5 - mapeo corregido: ARRIBA=GPIO4 despierta, CENTRO=GPIO5 refresh, ABAJO=GPIO6 menu
    // ABAJO menu
    if(digitalRead(PIN_BTN_DOWN)==LOW){
      delay(40);
      if(digitalRead(PIN_BTN_DOWN)==LOW){
        unsigned long t0=millis();
        while(digitalRead(PIN_BTN_DOWN)==LOW && millis()-t0 < 1000){ delay(10); yield(); }
        while(digitalRead(PIN_BTN_DOWN)==LOW){ delay(10); yield(); }
        unsigned long dur=millis()-t0;
        if(dur>50 && dur<1000){
          Serial.printf("BTN ABAJO %lu ms -> MENU\n", dur);
          if(pantalla==P_MENU) pantalla=prevPantalla; else { prevPantalla=pantalla; pantalla=P_MENU; menuPagina=0; }
          if(pantalla==P_TIEMPO){ leerBateria(); leerSHT40(); }
          redibujar(); tUltimaActividad=millis();
        }
        delay(150);
      }
    }
    // ARRIBA (despertar) - en activo ignorado
    if(digitalRead(PIN_BTN_UP)==LOW){
      delay(40);
      if(digitalRead(PIN_BTN_UP)==LOW){
        unsigned long t0=millis();
        while(digitalRead(PIN_BTN_UP)==LOW && millis()-t0 < 1200){ delay(10); yield(); }
        while(digitalRead(PIN_BTN_UP)==LOW){ delay(10); yield(); }
        Serial.printf("BTN ARRIBA %lu ms (solo despierta)\n", millis()-t0);
        delay(150);
      }
    }
    // CENTRO - SOLO REFRESH, nunca actualizar datos
    if(digitalRead(PIN_BTN_AI)==LOW){
      delay(40);
      if(digitalRead(PIN_BTN_AI)==LOW){
        unsigned long t0=millis();
        while(digitalRead(PIN_BTN_AI)==LOW && millis()-t0 < 800){ delay(10); yield(); }
        unsigned long dur=millis()-t0;
        while(digitalRead(PIN_BTN_AI)==LOW){ delay(10); yield(); }
        if(dur>40){
          Serial.printf("BTN CENTRO %lu ms -> REFRESH\n", dur);
          display.fillScreen(BLANCO);
          redibujar();
          tUltimaActividad=millis();
        }
        delay(150);
      }
    }

    // Tactil
    int tx,ty; int g=leerGesto(tx,ty);
    if(g){
      Serial.printf("GESTO %d (%d,%d) pantalla=%d detalle=%d\n", g, tx, ty, (int)pantalla, detalleActual);
      Pant nueva = pantalla; int nuevoDet = detalleActual; bool forzar = false;
      bool zonaBoton = (tx>=660 && ty>=30 && ty<=90);   // recuadro Astro / Tiempo
      bool zonaMenu  = (tx<90 && ty<80);                // icono de menu
      switch(pantalla){
        case P_TIEMPO:
          if(g==1){
            if(zonaBoton) nueva=P_ASTRO;
            else if(zonaMenu) nueva=P_MENU;
            else if(ty>97 && ty<287 && tx<400){ nueva=P_DET_TIEMPO; nuevoDet=0; }
            else if(ty>305 && ty<475){ nueva=P_DET_TIEMPO; nuevoDet = (tx<273) ? 1 : (tx<526 ? 2 : 3); }
          }
          break;
        case P_DET_TIEMPO:
          if(g==1){ nueva=P_TIEMPO; nuevoDet=-1; }
          else if(g==2) nuevoDet=(detalleActual+1)%4;
          else if(g==3) nuevoDet=(detalleActual+3)%4;
          break;
        case P_MENU:
          if(g==2){ menuPagina = (menuPagina==0) ? 1 : 0; forzar=true; }                       // desliza a la izquierda: otra pagina
          else if(g==3){ if(menuPagina==1){ menuPagina=0; forzar=true; } else nueva=prevPantalla; }  // derecha: pagina 1 o salir
          else if(g==1){
            int b=menuBoton(tx,ty);
            if(b==0){ nueva=P_TIEMPO; nuevoDet=-1; }
            else if(b==1){ nueva=P_ASTRO; nuevoDet=-1; }
            else if(b==2){ accionActualizarDatos(); nueva=P_TIEMPO; nuevoDet=-1; forzar=true; }
            else if(b==3){ accionBuscarOTA(); forzar=true; }          // se queda en el menu
            else if(b==4){ accionActualizarDesdeSD(); forzar=true; }
            else if(b==5){ accionConfiguracion(); nueva=configCancelada ? P_MENU : P_TIEMPO; nuevoDet=-1; forzar=true; }
            else if(b==6){ accionAbrirOtraApp(); forzar=true; }
            else if(b==7){ calIrHoy(); notasPurgar(); nueva=P_CAL; nuevoDet=-1; }
            else if(b==8){ nueva=P_PITIDO; nuevoDet=-1; }
            else if(b==9){ nueva=P_MICTEST; nuevoDet=-1; }
            else if(b==10){ accionRecuperarNotas(); forzar=true; }
            else if(b==11){ notifPurgar(); notifPag=0; nueva=P_NOTIF; nuevoDet=-1; }
          }
          break;
        case P_ASTRO:
          if(g==1){
            if(zonaBoton) nueva=P_TIEMPO;
            else if(zonaMenu) nueva=P_MENU;
            else if(ty>=96 && ty<242) nueva=(tx<400)?P_SOL:P_LUNA;
            else if(ty>=242 && ty<350) nueva=P_ESTRELLAS;
            else if(ty>=350) nueva=P_SOL;
          }
          else if(g==2) nueva=P_SOL;            // siguiente
          else if(g==3) nueva=P_ESTRELLAS;      // anterior
          break;
        case P_CAL:
          if(g==2){ calCambiarMes(+1); forzar=true; }                       // izquierda: mes siguiente
          else if(g==3){ calCambiarMes(-1); forzar=true; }                  // derecha: mes anterior
          else if(g==1){
            if(zonaMenu) nueva=P_MENU;                                      // boton volver al menu
            else if(ty<60 && tx>=200 && tx<600){ calIrHoy(); forzar=true; } // toque en el mes: vuelve al actual
            else { int d=calDiaEn(tx,ty); if(d){ calSel=d; diaEntrar(); nueva=P_DIA; } } // pulsar un dia: abre su pantalla
          }
          break;
        case P_MICTEST:
          if(g==1){ bool rm=false; nueva=(Pant)micTestToque(tx,ty,rm); if(rm) forzar=true; }
          break;
        case P_NOTIF:
          if(g==1){ bool rn=false; nueva=(Pant)notifToque(tx,ty,rn); if(rn) forzar=true; }
          break;
        case P_PITIDO:
          if(g==1){ bool rp=false; nueva=(Pant)pitToque(tx,ty,rp); if(rp) forzar=true; }
          break;
        case P_DIA:
          if(g==1){ bool rd=false; nueva=(Pant)diaToque(tx,ty,rd); if(rd) forzar=true; }
          break;
        case P_SOL: case P_LUNA: case P_ESTRELLAS: {
          int idx = (int)pantalla - (int)P_ASTRO;
          if(g==1) nueva=P_ASTRO;
          else if(g==2) nueva=(Pant)((int)P_ASTRO + (idx+1)%4);
          else if(g==3) nueva=(Pant)((int)P_ASTRO + (idx+3)%4);
          break; }
      }
      if(nueva==P_MENU && pantalla!=P_MENU){ prevPantalla=pantalla; menuPagina=0; }
      if(nueva==P_TIEMPO && pantalla==P_MENU){ leerBateria(); leerSHT40(); }
      if(nueva!=pantalla || nuevoDet!=detalleActual || forzar){
        // Parcial dentro de una misma seccion; total al entrar o salir del menu y al cambiar de seccion
        int sa=refSeccion((int)pantalla), sn=refSeccion((int)nueva);
        if(nueva!=pantalla){ if(sa!=0 && sa==sn) refPeso=3; }
        else if(nuevoDet!=detalleActual){ if(sa==1) refPeso=3; }
        else if(forzar && (pantalla==P_CAL || pantalla==P_DIA)) refPeso=refPesoSig;
        refPesoSig=3;
        pantalla=nueva; detalleActual=nuevoDet; redibujar();
        refPeso=0;
      }
      vaciarToques();
      tUltimaActividad = millis();
    }
    delay(30); yield();
  }
  rtc_pant=(int)pantalla; rtc_det=detalleActual; rtc_menuPag=menuPagina; rtc_prevPant=(int)prevPantalla; rtc_calA=calAnio; rtc_calM=calMes; rtc_calS=calSel;
  if(!avisoSinAceptar){ iconoLunaVisible = true; redibujar(); }   // se queda en la pantalla actual (con la lunita); si hay un aviso sin aceptar, se deja el aviso en pantalla
  delay(600);
  if(soloAviso){ time_t ah=time(nullptr); dormirSeg((proximaAct>ah) ? (uint64_t)(proximaAct-ah) : 60ULL); }   // tras un aviso se respeta la hora del proximo refresco de datos
  else dormir(INTERVALO_MIN);
}
void loop(){}
