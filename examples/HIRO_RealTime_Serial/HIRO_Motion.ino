

void hiroMotion(void *param){
  (void) param;
  int currentCommand = 0; 
  MotionNode headNode = MotionNode(0); 
  LoopCounter counter = LoopCounter(0, &headNode);
  while(true){
    if(Serial.available()>1){
      Serial.println("Something was accepted");
      currentCommand = Serial.parseInt();
      Serial.println(currentCommand);
      counter.reset();
      headNode.setStep(0);
    }else if(counter.getCount() > 3){
      currentCommand = 0;
      counter.reset();
    }
    
    switch (currentCommand) {
      case 0:
        neutralStanceRT(hiro);
        break;
      case 1:
        walkForwardRT(hiro, 0, 60, 25, 8, 0, &headNode);
        break;
      case 2:
        walkBackwardRT(hiro, 0, 60, 25, 8, 0, &headNode);
        break;
      case 3:
        rotateCounterClockwiseRT(hiro, 0, 60, 25, 8, &headNode);
        break;
      case 4:
        rotateClockwiseRT(hiro, 0, 60, 25, 8, &headNode);
        break;
      default:
        neutralStanceRT(hiro);
        vTaskDelay(10);
        break;
    }
    counter.updateLoop();
  }
}