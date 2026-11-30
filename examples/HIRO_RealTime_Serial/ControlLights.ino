void flashStatusLED(void *param){
  (void) param;
  while(true){
    rgbRandom();
    vTaskDelay(500);
    rgbOff();
    vTaskDelay(500);
  }

}

void flashPicoLED(void *param){
  (void) param;
  while(true){
    rgbRandom();
    digitalWrite(LED_BUILTIN, HIGH);
    vTaskDelay(750);
    digitalWrite(LED_BUILTIN, LOW);
    vTaskDelay(750);
  }

}