#include<stdio.h>
#include<string.h>
#define size 10

void senderside(int n,char data[],char gen[],int rem[],char quo[]){
    int i=0,genindex=0,a=0;
    char dup[size]=data[];
    int dupindex=0;
    while(data[i]=='\0'){
        if(dup[dupindex]==gen[genindex]){
            strcat(quo,"1");
            strcat(dup[],dup[]*1);
        }
        else{
            strcat(qup,"0");
            strcat(dup[],dup[]*0);
        }
        for(int k=0;k<n;k++){
            if(dup[dupindex]==gen[genindex]){
                rem[a]=0;
            }
            else{
                rem[a]=1;
            }
            a++;
            dupindex++;
            genindex++;
        }
        
    }
}

int main(){
    char gen[size],data[size],rem[size],quo[size];
    int n,i;

        
    printf("Enter no.of bits of generator :");
    scanf("%d",&n);
    getchar();//consumes left over \n by scanf

    printf("Enter generator value :");
    gets(gen);

    printf("Enter data bits : ");
    gets(data);

    for(i=0;i<n-1;i++){
        strcat(data,"0");
    }

    senderside(n,data,gen,rem,quo);

    printf("%s %s",gen,data);
}