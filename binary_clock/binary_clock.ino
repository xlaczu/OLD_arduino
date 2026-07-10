
int minuta = 0;
int minuta_dzielenie = 0;
int godzina = 0;
int godzina_dzielenie = 0;
int min_arr[6] = {0};
int hour_arr[5] = {0};
int minuta_plus;
int godzina_plus;
int diference = 0;
int loop_factor = 0;
unsigned long time_begining;
unsigned long time_end;

void setup() {

  Serial.begin(9600);

  //ledy minutowe 
  pinMode(2,OUTPUT);   //każdy odpowiada dziodzie led od lewej do prawej 0-6
  pinMode(3,OUTPUT); 
  pinMode(4,OUTPUT); 
  pinMode(5,OUTPUT); 
  pinMode(6,OUTPUT); 
  pinMode(7,OUTPUT);  
  //ledy godzinowe
  pinMode(8,OUTPUT);   //każdy odpowiada dziodzie led od lewej do prawej 7-11
  pinMode(9,OUTPUT); 
  pinMode(10,OUTPUT); 
  pinMode(11,OUTPUT); 
  pinMode(12,OUTPUT);
  //sterowanie
  int A0;   //dodaje jeden do minutnika
  int A1;    //dodaje jeden do godzinnika
   
}

void loop() {

  time_begining = millis();

  if(minuta == 60){
    godzina += 1;
    minuta = 0;
  }
  
  if(godzina >= 25){
    godzina = 1;
  }
  
  minuta_dzielenie = minuta;
  godzina_dzielenie = godzina;
   

  
  for(int i = 0; i < 6; i++){
    if(minuta_dzielenie % 2 == 1){
      minuta_dzielenie = (minuta_dzielenie - 1) / 2;
      min_arr[5 - i] = 1;
    }
    else if(minuta_dzielenie % 2 == 0){
      minuta_dzielenie /= 2;
      min_arr[5 - i] = 0;
    }
  }
  
  for(int i = 0; i < 5; i++){
    if(godzina_dzielenie % 2 == 1){
      godzina_dzielenie = (godzina_dzielenie - 1) / 2;
      hour_arr[4 - i] = 1;
    }
    else if(godzina_dzielenie % 2 == 0){
      godzina_dzielenie /= 2;
      hour_arr[4 - i] = 0;
    }
  }

  

  int y = 0;
  for(int i = 2; i < 8; i++){   //minuty
    //Serial.println(i);
    if(min_arr[y] == 1){
      digitalWrite(i,HIGH);
    }
    else{
      digitalWrite(i,LOW);
    }
    y++; 
  }

  

  y = 0;                    //godziny
  for(int i = 8; i < 13; i++){
    if(hour_arr[y] == 1){
      digitalWrite(i,HIGH);
    }
    else{
      digitalWrite(i,LOW); 
    }
    y++; 
  }


  
  //Serial.print(min_arr[0]);
  //Serial.print(min_arr[1]);
  //Serial.print(min_arr[2]);
  //Serial.print(min_arr[3]);
  //Serial.print(min_arr[4]);
  //Serial.print(min_arr[5]);
  //Serial.print("       ");
  //Serial.print(minuta);
  //Serial.print("       ");
  //Serial.print(godzina);
  //Serial.print("       ");
  //Serial.print(hour_arr[0]);
  //Serial.print(hour_arr[1]);
  //Serial.print(hour_arr[2]);
  //Serial.print(hour_arr[3]);
  //Serial.println(hour_arr[4]);
  //Serial.print(digitalRead(2));
  //Serial.print(digitalRead(3));
  //Serial.print(digitalRead(4));
  //Serial.print(digitalRead(5));
  //Serial.print(digitalRead(6));
  //Serial.print(digitalRead(7));
  //Serial.print("                       ");
  //Serial.print(digitalRead(8));
  //Serial.print(digitalRead(9));
  //Serial.print(digitalRead(10));
  //Serial.print(digitalRead(11));
  //Serial.println(digitalRead(12));
  minuta += 1;

  loop_factor = 598;   // normalnie 599
  
  for(int i = 0; i < loop_factor; i++){
    delay(100);
    minuta_plus = analogRead(A0);
    godzina_plus = analogRead(A1);
    if(minuta_plus > 1020){
      Serial.print("minuta dodana                   ");
      Serial.println(minuta_plus);
      delay(100);
      break;
    }
    if(godzina_plus > 1020){
      Serial.print("godzina dodana                  ");
      Serial.println(godzina_plus);
      godzina += 1;
      minuta -= 1;
      delay(300);
      break;
    }
  }
  
  
  
  //Serial.println(time_begining);
  //Serial.println(time_end);
  //Serial.println(diference);
  
  time_end = millis();
  
  diference = time_end - time_begining - (100 * loop_factor);
  if(200 - diference > 0 && diference > 0 ){
    delay(200 - diference);
  }
}


//dodać aktywną redukcje opóźnień
