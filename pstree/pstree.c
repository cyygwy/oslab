#include<stdio.h>
#include<stdlib.h>
#include<string.h>


void printusg()
{
    printf("usage: -p -n -V\n");
    return;
}
int main(int argc,char *argv[])
{
    int showpids=0;
    int numsort=0;
    for(int i=1;i<argc;i++)
    {
        char *tmp=argv[i];
        if(strcmp(tmp,"-p")==0 || strcmp(tmp,"--show-pids")==0)
        {
            showpids=1;

        }
        else if(strcmp(tmp,"-n")==0 || strcmp(tmp,"--numeric-sort")==0)
        {
            numsort=1;

        }
        else if(strcmp(tmp,"-V")==0 || strcmp(tmp,"--version")==0)
        {
            printf("pstree version 0.1\n");
            return 0;
        }
        else
        {
            printusg();
            return 1;
        }

    }

}