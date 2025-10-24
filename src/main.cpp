#include <Arduino.h>

// для вокви
//  #define btn1_pin 26
//  #define btn2_pin 33
//  #define btn3_pin 25
//  #define btn4_pin 32

// для реальной esp
#define btn1_pin 26
#define btn2_pin 25
#define btn3_pin 33
#define btn4_pin 32

#define photoresistor_pin 27
#define relay_module_pin 5

#define led_pin 15
int arr[4];

void setup()
{
  analogReadResolution(12); // установить разерешение 12бит. Зачем?

  arr[0] = 100;
  arr[1] = 100;
  arr[2] = 100;
  arr[3] = 100;
  Serial.begin(9600);
  // для вокви
  //  pinMode(btn1_pin, INPUT_PULLDOWN);
  //  pinMode(btn2_pin, INPUT_PULLDOWN);
  //  pinMode(btn3_pin, INPUT_PULLDOWN);
  //  pinMode(btn4_pin, INPUT_PULLDOWN);

  // для реальной esp
  pinMode(btn1_pin, INPUT);
  pinMode(btn2_pin, INPUT);
  pinMode(btn3_pin, INPUT);
  pinMode(btn4_pin, INPUT);
  pinMode(relay_module_pin, OUTPUT);
  // put your setup code here, to run once:
  pinMode(led_pin, OUTPUT);
  digitalWrite(led_pin, HIGH);
}

int timeToEnterCode = 5000;
int code = 1434;
int code1 = 1;
int code2 = 4;
int code3 = 3;
int code4 = 4;
int i = 0;

boolean check(int buttonState, int k)
{
  if (k == 0 && buttonState == code1)
  {
    return true;
  }
  else if (k == 1 && buttonState == code2)
  {
    return true;
  }
  else if (k == 2 && buttonState == code3)
  {
    return true;
  }
  else if (k == 3 && buttonState == code4)
  {
    return true;
  }
  else
  {
    return false;
  }
}

void blinkLed(int pin_num, int time, boolean firstValue, int firstDelayMilis, int secondDelayMilis)
{
  unsigned long last_ml = millis();
  while (millis() - last_ml < time)
  {
    digitalWrite(pin_num, firstValue);
    delay(firstDelayMilis);
    digitalWrite(pin_num, !firstValue); // последнее состояние
    // обратное переданному первому значенеию
    delay(secondDelayMilis);
  }
  // digitalWrite(pin_num, firstValue); // сделал чтобы последнее состояние
  // // было как первое значение (firstValue)
}

bool doorIsClose = true;

void loop()
{
  // тут обновляю doorIsClose при помощи photoresistor_pin
  int adcValue = analogRead(photoresistor_pin);
  float voltage = (adcValue * 3.3) / 4095.0; // преобразовать в вольты
  // Serial.print(adcValue);
  // Serial.print(", ");
  // Serial.println(voltage);
  // delay(2000);

  if (voltage > 1) // темно
  {
    doorIsClose = true;
    digitalWrite(led_pin, HIGH);
    digitalWrite(relay_module_pin, LOW);
  }
  else
  {
    i = 0;
    doorIsClose = false;
    digitalWrite(relay_module_pin, HIGH);
    digitalWrite(led_pin, LOW);
  }

  if (doorIsClose)
  {
    int buttonState1 = digitalRead(btn1_pin);
    int buttonState2 = digitalRead(btn2_pin);
    int buttonState3 = digitalRead(btn3_pin);
    int buttonState4 = digitalRead(btn4_pin); // возможно нужно обрабатывать дребезг

    // для реально esp
    if (buttonState1 == LOW)
    {
      arr[i] = 1;
      i++;
      delay(200);
    }
    if (buttonState2 == LOW)
    {
      arr[i] = 2;
      i++;
      delay(200);
    }
    if (buttonState3 == LOW)
    {
      arr[i] = 3;
      i++;
      delay(200);
    }
    if (buttonState4 == LOW)
    {
      arr[i] = 4;
      i++;
      delay(200);
    }

    // ДЛЯ ВОКВИ
    // if (buttonState1 == HIGH)
    // {
    //   arr[i] = 1;
    //   i++;
    //   delay(130);
    // }
    // if (buttonState2 == HIGH)
    // {
    //   arr[i] = 2;
    //   i++;
    //   delay(130);
    // }
    // if (buttonState3 == HIGH)
    // {
    //   arr[i] = 3;
    //   i++;
    //   delay(130);
    // }
    // if (buttonState4 == HIGH)
    // {
    //   arr[i] = 4;
    //   i++;
    //   delay(130);
    // }

    if (i == 4)
    {
      boolean flag = true;
      for (int j = 0; j < 4; j++)
      {
        if (check(arr[j], j) == false)
          flag = false;
      }
      if (flag == true)
      {
        Serial.println("Вы ввели верный код!");
        digitalWrite(relay_module_pin, HIGH);
        blinkLed(led_pin, 10000, false, 400, 400);
        digitalWrite(relay_module_pin, LOW);
      }
      else
      {
        Serial.println("Вы ввели не верный код!");
        // delay(3000);
      }
      i = 0;
    }
  }

  // Serial.print("i = ");
  // Serial.println(i);
}
