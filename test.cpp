// #include <openssl/evp.h>
// #include <openssl/rand.h>
// #include <iostream>
// #include <iomanip>
// #include <vector>
// #include <cstring>

// #define KEY_SIZE 32
// #define IV_SIZE 12
// #define TAG_SIZE 16

// using namespace std;

// // تحويل binary إلى HEX للعرض
// void printHex(const unsigned char* data, int len) {
//     for (int i = 0; i < len; i++) {
//         cout << hex << setw(2) << setfill('0') << (int)data[i];
//     }
//     cout << dec << endl;
// }

// bool encryptAES(
//     const unsigned char* plaintext, int plaintext_len,
//     const unsigned char* key,
//     unsigned char* iv,
//     unsigned char* ciphertext,
//     unsigned char* tag,
//     int &ciphertext_len
// ) {
//     EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
//     if (!ctx) return false;

//     int len;

//     EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), NULL, NULL, NULL);
//     EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, IV_SIZE, NULL);
//     EVP_EncryptInit_ex(ctx, NULL, NULL, key, iv);

//     EVP_EncryptUpdate(ctx, ciphertext, &len, plaintext, plaintext_len);
//     ciphertext_len = len;

//     EVP_EncryptFinal_ex(ctx, ciphertext + len, &len);
//     ciphertext_len += len;

//     EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, TAG_SIZE, tag);

//     EVP_CIPHER_CTX_free(ctx);
//     return true;
// }

// bool decryptAES(
//     const unsigned char* ciphertext, int ciphertext_len,
//     const unsigned char* tag,
//     const unsigned char* key,
//     const unsigned char* iv,
//     unsigned char* plaintext
// ) {
//     EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
//     if (!ctx) return false;

//     int len;

//     EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(), NULL, NULL, NULL);
//     EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, IV_SIZE, NULL);
//     EVP_DecryptInit_ex(ctx, NULL, NULL, key, iv);

//     EVP_DecryptUpdate(ctx, plaintext, &len, ciphertext, ciphertext_len);

//     EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, TAG_SIZE, (void*)tag);

//     int ret = EVP_DecryptFinal_ex(ctx, plaintext + len, &len);

//     EVP_CIPHER_CTX_free(ctx);

//     return ret > 0;
// }

// int main() {
//     unsigned char key[KEY_SIZE];
//     unsigned char iv[IV_SIZE];

//     RAND_bytes(key, KEY_SIZE);
//     RAND_bytes(iv, IV_SIZE);

//     string input;
//     cout << "Enter text: ";
//     getline(cin, input);

//     int len = input.size();

//     vector<unsigned char> ciphertext(len + 16);
//     vector<unsigned char> decrypted(len + 16);
//     unsigned char tag[TAG_SIZE];

//     int ciphertext_len = 0;

//     // Encrypt
//     encryptAES(
//         (unsigned char*)input.c_str(),
//         len,
//         key,
//         iv,
//         ciphertext.data(),
//         tag,
//         ciphertext_len
//     );

//     cout << "\nEncrypted (HEX): ";
//     printHex(ciphertext.data(), ciphertext_len);

//     // Decrypt
//     if (decryptAES(ciphertext.data(), ciphertext_len, tag, key, iv, decrypted.data())) {
//         string result((char*)decrypted.data(), len);
//         cout << "\nDecrypted: " << result << endl;
//     } else {
//         cout << "Decryption failed!" << endl;
//     }
//     std::cout << "\nPress Enter to exit...";
//     std::cin.get();
//     return 0;
// }

#include <iostream>
#include <cstdint>
#include <cstring>
#include <vector>
#include <cstdio>

using namespace std;

