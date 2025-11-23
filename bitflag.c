#include<stdio.h>
#include<string.h>

#define size 100
#define flag "01111110"


void bitdestuffing(char dedata[],char received[])
{
    int count=0,i,j=0;
    for(i=0;received[i]!='\0';i++)
    {
        if(received[i]=='1') 
        {
            count+=1;
            dedata[j++]=received[i];
        }
        else
        {
            if(count==5)
            {
                count=0;
                continue;
            }
            else
            {
                count=0;
                dedata[j++]=received[i];
            }
        }
    }
    dedata[j]='\0';

    printf("destuffed data : %s\n",dedata);

}

void bitstuffing(char actdata[],char stdata[])
{
    int count=0,i,j=0;
    for(i=0;actdata[i]!='\0';i++)
    {
        if(actdata[i]=='1') 
        {
            count+=1;
            stdata[j++]=actdata[i];
            if(count==5)
            {
                stdata[j++]='0';
                count=0;
            }
        }
        else
        {
            count=0;
            stdata[j++]=actdata[i];
        }
    }
    stdata[j]='\0';

    printf("stuffed data : %s\n",stdata);

} 

int main()
{
    int i;
    char actdata[size], stdata[2*size], dedata[size], frame[2*size +20], received[2*size +20];
    printf("Enter data : ");
    scanf("%s",actdata);

    bitstuffing(actdata,stdata);

    strcpy(frame,flag);
    strcat(frame,stdata);
    strcat(frame,flag);

    printf("Whole data to be sent : %s\n",frame);

    // Extract stuffed data from the frame (remove flags)
    int flagLen = strlen(flag);
    int dataLen = strlen(frame) - 2 * flagLen;
    strncpy(received, frame + flagLen, dataLen);//This line copies only the data portion (excluding both flags) into the variable received.(0+8)
    received[dataLen] = '\0';  // Ensure null termination

    bitdestuffing(dedata,received);

    return 0;
}

