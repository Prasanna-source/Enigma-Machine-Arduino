#define ALPHABET_SIZE 26

#define LEFT   0
#define MIDDLE 1
#define RIGHT  2

#define FORWARD  1
#define BACKWARD 2

#define UPK     2    #D pis
#define DOWNK   3
#define LEFTK   4
#define RIGHTK  5
#define PLUSK   6
#define MINUSK  7
#define ENTERK  8
#define FUNCK   9

#define LED           13
#define SPEAKER_OUT   12
#define NOTE_C7     2093

#define CIPHER_PANEL    0
#define CONFIG_PANEL    1
#define PLUGBOARD_PANEL 2
#define SAVELOAD_PANEL  3

short cpx, cpy, fpx, fpy, ppx, ppy, swap1, cpa, cps, count, countS;
short panel = CIPHER_PANEL;

void printConfig();

char keyboard[3][10]={
    {"QWERTZUIO"},
    {" ASDFGHJK"},
    {"PYXCVBNML"},
};
char lampboard[4][11]={
    {"          "},
    {"          "},
    {"          "},
    {"          "},
};


const char map_0 [] PROGMEM = "#EKMFLGDQVZNTOWYHXUSPAIBRCJ";   // Rotor I
const char map_1 [] PROGMEM = "#AJDKSIRUXBLHWTMCQGZNPYFVOE";   // Rotor II
const char map_2 [] PROGMEM = "#BDFHJLCPRTXVZNYEIWGAKMUSQO";   // Rotor III
const char map_3 [] PROGMEM = "#ESOVPZJAYQUIRHXLNFTGKDCMWB";   // Rotor IV
const char map_4 [] PROGMEM = "#VZBRGITYUPSDNHLXAWMJQOFECK";   // Rotor V
const char map_5 [] PROGMEM = "#JPGVOUMFYQBENHZRDKASXLICTW";   // Rotor VI
const char map_6 [] PROGMEM = "#NZJHGRCXMYSWBOUFAIVLPEKQDT";   // Rotor VII
const char map_7 [] PROGMEM = "#FKQHTLXOCBJSPDZRAMEWNIUYGV";   // Rotor VIII
const char map_8 [] PROGMEM = "#YRUHQSLDPXNGOKMIEBFZCWVJAT";     // Reflector B
const char map_9 [] PROGMEM = "#FVPJIAOYEDRZXWGCTKUQSBNMHL";     // Reflector C

PROGMEM const char *maps[] ={map_0,map_1,map_2,map_3,map_4,map_5,map_6,map_7,map_8,map_9};

const char text_0 [] PROGMEM = "ENIGMA";
const char text_1 [] PROGMEM = "SAVE";
const char text_2 [] PROGMEM = "LOAD";
const char text_3 [] PROGMEM = "CONFIG: ";
const char text_4 [] PROGMEM = "SAVING...";
const char text_5 [] PROGMEM = "LOADING...";
const char text_6 [] PROGMEM = "ABCDEFGHIJKLM";
const char text_7 [] PROGMEM = "NOPQRSTUVWXYZ";
const char text_8 [] PROGMEM = "QWERTZUIO";
const char text_9 [] PROGMEM = " ASDFGHJK";
const char text_10[] PROGMEM = "ENIGMUINO";
const char text_11[] PROGMEM = "PYXCVBNML";
const char text_12[] PROGMEM = "PLUG";
const char text_13[] PROGMEM = "BOARD";
const char text_14[] PROGMEM = "CONFIG";
const char text_15[] PROGMEM = "REFLECTOR- -";
const char text_16[] PROGMEM = "ROTORS=";
const char text_17[] PROGMEM = "RINGS=";
const char text_18[] PROGMEM = "START=";
const char text_19[] PROGMEM = "MACHINE";
const char text_20[] PROGMEM = "EMULATOR";

