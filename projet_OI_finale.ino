#include <Arduino.h>
#include <Wire.h>

#include <Bounce2.h>
Bounce2::Button bouton;

#include <Chrono.h>
Chrono chronoJoystick;

#include <M5_Encoder.h>
M5_Encoder monEncodeur;

void setup()
{
    Serial.begin(115200);

    // Initialisation du bouton
    bouton.attach(2, INPUT_PULLUP);
    bouton.setPressedState(LOW);

    // Initialisation de la DEL
    pinMode(3, OUTPUT);
    digitalWrite(3, LOW);

    // Initialisation de la communication I2C
    Wire.begin();
    Wire.setClock(100000);

    // Activer les ports 4 et 5 du Pa.HUB
    Wire.beginTransmission(0x70);
    Wire.write((1 << 4) | (1 << 5));
    Wire.endTransmission();

    // Initialisation de l'encodeur
    monEncodeur.begin();
}

void loop()
{
    // Mise à jour du bouton
    bouton.update();

    if (bouton.pressed())
    {
        Serial.println("Bouton appuye");
        digitalWrite(3, HIGH);
    }

    if (bouton.released())
    {
        Serial.println("Bouton relache");
        digitalWrite(3, LOW);
    }

    // Mise à jour de l'encodeur
    monEncodeur.update();

    int changementEncodeur = monEncodeur.getEncoderChange();

    if (changementEncodeur != 0)
    {
        Serial.print("Encodeur : ");
        Serial.println(changementEncodeur);
    }

    // Lecture du joystick
    if (chronoJoystick.hasPassed(200))
    {
        chronoJoystick.restart();

        Wire.requestFrom(0x52, 3);

        if (Wire.available() >= 3)
        {
            int valeurX = Wire.read();
            int valeurY = Wire.read();
            int boutonJoystick = Wire.read();

            Serial.print("X : ");
            Serial.print(valeurX);

            Serial.print(" Y : ");
            Serial.print(valeurY);

            Serial.print(" Bouton joystick : ");
            Serial.println(boutonJoystick);
        }
        else
        {
            Serial.println("Joystick non detecte");
        }
    }
}