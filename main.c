#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define BITS 15000000000


typedef uint64_t big;

uint8_t* init(uint64_t bits);
bool peekbit(uint8_t* arr,uint64_t target);
void setb(uint8_t* arr,uint64_t address);
void displayResult(uint8_t* arr);
bool isprime(uint64_t  n);
void Esieve(uint8_t* arr);
uint64_t isqrt(uint64_t n);
void lastPrimes(uint8_t* arr,big target);

int main()
{
    uint8_t* arr;
    arr=init(BITS);
    Esieve(arr);
    // displayResult(arr);
    lastPrimes(arr,20);
}

//function to initialise the bit array
uint8_t* init(uint64_t bits)
{
    uint64_t n=(bits+7)/8;
    uint8_t* output=(uint8_t*) calloc(n,sizeof(uint8_t));
    return output;
}
//function to set a bit to 1
void setb(uint8_t* arr,uint64_t address)
{
    uint64_t byteInd=address>>3;
    uint8_t* byteAdd=arr+byteInd;
    int bitOffset=address%8;
    uint8_t toolByte=1;
    toolByte=toolByte<<bitOffset;
    *(byteAdd) = *(byteAdd) | toolByte;
}
//function to look at a bit
bool peekbit(uint8_t* arr,uint64_t target)
{
    uint64_t byteInd=target>>3;
    uint8_t byte=arr[byteInd];
    uint8_t bit_addy=1;
    bit_addy=bit_addy<<(target%8);
    if(byte & bit_addy)
    {
        return true;
    }
    return false;
}
//function to print all the primes
void displayResult(uint8_t* arr)
{
    FILE* fp=fopen("log.txt","w");
    big lastBit=BITS;
    for(big i=0;i<BITS;i++)
    {
        if(!peekbit(arr,i))
        {
            fprintf(fp,",%llu ",i);
        }
        if(!i%1000 && i)fprintf(fp,"\n");
    }
    fclose(fp);
}
//funciton to print last primes nu
void lastPrimes(uint8_t* arr,big target)
{
    FILE* fp=fopen("lastprimes.txt","w");
    fprintf(fp,"last primes: \n");
    big printed=0;
    big lastBit=BITS;
    while(printed<target)
    {
        while(peekbit(arr,--lastBit));
        printed++;
        fprintf(fp,"%llu : %llu\n",printed , lastBit);
    }
    fclose(fp);    
}
//temp functin to check if num is prime
bool isprime(uint64_t n)
{
    if(n==2 || n==3)return true;
    for(uint64_t i=2;i<=sqrt(n);i++)
    {
        if(!(n%i))return false;
    }
    return true;
}

void Esieve(uint8_t* arr)
{
    big currentPrime=2;
    uint64_t endPoint=isqrt(BITS);
    if(endPoint*endPoint < BITS)endPoint++;
    while(currentPrime<endPoint)
    {
        big cursor=2*currentPrime;
        while(cursor<BITS)
        {
            setb(arr,cursor);
            cursor+=currentPrime;
        }
        while(++currentPrime<BITS && peekbit(arr,currentPrime));
    }
}


uint64_t isqrt(uint64_t n) {
    uint64_t x = 0;
    uint64_t bit = 1ULL << 62; 

    while (bit > n)
        bit >>= 2;

    while (bit != 0) {
        if (n >= x + bit) {
            n -= x + bit;
            x = (x >> 1) + bit;
        } else {
            x >>= 1;
        }
        bit >>= 2;
    }
    return x;
}