/* ================= SBOX ================= */
static const uint8_t SBOX[256] = {
0x63,0x7c,0x77,0x7b,0xf2,0x6b,0x6f,0xc5,0x30,0x01,0x67,0x2b,0xfe,0xd7,0xab,0x76,
0xca,0x82,0xc9,0x7d,0xfa,0x59,0x47,0xf0,0xad,0xd4,0xa2,0xaf,0x9c,0xa4,0x72,0xc0,
0xb7,0xfd,0x93,0x26,0x36,0x3f,0xf7,0xcc,0x34,0xa5,0xe5,0xf1,0x71,0xd8,0x31,0x15,
0x04,0xc7,0x23,0xc3,0x18,0x96,0x05,0x9a,0x07,0x12,0x80,0xe2,0xeb,0x27,0xb2,0x75,
0x09,0x83,0x2c,0x1a,0x1b,0x6e,0x5a,0xa0,0x52,0x3b,0xd6,0xb3,0x29,0xe3,0x2f,0x84,
0x53,0xd1,0x00,0xed,0x20,0xfc,0xb1,0x5b,0x6a,0xcb,0xbe,0x39,0x4a,0x4c,0x58,0xcf,
0xd0,0xef,0xaa,0xfb,0x43,0x4d,0x33,0x85,0x45,0xf9,0x02,0x7f,0x50,0x3c,0x9f,0xa8,
0x51,0xa3,0x40,0x8f,0x92,0x9d,0x38,0xf5,0xbc,0xb6,0xda,0x21,0x10,0xff,0xf3,0xd2,
0xcd,0x0c,0x13,0xec,0x5f,0x97,0x44,0x17,0xc4,0xa7,0x7e,0x3d,0x64,0x5d,0x19,0x73,
0x60,0x81,0x4f,0xdc,0x22,0x2a,0x90,0x88,0x46,0xee,0xb8,0x14,0xde,0x5e,0x0b,0xdb,
0xe0,0x32,0x3a,0x0a,0x49,0x06,0x24,0x5c,0xc2,0xd3,0xac,0x62,0x91,0x95,0xe4,0x79,
0xe7,0xc8,0x37,0x6d,0x8d,0xd5,0x4e,0xa9,0x6c,0x56,0xf4,0xea,0x65,0x7a,0xae,0x08,
0xba,0x78,0x25,0x2e,0x1c,0xa6,0xb4,0xc6,0xe8,0xdd,0x74,0x1f,0x4b,0xbd,0x8b,0x8a,
0x70,0x3e,0xb5,0x66,0x48,0x03,0xf6,0x0e,0x61,0x35,0x57,0xb9,0x86,0xc1,0x1d,0x9e,
0xe1,0xf8,0x98,0x11,0x69,0xd9,0x8e,0x94,0x9b,0x1e,0x87,0xe9,0xce,0x55,0x28,0xdf,
0x8c,0xa1,0x89,0x0d,0xbf,0xe6,0x42,0x68,0x41,0x99,0x2d,0x0f,0xb0,0x54,0xbb,0x16
};

uint8_t INV_SBOX[256];

/* ================= RCON ================= */
static const uint8_t RCON[11]={0,1,2,4,8,16,32,64,128,27,54};

/* ================= INIT ================= */
void initInv(){
    for(int i=0;i<256;i++)
        INV_SBOX[SBOX[i]]=i;
}

/* ================= UTIL ================= */
uint8_t xtime(uint8_t x){ return (x<<1)^((x>>7)*0x1b); }

uint8_t mul(uint8_t a,uint8_t b){
    uint8_t r=0;
    while(b){
        if(b&1) r^=a;
        a=xtime(a);
        b>>=1;
    }
    return r;
}

/* ================= AES CORE ================= */
void SubBytes(uint8_t s[4][4]){
    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++)
            s[i][j]=SBOX[s[i][j]];
}

void InvSubBytes(uint8_t s[4][4]){
    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++)
            s[i][j]=INV_SBOX[s[i][j]];
}

void ShiftRows(uint8_t s[4][4]){
    uint8_t t;

    t=s[1][0]; s[1][0]=s[1][1]; s[1][1]=s[1][2]; s[1][2]=s[1][3]; s[1][3]=t;

    swap(s[2][0],s[2][2]);
    swap(s[2][1],s[2][3]);

    t=s[3][3]; s[3][3]=s[3][2]; s[3][2]=s[3][1]; s[3][1]=s[3][0]; s[3][0]=t;
}

void InvShiftRows(uint8_t s[4][4]){
    uint8_t t;

    t=s[1][3]; s[1][3]=s[1][2]; s[1][2]=s[1][1]; s[1][1]=s[1][0]; s[1][0]=t;

    swap(s[2][0],s[2][2]);
    swap(s[2][1],s[2][3]);

    t=s[3][0]; s[3][0]=s[3][1]; s[3][1]=s[3][2]; s[3][2]=s[3][3]; s[3][3]=t;
}

void MixColumns(uint8_t s[4][4]){
    for(int i=0;i<4;i++){
        uint8_t a=s[0][i],b=s[1][i],c=s[2][i],d=s[3][i];
        s[0][i]=xtime(a)^xtime(b)^b^c^d;
        s[1][i]=a^xtime(b)^xtime(c)^c^d;
        s[2][i]=a^b^xtime(c)^xtime(d)^d;
        s[3][i]=xtime(a)^a^b^c^xtime(d);
    }
}

void InvMixColumns(uint8_t s[4][4]){
    for(int i=0;i<4;i++){
        uint8_t a=s[0][i],b=s[1][i],c=s[2][i],d=s[3][i];
        s[0][i]=mul(a,14)^mul(b,11)^mul(c,13)^mul(d,9);
        s[1][i]=mul(a,9)^mul(b,14)^mul(c,11)^mul(d,13);
        s[2][i]=mul(a,13)^mul(b,9)^mul(c,14)^mul(d,11);
        s[3][i]=mul(a,11)^mul(b,13)^mul(c,9)^mul(d,14);
    }
}

