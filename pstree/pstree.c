#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>

static int read_comm(pid_t pid, char *buf, size_t size)
{
    char addr[256];
    snprintf(addr,sizeof(addr),"/proc/%d/comm",pid);
    FILE *f=fopen(addr,"r");
    if(!f)
    {
        return -1;
    }
    
    if(fgets(buf,size,f)==NULL)
    {
        fclose(f);
        return -1;
    }
    buf[strcspn(buf,"\n")]='\0';
    fclose(f);
    return 0;
    
}

static int read_ppid(pid_t pid, pid_t *ppid_out)
{
char addr[256];
    snprintf(addr,sizeof(addr),"/proc/%d/stat",pid);
    FILE *f=fopen(addr,"r");
    if(!f)
    {
        return -1;
    }
    char line[1024];
    if(fgets(line,sizeof(line),f)==NULL)
    {
        fclose(f);
        return -1;
    }
    char* p=strrchr(line,')');
    if(p==NULL)
    {
        fclose(f);
        return -1;
    }
    *ppid_out=atoi(p+4);
    fclose(f);
    return 0;
}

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
    
    char buff[256];
    int ppid=0;
    read_comm(getpid(),buff,256);
    read_ppid(getpid(),&ppid);
    printf("%s\n%d\n",buff,ppid);



}