#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<dirent.h>
#include<ctype.h>

struct proc {
    pid_t pid;
    pid_t ppid;
    char  comm[256];
    pid_t *children;
    int nchild;
};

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

static struct proc *collect_procs(int *count_out)
{
    int cnt=0;
    struct proc *all_pid;
    DIR *d=opendir("/proc");
    if(d==NULL)
    {
        return NULL;
    }
    struct dirent *de;
    while((de= readdir(d))!=NULL)
    {
        if(isdigit((de->d_name[0])))
        {
            cnt++;
        }
        else
        {
            continue;
        }

    }
    all_pid=(struct proc*)malloc(sizeof(struct proc)*cnt);
    if(all_pid==NULL)
    {
        closedir(d);
        return NULL;
    }
    rewinddir(d);
    int filled=0;
    while((de= readdir(d))!=NULL)
    {
        if(filled>=cnt)break;
        if(isdigit((de->d_name[0])))
        {
            int pid=atoi(de->d_name);
            all_pid[filled].pid=pid;
            if(read_comm(pid,all_pid[filled].comm,256)!=0) continue;
            if(read_ppid(pid,&all_pid[filled].ppid)!=0) continue;
            filled++;
        }
        else
        {
            continue;
        }

    }

    closedir(d);
    *count_out=filled;
    return all_pid;

}

static int find_proc(const struct proc *procs, size_t n, pid_t pid)
{
    for(int i=0;i<n;i++)
    {
        if(procs[i].pid==pid)
        {
            return i;
        }
    }
    return -1;
}

void buildtree(struct proc *procs,int n)
{
    for(int i=0;i<n;i++)
    {
        procs[i].nchild=0;
    }
    for(int j=0;j<n;j++)
    {
        int p=find_proc(procs,n,procs[j].ppid);
        if(p>=0)
        {
            procs[p].nchild+=1;
        }        
    }
    for(int i=0;i<n;i++)
    {
        procs[i].children=malloc(sizeof(pid_t)*procs[i].nchild);
        procs[i].nchild=0;
    }
    for(int j=0;j<n;j++)
    {
        int p=find_proc(procs,n,procs[j].ppid);
        if(p>=0)
        {
            procs[p].children[procs[p].nchild++]=procs[j].pid;
        }
    }
}
void printusg()
{
    printf("usage: -p -n -V\n");
    return;
}

static void print_subtree(const struct proc *procs, int n,int idx, 
    char*prefix, int is_last,int showpids)
{
    if(showpids==1)
    {
        printf("%s%s%s(%d)\n", prefix, is_last ? "`- " : "|- ", procs[idx].comm,procs[idx].pid);
    }
    else{
        printf("%s%s%s\n", prefix, is_last ? "`- " : "|- ", procs[idx].comm);
    }
    for(int i=0;i<procs[idx].nchild;i++)
    {
        char child_prefix[512];
        snprintf(child_prefix, sizeof child_prefix, "%s%s",
                prefix, is_last ? "   " : "|  ");

        int nextidx=find_proc(procs,n,procs[idx].children[i]);
        int tmplast= (i == procs[idx].nchild - 1);
        
        print_subtree(procs,n,nextidx,child_prefix,tmplast,showpids);
    } 
}
static int cmp_pid(const void*a,const void*b)
{
    pid_t pa=*(const pid_t*)a;
    pid_t pb=*(const pid_t*)b;
    return pa-pb;
}
static void sort_children(struct proc *procs, int n)
{
    for(int i=0;i<n;i++)
    {
        qsort(procs[i].children,procs[i].nchild,sizeof(pid_t),cmp_pid);
    }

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
    
    // char buff[256];
    // int ppid=0;
    // read_comm(getpid(),buff,256);
    // read_ppid(getpid(),&ppid);
    // printf("%s\n%d\n",buff,ppid);
    int pidnum=0;
    
    struct proc *all_pid=collect_procs(&pidnum);
    buildtree(all_pid,pidnum); 
    if(numsort==1)
    {
        sort_children(all_pid, pidnum);
    }
    char prefix[512]="  ";
    for(int i=0;i<pidnum;i++)
    {
        
        if(find_proc(all_pid,pidnum,all_pid[i].ppid)==-1)
        {
            if(showpids==1)printf("%s(%d)\n", all_pid[i].comm,all_pid[i].pid);
            else printf("%s\n", all_pid[i].comm);
            for(int k = 0 ;k<all_pid[i].nchild;k++)
            {
                int c=find_proc(all_pid,pidnum,all_pid[i].children[k]);
                if(c>=0)
                {
                    print_subtree(all_pid,pidnum,c,prefix,k == all_pid[i].nchild-1,showpids);
                }
            }            
        }        
    }

}