#include<stdio.h>

#define size 100


void receiver(int *data,int n)
{
    int count=0,dedata[size],i,j=0;
    for(i=0;i<n;i++)
    {
        if(data[i]==1) 
        {
            count+=1;
            dedata[j++]=data[i];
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
                dedata[j++]=data[i];
            }
        }
    }

    printf("destuffed data : \n");
    for(i=0;i<j;i++)
    {
        printf("%d",dedata[i]);
    }
    printf("\n");

}

void sender(int *data,int n)
{
    int count=0,stdata[size],i,j=0;
    for(i=0;i<n;i++)
    {
        if(data[i]==1) 
        {
            count+=1;
            stdata[j++]=data[i];
            if(count==5)
            {
                stdata[j++]=0;
                count=0;
            }
        }
        else
        {
            count=0;
            stdata[j++]=data[i];
        }
    } 

    printf("stuffed data : \n");
    for(i=0;i<j;i++)
    {
        printf("%d",stdata[i]);
    }
    printf("\n");

    receiver(stdata,j);
} 

int main()
{
    int n,i;
    printf("Enter no.of bits of data : ");
    scanf("%d",&n);
    int actdata[n];
    printf("Enter data : ");
    for(i=0;i<n;i++)
    {
        scanf("%d",&actdata[i]);
    }

    sender(actdata,n);
    return 0;
}

