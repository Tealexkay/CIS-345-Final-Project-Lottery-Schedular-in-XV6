#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "user/user.h"
#include "kernel/pstat.h"

int
main(void)
{
struct pstat ps;
int pid1, pid2, pid3;
int i;

pid1 = fork();
if(pid1 == 0){
settickets(60);
for(;;);
}

pid2 = fork();
if(pid2 == 0){
settickets(40);
for(;;);
}

pid3 = fork();
if(pid3 == 0){
settickets(20);
for(;;);
}

for(i = 0; i < 1000000000; i++);

if(getpinfo(&ps) < 0){
printf("getpinfo failed\n");
kill(pid1);
kill(pid2);
kill(pid3);
wait(0);
wait(0);
wait(0);
exit(1);
}

printf("PID\tTickets\tTicks\n");
for(i = 0; i < NPROC; i++){
if(ps.pid[i] == pid1 || ps.pid[i] == pid2 || ps.pid[i] == pid3)
printf("%d\t%d\t%d\n", ps.pid[i], ps.tickets[i], ps.ticks[i]);
}

kill(pid1);
kill(pid2);
kill(pid3);

wait(0);
wait(0);
wait(0);

exit(0);
}

