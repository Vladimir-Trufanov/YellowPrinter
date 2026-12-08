/** Arduino, Esp32-C3 ****************************************** v17Power.h ***
 * 
 *              Определить напряжение питания и отправить его в очередь на сайт 
 * 
 * v1.0.1, 18.11.2026                                 Автор:      Труфанов В.Е.
 * Copyright © 2026 tve                               Дата создания: 14.11.2026
**/

#pragma once            
#include <Arduino.h>
#include "inimem.h"
#include "yp_Trass.h"

// Получить значение напряжения источника питания схемы (Вольт)
float getVbattf();

void vPower(void* pvParameters) 
{
   for ( ;; )
   {
      // Фиксируем начало цикла задачи
      TickType_t start = xTaskGetTickCount();
      // Выполняем задачу
      // Serial.println("vPower");
         
      // Получаем значение напряжения источника питания схемы (Вольт) 
      float Vbattf = getVbattf();
      Serial.println(Vbattf, 3);
      sayln("Vбат = %.2f В",Vbattf);

      // Отмечаем завершение цикла задачи для сторожевого таймера
      flag[ftaskTouchscreen] = 1;
      TickType_t duration = xTaskGetTickCount() - start;
      //Serial.printf("Длительность vPower(): %d ms\n", duration * portTICK_PERIOD_MS);
      if (duration==0) {};
      if (inumber == 4) MimicMCUhangEvent("vPower"); 
      // Делаем задержку на чиску мусора 
      vTaskDelay(6471);
   }
}

// ****************************************************************************
// *        Получить значение напряжения источника питания схемы (Вольт)      *
// ****************************************************************************
float getVbattf()
{
  uint32_t Vbatt = 0;

  // Выполняем 16 считываний показаний напряжения питания (со среднего вывода делителя
  // напряжения (2 х 1MOм) и усредняем значения)  
  for(int i = 0; i < 16; i++) 
  {
    Vbatt = Vbatt + analogReadMilliVolts(A35); // ADC with correction   
  }
  // Пересчитываем значения в вольты
  float Vbattf = 2 * Vbatt / 16 / 1000.0;      // attenuation ratio 1/2, mV --> V
  return Vbattf;
}

// ************************************************************* v17Power.h ***
