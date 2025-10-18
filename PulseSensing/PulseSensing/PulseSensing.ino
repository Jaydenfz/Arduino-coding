#define PIN A3     
#define QSIZE 5     

int sample_interval = 80;
int queue[QSIZE];   
int queue_index = 0; 

void setup() {
  Serial.begin(115200);


  for (int i = 0; i < QSIZE; i++) {
    queue[i] = 0;
  }
}


int getMedian() {
 
  int temp[QSIZE];
  for (int i = 0; i < QSIZE; i++) {
    temp[i] = queue[i];
  }

 
  for (int i = 0; i < QSIZE - 1; i++) {
    for (int j = 0; j < QSIZE - i - 1; j++) {
      if (temp[j] > temp[j + 1]) {
        int t = temp[j];
        temp[j] = temp[j + 1];
        temp[j + 1] = t;
      }
    }
  }


  return temp[QSIZE / 2];
}

unsigned long timeout = 0;

void loop() {
  if (millis() > timeout) { 
    int adc = analogRead(PIN);

   
    if (adc > 2000) adc = 2000;


    queue[queue_index] = adc;
    queue_index = (queue_index + 1) % QSIZE; 

   
    Serial.println(getMedian());

    timeout = millis() + sample_interval;
  }
}