PROGMEM const char *texts[] ={
    text_0,  text_1,  text_2,  text_3,  text_4, 
    text_5,  text_6,  text_7,  text_8,  text_9, 
    text_10, text_11, text_12, text_13, text_14, 
    text_15, text_16, text_17, text_18, text_19,
    text_20};

LiquidCrystal_I2C  lcd(0x27, 2, 1, 0, 4, 5, 6, 7 );
//LiquidCrystal_I2C  lcd(0x20, 4, 5, 6, 0, 1, 2, 3);


/************************************
   ENIGMA MACHINE CLASS DEFNITION
       ENIGMA M3 EMULATION
*************************************/
class Machine{
    private:
        // Rotors configuration
        unsigned short leftRotor;
        unsigned short middleRotor;
        unsigned short rightRotor;
        
        // Rings configuration
        unsigned short leftRing;
        unsigned short middleRing;
        unsigned short rightRing;
        
        // Wheels set configuration
        unsigned short leftStart;
        unsigned short middleStart;
        unsigned short rightStart;
        
        // Reflector to use B or C
        unsigned short reflector;
        
        // Configuration in arrays
        unsigned short *rotors[3];
        unsigned short *rings[3];
        unsigned short *start[3];
        
        /***************************
           CLASS ROTOR DEFINITION
        ***************************/
        class {
            private:
                char alphabet[ALPHABET_SIZE+2];  /* Transpose letters */
                unsigned short kp1;              /* 1st Turnover */
                unsigned short kp2;              /* 2nd Turnover */
        
            public:
                void setup(unsigned short map, unsigned short kp1, unsigned short kp2 ){
                    strcpy_P(alphabet, (char*)pgm_read_word(&(maps[map])));
                    this->kp1 = kp1;
                    this->kp2 = kp2;
                }
                
                boolean carry(unsigned short set){
                    if(set == kp1 || set == kp2) return true;
                    return false;
                }
                
                unsigned short forwardMap(unsigned short ind){
                    return alphabet[ind]-'A'+1;
                }
                
                unsigned short backwardMap(unsigned short ilet){
                    char let = 'A'+ilet-1;
                    for(unsigned short i=1; i<ALPHABET_SIZE+1; i++){
                        if(let == alphabet[i]) return i;
                    }
                    return ':';
                }
                
        }R[10];

        /***********************************
           CLASS PLUGBOARD DEFINITION
        ************************************/
        class{
            private:
                char alphabet[ALPHABET_SIZE+2];
                
            public:            
                void setup(const char* in ){
                    for(int i=0; i<ALPHABET_SIZE+1; i++){
                        // Only valid values
                        if('A' <= in[i] && in[i] <= 'Z'){
                            alphabet[i] = in[i];
                        }else{
                            alphabet[i] = i+'A'-1;
                        }
                    }
                    
                    // Fix plugboard
                    for(int i=0; i<ALPHABET_SIZE+1; i++){
                        unsigned short v2 = alphabet[i+1]-'A'+1;
                        setPairSwap(i+1, v2);
                    }
                }
                
                void getSet(char* dst){
                    for(int i=0; i<ALPHABET_SIZE+1; i++){
                        dst[i] = alphabet[i];
                    }                    
                }
                
                void setPairSwap(unsigned short v1, unsigned short v2){
                    unsigned short vv;
                    vv = alphabet[v1]-'A'+1;
                    alphabet[vv] = alphabet[v1];
                    
                    vv = alphabet[v2]-'A'+1;
                    alphabet[vv] = alphabet[v2];                    
                    
                    alphabet[v1] = 'A'+v2-1;
                    alphabet[v2] = 'A'+v1-1;
                }

                unsigned short swap(unsigned short ind){
                    return (unsigned short)(alphabet[ind]-'A'+1);
                }
        }Plugboard;       
    
