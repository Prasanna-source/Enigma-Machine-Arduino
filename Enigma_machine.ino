#include <EEPROM.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "enigmuino.h"

void setup(){
    Serial.begin(9600);
    Serial.println("ENIGMuino - Enigma Machine Emulator");
    
    Enigma.getFullConfig2Str(buff);
    Serial.println(buff);
    
    pinMode(UPK,    INPUT);
    pinMode(DOWNK,  INPUT);
    pinMode(LEFTK,  INPUT);
    pinMode(RIGHTK, INPUT);
    pinMode(PLUSK,  INPUT);
    pinMode(MINUSK, INPUT);
    pinMode(ENTERK, INPUT);    
    pinMode(FUNCK,  INPUT);

    pinMode(LED,   OUTPUT);
    
    cpx = cpy = 0;
    fpx = fpy = 0;
    ppx = ppy = 0;
    swap1 = -1;
    cps = 0;
    cpa = 1;
    count = countS = 0;
    
    oneLed();

      lcd.setBacklightPin(7, NEGATIVE);
    // lcd.setBacklightPin(3, POSITIVE);
    lcd.begin (20, 4);
    lcd.clear();
    lcdPrint( 5, 0, 10);
    lcdPrint( 3, 1, 0);
    lcdPrint(10, 1, 19);
    lcdPrint( 6, 2, 20);
    lcd.setBacklight(0);    
    delay(2000);
    
    cipherPanelDisplay();
    lcdPrint(12, 1, 0);
    setCursorCP();
    lcd.blink();
    oneLed();
    oneNote(NOTE_C7, 4);
    oneNote(NOTE_C7, 4);
}

void loop(){
    switch(panel){
        case CIPHER_PANEL:
            cipherPanelControl();
        break;
        case CONFIG_PANEL:
            configPanelControl();
        break;
        case PLUGBOARD_PANEL:
            plugboardPanelControl();
        break;
        case SAVELOAD_PANEL:
            saveloadPanelControl();
        break;        
    }
    serialLoop();
}

void serialLoop(){
    if (Serial.available() > 0){
        char in = toUpperCase((char)Serial.read());
        if(in == '.'){
            Enigma.getFullConfig2Str(buff);
            Serial.println("");
            Serial.println(buff);
            countS=0;
        }else if( 'A' <= in && in <= 'Z'){
            char out = Enigma.cipher(in);
            Serial.print(out);
            if( ((++countS)%4)==0){ Serial.print(' '); oneLed();}
            if( ((countS)%24)==0) Serial.print('\n');
        }
    }    
}

void changePanel(){
    panel++;
    if(panel > 3) panel=0;
    switch(panel){
        case CIPHER_PANEL:
            cipherPanelDisplay();
        break;
        case CONFIG_PANEL:
            configPanelDisplay();
        break;
        case PLUGBOARD_PANEL:
            plugboardPanelDisplay();
        break;
        case SAVELOAD_PANEL:
            cpa = 1;
            saveloadPanelDisplay();
        break;          
    }
    oneLed();
    oneNote(NOTE_C7, 4);
}

short getKey(){
    for(int i=UPK; i<=FUNCK; i++){
        if(digitalRead(i)){
            delay(300);
            return i;
        }
    }
}

void lcdPrintLine(int x){
    for(int i=0; i<4; i++){
        lcd.setCursor(x, i);
        lcd.print('|');
    }
}

void oneLed(){
    digitalWrite(LED, HIGH);
    delay(50);
    digitalWrite(LED, LOW);
    delay(50);
}

void lcdPrint(int x, int y, int ind){
    char buff[21];
    lcd.setCursor(x, y);
    strcpy_P(buff, (char*)pgm_read_word(&(texts[ind])));
    lcd.print(buff);    
}

void oneNote(int note, int duration){
    int noteDuration = 1000/duration;
    int pauseBetweenNotes = noteDuration * 1.30;
    tone(SPEAKER_OUT, note, noteDuration);
    delay(pauseBetweenNotes);
}

