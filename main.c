#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define BITS 8000

uint8_t* init(uint64_t bits);
bool peekbit(uint8_t* arr,uint64_t target);
void setb(uint8_t* arr,uint64_t address);
void displayResult(uint8_t* arr);
bool isprime(uint64_t  n);

int main()
{
    uint8_t* arr;
    arr=init(BITS);
    for(uint64_t i=2;i<BITS;i++)
    {
        if(isprime(i))
        {
            setb(arr,i);
        }
    }
    displayResult(arr);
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
    for(uint64_t i=0;i<BITS;i++)
        {
            if(peekbit(arr,i))
            {
                fprintf(fp,",%llu ",i);
            }
            if(!i%1000 && i)fprintf(fp,"\n");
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