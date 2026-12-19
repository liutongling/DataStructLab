//
// Created by liutongling on 2026/10/9.
//

#include <stdio.h>
#include <stdlib.h>

int BF_Str(char a[],int l1,char b[],int l2)
{
    int i = 0;
    int j = 0;

    while (j<l2 && i< l1)
    {
        if (a[i] == b[j])
        {
            i++;
            j++;
        }else
        {
            i = i - j + 1;
            j = 0;
        }
    }
    return j>=l2?i-j:-1;
}

int next_bf(char a[],int arr[],int len)
{
    for (int i = 1; i < len; i++)
    {
        for (int j = i; j > 0; j--)
        {
            int x=0; int y=i-j+1;
            int falg = 0;
            while (x<j)
            {
                if (a[y]==a[x])
                {
                    x++;j++;
                }else
                {
                    falg = 1;
                    break;
                }
            }
            //arr[i] = falg==0?j:0;
            if (falg==0)
            {
                arr[i] = j;
                break;
            }
        }
    }


}

int NextFunction(char str[],int arr[],int len)
{
    arr[0] = 0;
    int i = 1;
    int j = 0;
    while (i<len)
    {
        if (str[i] == str[j])
        {
            j++;arr[i]=j;i++;
        }else
        {
            if (j==0)
            {
                arr[i] = 0;i++;
            }else
            {
                j = arr[j-1];
            }

        }
    }
}

int NextFunction_Pro(char str[],int arr[],int len)
{
    arr[0] = 0;
    int i = 1;
    int j = 0;
    while (i<len)
    {
        if (str[i] == str[j])
        {

            if (i+1==len || str[i+1] != str[j+1] ) //因为下次
            {
                arr[i] = j+1;
            }else if (str[i+1] == str[j+1]) // 因为下次是匹配的，所以当失配的时候就可以往前回退了
            {
                arr[i] = arr[j];
            }
            i++;
            j++;
        }else
        {
            if (j==0)
            {
                arr[i] = 0;
                i++;
            }else
            {
                j = arr[j-1];
            }

        }
    }
}

void get_nextVal(char T[],int nextval[],int len)
{
    int i = 1;
    int j = 0;
    while( i<len){
          if(j==0 || T[i] == T[j])
          {
                ++i; ++j;
                if(T[i] != T[j])   nextval[i] = j;
                else  nextval[i] = nextval[j];
          }
          else  j = nextval[j];
     }

}
int KMP_Str(char s[],int l1,char a[],int len)
{
    int *arr = (int*)malloc(len*sizeof(int));
    for(int i=0;i<len;i++)
        arr[i] = 0;
    //get_nextVal(a,arr,len+1);
    NextFunction_Pro(a,arr,len);
    for (int i=0;i<len;i++)
        printf("%d ",arr[i]);
    printf("\n");
    int i=0;
    int j=0;
    while (i<l1 && j<len)
    {
        if (s[i] == a[j])
        {
            i++;
            j++;
        }else
        {
            if (j==0)
            {
                i++;
            }else
            {
                j = arr[j-1];
            }
        }
    }
    if (j>=len)
    {
        return i-j;
    }
    return -1;
}
void TestPatternStr()
{
    char a[]={"ABCAABCABD"};
    char b[]={"ABCABD"};

    //int res =BF_Str(a,12,b,4);
    int res = KMP_Str(a,10,b,6);
    printf("%d",res);
}