/****************************** CHIPER PANEL ***********************/
void cipherPanelControl(){
    char letter, scramble;
    int x, y;
    short key = getKey();
    switch(key){
        case UPK:
            if(cpy>0){cpy--;setCursorCP();}
        break;
        case DOWNK:
            if(cpy<2){cpy++;setCursorCP();}
        break;
        case LEFTK:
            if(cpx>0){cpx--;setCursorCP();}
        break;
        case RIGHTK:
            if(cpx<8){cpx++;setCursorCP();}
        break;
        case PLUSK:
            if(count < 39){
                count++;
            }            
        break;
        case MINUSK:
            if(count > 0){
                count--;
                lampboard[count/10][count%10] = ' ';
                printLampBoard();
                setCursorCP();
            }
        break;
        case ENTERK:
            letter = keyboard[cpy][cpx];
            scramble = Enigma.cipher( letter );
            y = count/10;
            x = count%10;
            if( x==0 ){
                for(int j=0; j < 10; j++){
                    lampboard[y][j] = ' ';
                }
            }
            
            lampboard[y][x] = scramble;
            printLampBoard();
            
            setCursorCP();
            count++;
            if(count >= 40){
                count=0;
            }
            oneLed();
        break;
        case FUNCK:
            changePanel();
        break;
    }
}

void cipherPanelDisplay(){
    lcd.clear();

    lcdPrint(0, 0, 8);
    lcdPrint(0, 1, 9);
    lcdPrint(0, 2, 11);
    
    lcdPrintLine(9);
    printLampBoard();
    setCursorCP();
}

void printLampBoard(){
    for(int i=0; i<4; i++){
        lcd.setCursor(10, i);
        lcd.print(lampboard[i]);
    }    
}

void setCursorCP(){
    if(cpy==1 && cpx <=0) cpx=1;
    lcd.setCursor(cpx, cpy);
}

/****************************** CONFIG PANEL ***********************/
void configPanelControl(){
    short key = getKey();
    if(key){
        switch(key){
            case UPK:
                if(fpy>0){fpy--; setCursorFP(); }
            break;
            case DOWNK:
                if(fpy<2){fpy++; setCursorFP(); }
            break;
            case LEFTK:
                if(fpx>0){fpx--; setCursorFP(); }
            break;
            case RIGHTK:
                if(fpx<2){fpx++; setCursorFP(); }
            break;
            case PLUSK:
                if(fpy == 0){
                    Enigma.changeRotor(fpx, 1);
                    printConfig();
                }else if(fpy==1){
                    Enigma.changeRing(fpx, 1);
                    printConfig();                    
                }else if(fpy==2){
                    Enigma.changeStart(fpx, 1);
                    printConfig();                    
                }
            break;
            case MINUSK:
                if(fpy == 0){
                    Enigma.changeRotor(fpx, 0);
                    printConfig();
                }else if(fpy==1){
                    Enigma.changeRing(fpx, 0);
                    printConfig();                    
                }else if(fpy==2){
                    Enigma.changeStart(fpx, 0);
                    printConfig();                    
                }            
            break;
            case ENTERK:
                Enigma.changeReflector();
                printConfig();
            break;
            case FUNCK:            
                changePanel();
            break;
        }
    }    
}

void configPanelDisplay(){
    lcd.clear();
    lcdPrint(0, 0, 0);
    lcdPrint(0, 2, 14);
    lcdPrintLine(6);
    
    lcdPrint(7, 0, 15);
    lcdPrint(9, 1, 16);
    lcdPrint(10, 2, 17);
    lcdPrint(10, 3, 18);
    
    printConfig();
}

void printConfig(){
    lcd.setCursor(17, 0); lcd.print((char) (Enigma.getReflector()+'B'));
    for(int i=0; i<3; i++){
        lcd.setCursor(16+i, 1); lcd.print((char)(Enigma.getRotor(i)+'0'+1));
        lcd.setCursor(16+i, 2); lcd.print((char)(Enigma.getRing (i)+'A'-1));
        lcd.setCursor(16+i, 3); lcd.print((char)(Enigma.getStart(i)+'A'-1));
    }
    setCursorFP();
}

void setCursorFP(){
    lcd.setCursor(fpx+16, fpy+1);
}


