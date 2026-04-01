#include <Arduino.h>

#include <cstring>
#include <Adafruit_NeoPixel.h>
#include "utils.hpp"
#include "byte_buffer2.hpp"

#define MAX_LED_STRIPS 8

ByteBuffer txBuffer; // For sending
ByteBuffer rxBuffer; // For receiving

Adafruit_NeoPixel *ledstrips[MAX_LED_STRIPS];

void processPackets();
void flushSerial();
void send_error(uint8_t error);
void send_ready();

void setup()
{
  // Serial.begin(115200);
  Serial.begin(115200);
  for (uint8_t i = 0; i < MAX_LED_STRIPS; i++)
  {
    ledstrips[i] = nullptr;
  }
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
}

void loop()
{

  processPackets();
}

void processPackets()
{
  if (Serial.available() >= 4)
  {
    uint8_t header[4];
    Serial.readBytes(header, 4);

    uint16_t magic = (header[1] << 8) | header[0];
    uint16_t payloadSize = (header[3] << 8) | header[2];

    if (magic != MAGIC)
    {

      flushSerial();
      send_error(0);
      return;
    }

    uint8_t payloadHolder[2048];
    rxBuffer.clear();
    size_t read = Serial.readBytes(payloadHolder, payloadSize);
    if (read != payloadSize)
    {
      // digitalWrite(LED_BUILTIN, HIGH);
      send_error(5);
      return;
    }
    rxBuffer.write_bytes(payloadHolder, payloadSize);

    // rxBuffer.read_from_serial(Serial, payloadSize);
    if (Serial.available() != 0)
    {
      // flushSerial();

      send_error(3);
      return;
    }

    uint8_t packetId = rxBuffer.read_uint8();

    switch (packetId)
    {
    case PC_CTRL_TEST_CON:
    {

      uint16_t magicCat = rxBuffer.read_uint16();
      if (magicCat != 1)
      {
        // flushSerial();

        send_error(1);
        return;
      }
      break;
    }

    case PC_CTRL_UPDATE_LED_STRIPS:
    {
      for (uint8_t i = 0; i < MAX_LED_STRIPS; i++)
      {
        if (ledstrips[i] != nullptr)
        {
          delete ledstrips[i];
          ledstrips[i] = nullptr;
        }
      }

      uint8_t ledCount = rxBuffer.read_uint8();

      for (uint8_t i = 0; i < ledCount; i++)
      {
        uint8_t ledId = rxBuffer.read_uint8();
        uint8_t pin = rxBuffer.read_uint8();
        uint16_t ledCount = rxBuffer.read_uint16();

        ledstrips[ledId] = new Adafruit_NeoPixel(ledCount, pin, NEO_GRB + NEO_KHZ800);
        ledstrips[ledId]->begin();
      }

      break;
    }

    case PC_CTRL_UPDATE_COLOR:
    {
      uint8_t ledCount = rxBuffer.read_uint8();
      for (uint8_t i = 0; i < ledCount; i++)
      {
        uint8_t ledId = rxBuffer.read_uint8();

        // Check if LED strip exists
        if (ledstrips[ledId] != nullptr)
        {
          uint16_t colorCount = rxBuffer.read_uint16();

          for (uint8_t j = 0; j < colorCount; j++)
          {
            uint16_t pixelId = rxBuffer.read_uint16();

            RGBA color;
            uint8_t buffer[4];
            rxBuffer.read_bytes(buffer, 4);
            memcpy(&color, buffer, 4);

            ledstrips[ledId]->setPixelColor(pixelId, RGBA_TO_COLOR(color));
          }

          ledstrips[ledId]->show();
          
          /*if (flags & FLAG_CLEAR_STRIP)
          {
            ledstrips[ledId]->clear();
            // ledstrips[ledId]->ledObject->show();
          }
          if (flags & FLAG_FILL_COLOR)
          {
            // This means that this ledstrip being filled :3
            RGBA color;
            uint8_t buffer[4];
            rxBuffer.read_bytes(buffer, 4);
            memcpy(&color, buffer, 4);
            ledstrips[ledId]->fill(RGBA_TO_COLOR(color));
            ledstrips[ledId]->show();
          }
          if (flags & FLAG_PIXEL_COLOR)
          {
            uint16_t ledCount = rxBuffer.read_uint16();
            RGBA color;
            uint8_t buffer[4];
            for (uint16_t j = 0; j < ledCount; j++)
            {
              uint16_t pixelId = rxBuffer.read_uint16();
              rxBuffer.read_bytes(buffer, 4);
              memcpy(&color, buffer, 4);
              ledstrips[ledId]->setPixelColor(pixelId, RGBA_TO_COLOR(color));
            }
            ledstrips[ledId]->show();*/
        }
      }
      // continue;
    }

    break;
    }
    txBuffer.clear();
    send_ready();
    rxBuffer.clear();
  }
}

void flushSerial()
{
  while (Serial.available())
  {
    Serial.read();
  }
}

void send_ready()
{
  txBuffer.write_uint16(0xABCD);
  txBuffer.write_uint16(2);
  txBuffer.write_uint8(CTRL_PC_READY);
  txBuffer.write_uint8(1);
  Serial.write(txBuffer.data(), txBuffer.data_size());
  txBuffer.clear();
}

void send_error(uint8_t error)
{
  txBuffer.write_uint16(0xABCD);
  txBuffer.write_uint16(2);
  txBuffer.write_uint8(CTRL_PC_ERROR);
  txBuffer.write_uint8(error);
  Serial.write(txBuffer.data(), txBuffer.data_size());
  txBuffer.clear();
}