    public:
        Machine(){
            rotors[LEFT]   = &leftRotor;
            rotors[MIDDLE] = &middleRotor;
            rotors[RIGHT]  = &rightRotor;
            
            rings[LEFT]    = &leftRing;
            rings[MIDDLE]  = &middleRing;
            rings[RIGHT]   = &rightRing;
            
            start[LEFT]    = &leftStart;
            start[MIDDLE]  = &middleStart;
            start[RIGHT]   = &rightStart;
            
            // ROTORS SETUP
            R[0].setup(0, 17, 17);   // Rotor I
            R[1].setup(1,  5,  5);   // Rotor II
            R[2].setup(2, 22, 22);   // Rotor III
            R[3].setup(3, 10, 10);   // Rotor IV
            R[4].setup(4, 26, 26);   // Rotor V
            R[5].setup(5, 26, 13);   // Rotor VI
            R[6].setup(6, 26, 13);   // Rotor VII
            R[7].setup(7, 26, 13);   // Rotor VIII
            // REFLECTORS SETUP
            R[8].setup(8, 0, 0);     // Reflector B
            R[9].setup(9, 0, 0);     // Reflector C
            
            setConfigAsText("B123AAAAAA=ABCDEFGHIJKLMNOPQRSTUVWXYZ");
            // Configuration for example 1
            // IV II V | GMY | DN GR IS KC QX TM PV HY FW BJ |
            // DHO GXS = NQVLT YQFSE WWGJZ GQHVS EIXIM YKCNW IEBMB ATPPZ TDVCU PKAY-
            // setConfigAsText("B425GMYDHO=AJKNEWRYSBCLTDOVXGIMUPFQHZ");
            
            // Configuration for example 2
            // B   II. IV. I..   ENI   GMA   AS BY CQ EH FP IJ KN LV MR TX
            // STXCO WAQMC VGFWU KMEFJ AWCOD DWEXF SDKMN MIUGQ RJULT IWM
            // setConfigAsText("B241ENIGMA=SYQDHPGEJINVRKOFCMAXULWTBZ");
        }

        unsigned short getReflector(){
            return reflector;
        }
        
        unsigned short getRotor(int n){
            return *rotors[n];
        }
        unsigned short getRing(int n){
            return *rings[n];
        }
        unsigned short getStart(int n){
            return *start[n];
        }
        unsigned short getPlugboardValue(unsigned short n){
            return Plugboard.swap(n);
        }
        
        void getConfigAsText(char *dst){
            dst[0] = reflector+'B';
            
            dst[1] = leftRotor+'0'+1;
            dst[2] = middleRotor+'0'+1;
            dst[3] = rightRotor+'0'+1;
            
            dst[4] = leftRing+'A'-1;
            dst[5] = middleRing+'A'-1;
            dst[6] = rightRing+'A'-1;
            
            dst[7] = leftStart+'A'-1;
            dst[8] = middleStart+'A'-1;
            dst[9] = rightStart+'A'-1;
             
            Plugboard.getSet(&dst[10]);
            dst[37] = 0;
        }
        
        void setConfigAsText(char *org){
            reflector = limitControl(org[0]-'B', 0, 1, 0);
            
            leftRotor   = limitControl(org[1]-'0'-1, 0, 7, 0);
            middleRotor = limitControl(org[2]-'0'-1, 0, 7, 1);
            rightRotor  = limitControl(org[3]-'0'-1, 0, 7, 2);
            
            leftRing   = limitControl(org[4]-'A'+1, 1, 26, 1);
            middleRing = limitControl(org[5]-'A'+1, 1, 26, 1);
            rightRing  = limitControl(org[6]-'A'+1, 1, 26, 1);
            
            leftStart   = limitControl(org[7]-'A'+1, 1, 26, 1);
            middleStart = limitControl(org[8]-'A'+1, 1, 26, 1);
            rightStart  = limitControl(org[9]-'A'+1, 1, 26, 1);            
            
            Plugboard.setup(&org[10]);
        }
        
        unsigned short limitControl(unsigned short val, unsigned short min, unsigned short max, unsigned short def){
            if( val < min || val > max ) return def;
            return val;
        }
        