/****************************** PLUGBOARD PANEL ***********************/
void plugboardPanelControl(){
    short key = getKey();
    if(key){
        switch(key){
            case UPK:
                if(ppy>0){ppy--; setCursorPB();}
            break;
            case DOWNK:
                if(ppy<1){ppy++; setCursorPB();}
            break;
            case LEFTK:
                if(ppx>0){ppx--; setCursorPB();}
            break;
            case RIGHTK:
                if(ppx<12){ppx++; setCursorPB();}
            break;
            case PLUSK:
            break;
            case MINUSK:
            break;
            case ENTERK:
                if(swap1 >=0){
                    Enigma.setPairSwap(swap1+1, ppy*13+ppx+1);
                    swap1 = -1;
                    printPlugboard();
                }else{
                    swap1 = ppy*13+ppx;
                    printPlugboard();
                }
            break;
            case FUNCK:
                swap1=-1;
                Enigma.getFullConfig2Str(buff);
                Serial.println("");
                Serial.println(buff);
                changePanel();
            break;
        }
    }        
}

void plugboardPanelDisplay(){
    lcd.clear();
    lcdPrint(0, 0, 0);
    lcdPrint(0, 2, 12);
    lcdPrint(1, 3, 13);
    lcdPrintLine(6);
    
    lcdPrint(7, 0, 6);
    lcdPrint(7, 2, 7);
    
    printPlugboard();
}

void printPlugboard(){
    for(int y=0; y<2; y++){
        for(int x=0; x<13; x++){
            int v1 = y*13+x+1;
            int v2 = Enigma.getPlugboardValue((unsigned short)(v1));
            lcd.setCursor(x+7, y*2+1);
            if(v1 != v2){
                lcd.print((char)(v2+'a'-1));
            }else{
                lcd.print(' ');
            }
        }
    }
    if(swap1 >=0){
        int x = swap1%13;
        int y = swap1/13;
        lcd.setCursor(x+7, y*2+1);
        lcd.print(':');
    }
    setCursorPB();
}

void setCursorPB(){
    lcd.setCursor(ppx+7, ppy*2+1);
}

/****************************** SAVE/LOAD CONFIG PANEL ***********************/
void saveloadPanelControl(){
    short key = getKey();
    if(key){
        switch(key){
            case UPK:
                cpa = 1-cpa;
                printLoadsaveStatus();
            break;
            case DOWNK:
                cpa = 1-cpa;
                printLoadsaveStatus();            
            break;
            case LEFTK:
              lcd.setBacklight(1);
            break;
            case RIGHTK:
              lcd.setBacklight(0);
            break;
            case PLUSK:
                if(cps<9){cps++; printLoadsaveStatus();}
            break;
            case MINUSK:
                if(cps>0){cps--; printLoadsaveStatus();}
            break;
            case ENTERK:
                if(cpa==0){
                    // SAVE
                     lcdPrint(5, 3, 4);
                    Enigma.getConfigAsText(buff);
                    // Write EEPROM
                    for(int i=0; i<37; i++){
                        EEPROM.write(cps*40+i, buff[i]);
                        oneLed();
                    }
                }else{
                    // LOAD
                    lcdPrint(5, 3, 5);
                    // Read EEPROM
                    for(int i=0; i<37; i++){
                        buff[i] = EEPROM.read(cps*40+i);
                        oneLed();
                    }
                    Enigma.setConfigAsText(buff);
                    Enigma.getFullConfig2Str(buff);
                    Serial.println("");
                    Serial.println(buff);                    
                }
                oneNote(NOTE_C7, 4);
            case FUNCK:
                lcd.blink();
                changePanel();
            break;
        }
    }    
}

void saveloadPanelDisplay(){
    lcd.clear();
    lcdPrint(7, 0, 0);
    lcdPrint(8, 2, 3);
    lcd.noBlink();
    printLoadsaveStatus();
}

void printLoadsaveStatus(){
    if(cpa == 0){
        lcdPrint(3, 2, 1);
    }else{
        lcdPrint(3, 2, 2);
    }
    
    lcd.setCursor(16, 2);
    lcd.print(cps);
} 