void AddRoundKey(uint8_t s[4][4],uint8_t* k){
    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++)
            s[j][i]^=k[i*4+j];
}

/* ================= KEY EXPANSION ================= */
void KeyExpansion(uint8_t* key,uint8_t w[176]){
    int i=0;
    while(i<16) w[i]=key[i++];

    uint8_t temp[4];
    int r=1;

    while(i<176){
        for(int j=0;j<4;j++) temp[j]=w[i-4+j];

        if(i%16==0){
            uint8_t t=temp[0];
            for(int j=0;j<3;j++) temp[j]=temp[j+1];
            temp[3]=t;

            for(int j=0;j<4;j++) temp[j]=SBOX[temp[j]];
            temp[0]^=RCON[r++];
        }

        for(int j=0;j<4;j++)
            w[i]=w[i-16]^temp[j], i++;
    }
}

/* ================= AES ================= */
void Encrypt(uint8_t in[16],uint8_t out[16],uint8_t key[16]){
    uint8_t s[4][4],w[176];
    KeyExpansion(key,w);

    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++)
            s[j][i]=in[i*4+j];

    AddRoundKey(s,w);

    for(int r=1;r<=9;r++){
        SubBytes(s);
        ShiftRows(s);
        MixColumns(s);
        AddRoundKey(s,w+r*16);
    }

    SubBytes(s);
    ShiftRows(s);
    AddRoundKey(s,w+160);

    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++)
            out[i*4+j]=s[j][i];
}

void Decrypt(uint8_t in[16],uint8_t out[16],uint8_t key[16]){
    uint8_t s[4][4],w[176];
    KeyExpansion(key,w);

    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++)
            s[j][i]=in[i*4+j];

    AddRoundKey(s,w+160);

    for(int r=9;r>=1;r--){
        InvShiftRows(s);
        InvSubBytes(s);
        AddRoundKey(s,w+r*16);
        InvMixColumns(s);
    }

    InvShiftRows(s);
    InvSubBytes(s);
    AddRoundKey(s,w);

    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++)
            out[i*4+j]=s[j][i];
}

/* ================= PKCS7 ================= */
vector<uint8_t> pad(string s){
    vector<uint8_t>d(s.begin(),s.end());
    int p=16-(d.size()%16);
    if(p==0)p=16;
    for(int i=0;i<p;i++)d.push_back(p);
    return d;
}

string unpad(vector<uint8_t>d){
    int p=d.back();
    return string(d.begin(),d.end()-p);
}

/* ================= HEX ================= */
uint8_t hexVal(char c){
    if(c>='0'&&c<='9') return c-'0';
    if(c>='a'&&c<='f') return c-'a'+10;
    if(c>='A'&&c<='F') return c-'A'+10;
    return 0;
}

vector<uint8_t> hexToBytes(string s){
    vector<uint8_t> out;
    for(size_t i=0;i<s.size();i+=3){
        uint8_t b=(hexVal(s[i])<<4)|hexVal(s[i+1]);
        out.push_back(b);
    }
    return out;
}

/* ================= MAIN ================= */
int main(){
    initInv();

    uint8_t key[16]={0x2b,0x7e,0x15,0x16,0x28,0xae,0xd2,0xa6,
                     0xab,0xf7,0x15,0x88,0x09,0xcf,0x4f,0x3c};

    string input;
    int mode;

    while(true){
        cout<<"\n1 Encrypt | 2 Decrypt | Enter exit\nChoice: ";
        getline(cin,input);
        if(input.empty()) break;

        mode=stoi(input);

        cout<<"Text: ";
        getline(cin,input);
        if(input.empty()) break;

        if(mode==1){
            auto data=pad(input);

            cout<<"Encrypted:\n";
            string hexout="";

            for(size_t i=0;i<data.size();i+=16){
                uint8_t in[16],out[16];

                for(int j=0;j<16;j++)
                    in[j]=data[i+j];

                Encrypt(in,out,key);

                for(int j=0;j<16;j++){
                    char buf[4];
                    sprintf(buf,"%02x ",out[j]);
                    cout<<buf;
                }
                cout<<"\n";
            }
        }
        else{
            vector<uint8_t> data=hexToBytes(input);

            cout<<"Decrypted:\n";

            for(size_t i=0;i<data.size();i+=16){
                uint8_t in[16],out[16];

                for(int j=0;j<16;j++)
                    in[j]=data[i+j];

                Decrypt(in,out,key);

                for(int j=0;j<16;j++)
                    cout<<(char)out[j];
            }
            cout<<"\n";
        }
    }

    cout<<"Exit\n";
}