        void changeRotor(short what, boolean up){
            switch(what){
                case LEFT:
                    if( up && leftRotor < 7) leftRotor++;
                    if(!up && leftRotor > 0) leftRotor--;
                break;
                case MIDDLE:
                    if( up && middleRotor < 7) middleRotor++;
                    if(!up && middleRotor > 0) middleRotor--;
                break;
                case RIGHT:
                    if( up && rightRotor < 7) rightRotor++;
                    if(!up && rightRotor > 0) rightRotor--;
                break;                
            }
        }
        
        void changeRing(short what, boolean up){
            switch(what){
                case LEFT:
                    if( up && leftRing < 26) leftRing++;
                    if(!up && leftRing > 1) leftRing--;
                break;
                case MIDDLE:
                    if( up && middleRing < 26) middleRing++;
                    if(!up && middleRing > 1) middleRing--;
                break;
                case RIGHT:
                    if( up && rightRing < 26) rightRing++;
                    if(!up && rightRing > 1) rightRing--;
                break;                
            }            
        }

        void changeStart(short what, boolean up){
            switch(what){
                case LEFT:
                    if( up && leftStart < 26) leftStart++;
                    if(!up && leftStart > 1)  leftStart--;
                break;
                case MIDDLE:
                    if( up && middleStart < 26) middleStart++;
                    if(!up && middleStart > 1)  middleStart--;
                break;
                case RIGHT:
                    if( up && rightStart < 26) rightStart++;
                    if(!up && rightStart > 1)  rightStart--;
                break;                
            }            
        }
        
        void changeReflector(){
            reflector = 1-reflector;
        }
        
        void setPairSwap(unsigned short v1, unsigned short v2){
            Plugboard.setPairSwap(v1, v2);
        }
        
        unsigned short fixLetter(short t){
            if(t<=0) return (unsigned short)(ALPHABET_SIZE+t);
            if(t>=ALPHABET_SIZE+1) return (unsigned short)(t-ALPHABET_SIZE);
            return t;
        }
        
        void rotate(){
            if(R[rightRotor].carry(rightStart)){
                if(R[middleRotor].carry(middleStart)){
                    leftStart++;
                }
                middleStart++;
            }else{
                if(R[middleRotor].carry(middleStart)){
                    leftStart++;
                    middleStart++;                    
                }
            }
            rightStart++;
            if(rightStart  > 26) rightStart  = 1;
            if(middleStart > 26) middleStart = 1;
            if(leftStart   > 26) leftStart   = 1;
            
            // Show config if apply
            if(panel == CONFIG_PANEL){
              printConfig();
            }
        }
        
        unsigned short transpose(unsigned short letter, int what, int direction){
            short num;
            unsigned short rotor  = *rotors[what];
            unsigned short ring   = *rings[what];
            unsigned short startv = *start[what];
            
            #ifdef DEBUG
            Serial.print(rotor);
            Serial.print('-');
            Serial.print(ring);
            Serial.print('-');
            Serial.print(startv);
            Serial.print(':');
            Serial.print(letter);
            Serial.print('@');
            #endif
            
            num = (short)letter - (short)ring;
            num = fixLetter(num);
            #ifdef DEBUG
            Serial.print(num);
            Serial.print(',');
            #endif
            
            num = num + startv;
            num = fixLetter(num);
            #ifdef DEBUG
            Serial.print(num);
            Serial.print('|');
            #endif
            
            if(direction == FORWARD){
                num = R[rotor].forwardMap(num);
            }else{
                num = R[rotor].backwardMap(num);
            }
            #ifdef DEBUG
            Serial.print(num);
            Serial.print('|');
            #endif
            
            num = num - (short)startv;
            num = fixLetter(num);
            #ifdef DEBUG
            Serial.print(num);
            Serial.print(',');
            #endif
            
            num = num + ring;
            num = fixLetter(num);
            #ifdef DEBUG
            Serial.print(num);
            #endif
            
            return(unsigned short)num;
        }    
        
