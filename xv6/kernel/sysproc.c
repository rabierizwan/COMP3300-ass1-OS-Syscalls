#include "types.h"
#include "x86.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"
#include "procinfo.h"

// needed for sys_procinfo 
extern int getprocinfo(int, struct procinfo_t *); 


int
sys_fork(void)
{
  return fork();
}

int
sys_exit(void)
{
  exit();
  return 0;  // not reached
}

int
sys_wait(void)
{
  return wait();
}

int
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

int
sys_getpid(void)
{
  return myproc()->pid;
}

int
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

int
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

// return how many clock tick interrupts have occurred
// since start.
int
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

// new syscalls

// shutdown the system
int 
sys_halt(void)
{
  outw(0x604, 0x2000);

  return 0; // never reached if shutdown successful
}

// TODO: implement this as part of assignment
int sys_trace(void)
{
  int mask;
  // cprintf("systrace in sysproc.c \n");
  if(argint(0, &mask) < 0)
    return -1;
  myproc()->tmask = mask;
  return 0; // TODO: modify this 
}

// TODO: implement this as part of assignment
int sys_procinfo(void)
{
  int no_entries;
  struct procinfo_t *pinfo;

  if (argint(0, &no_entries) < 0 || argptr(1, (void*)&pinfo, sizeof(*pinfo) < 0))
    return -1;
  
  return getprocinfo(no_entries, pinfo);
}