        char cipher(char inputLetter){
            unsigned short input = inputLetter-'A'+1;
            
            // Rotate
            rotate();
            
            #ifdef DEBUG
            Serial.print("i.");Serial.print((char)(input+'A'-1));Serial.print(", ");
            #endif
            // FORWARD: Plugboard
            input = Plugboard.swap(input);
            #ifdef DEBUG
            Serial.print("pb.");Serial.print((char)(input+'A'-1));Serial.print(", ");
            #endif
            
            // FORWARD: Rotor right
            #ifdef DEBUG
            Serial.print('r');
            #endif
            input = transpose(input, RIGHT, FORWARD);
            #ifdef DEBUG
            Serial.print("=");Serial.print((char)(input+'A'-1));Serial.print(", ");
            #endif
            
            // FORWARD: Rotor Middle
            #ifdef DEBUG
            Serial.print('m');
            #endif
            input = transpose(input, MIDDLE, FORWARD);
            #ifdef DEBUG
            Serial.print('=');Serial.print((char)(input+'A'-1));Serial.print(", ");
            #endif
            
            // FORWARD: Rotor left
            #ifdef DEBUG
            Serial.print('l');
            #endif
            input = transpose(input, LEFT, FORWARD);
            #ifdef DEBUG
            Serial.print('=');Serial.print((char)(input+'A'-1));Serial.print(", ");
            #endif
            
            // REFLECTOR
            input = R[reflector+8].forwardMap(input);
            #ifdef DEBUG
            Serial.print("|.");Serial.print((char)(input+'A'-1));Serial.print(", ");
            #endif
            
            // BACKWARD: Rotor left
            #ifdef DEBUG
            Serial.print('l');
            #endif
            input = transpose(input, LEFT, BACKWARD);
            #ifdef DEBUG
            Serial.print('=');Serial.print((char)(input+'A'-1));Serial.print(", ");
            #endif
            
            // BACKWARD: Rotor middle
            #ifdef DEBUG
            Serial.print('m');
            #endif
            input = transpose(input, MIDDLE, BACKWARD);
            #ifdef DEBUG
            Serial.print('=');Serial.print((char)(input+'A'-1));Serial.print(", ");
            #endif
            
            // BACKWARD: Rotor right
            #ifdef DEBUG
            Serial.print('r');
            #endif
            input = transpose(input, RIGHT, BACKWARD);
            #ifdef DEBUG
            Serial.print('=');Serial.print((char)(input+'A'-1));Serial.print(", ");
            #endif
            
            // BACKWARD: Plugboard
            input = input = Plugboard.swap(input);
            #ifdef DEBUG
            Serial.print("pb.");Serial.print((char)(input+'A'-1));Serial.println(" *** ");
            #endif

            return input+'A'-1;
        }
        
        /* B | 4 2 5 | G M Y | D H R | AA BB CC DD EE FF GG HH II JJ KK LL MM NN OO PP QQ RR SS TT UU VV WW XX YY ZZ */
        void getFullConfig2Str(char *dst){
            getConfig2Str(dst);
            for(int i=0; i<ALPHABET_SIZE; i++){
                char a=i+'A';
                char b=Plugboard.swap(i+1)+'A'-1;
                char buff[5];
                if(a!=b){
                    sprintf(buff, "%c%c ", a, b);
                    strcat(dst, buff);
                }
            }
        }
        /* B | 4 2 5 | G M Y | D H R  */
        void getConfig2Str(char *dst){
            sprintf(dst, " %c | %d %d %d | %c %c %c | %c %c %c | ",
                            reflector+'A'+1,
                            leftRotor+1, middleRotor+1, rightRotor+1,
                            leftRing+'A'-1, middleRing+'A'-1, rightRing+'A'-1,
                            leftStart+'A'-1, middleStart+'A'-1, rightStart+'A'-1);
        }
    
}Enigma;

char buff[120];
