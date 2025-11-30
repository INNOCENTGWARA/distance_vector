#include <stdio.h>

extern struct rtpkt
{
  int sourceid;
  int destid;
  int mincost[4];
};

extern int TRACE;
extern int YES;
extern int NO;
extern float clocktime;
void tolayer2(struct rtpkt packet);

#define INFINITY 999
#define NODES 4

struct distance_table
{
  int costs[4][4];
} dt2;

/* forward declaration */
void printdt2(struct distance_table *dtptr);

/* direct link costs for node 2: 2–0=3, 2–1=1, 2–2=0, 2–3=2 */
int linkcost2[NODES] = {3, 1, 0, 2};

void send_distance_vector2(void)
{
  int i, j;
  int mincost[NODES];

  for (i = 0; i < NODES; i++)
  {
    int min = INFINITY;
    for (j = 0; j < NODES; j++)
    {
      if (dt2.costs[i][j] < min)
        min = dt2.costs[i][j];
    }
    mincost[i] = min;
  }

  for (i = 0; i < NODES; i++)
  {
    if (i == 2)
      continue;
    if (linkcost2[i] == INFINITY)
      continue;

    struct rtpkt pkt;
    pkt.sourceid = 2;
    pkt.destid = i;
    for (j = 0; j < NODES; j++)
      pkt.mincost[j] = mincost[j];

    printf("Node 2 at time %.3f sends DV to node %d: [", clocktime, i);
    for (j = 0; j < NODES; j++)
      printf(" %d", mincost[j]);
    printf(" ]\n");

    tolayer2(pkt);
  }
}

void rtinit2(void)
{
  printf("rtinit2() called at time %.3f\n", clocktime);

  int i, j;

  for (i = 0; i < NODES; i++)
    for (j = 0; j < NODES; j++)
      dt2.costs[i][j] = INFINITY;

  for (i = 0; i < NODES; i++)
    dt2.costs[i][2] = linkcost2[i];

  printf("Node 2 initial distance table:\n");
  printdt2(&dt2);

  send_distance_vector2();
}

void rtupdate2(struct rtpkt *rcvdpkt)
{
  int i;
  int source = rcvdpkt->sourceid;
  int updated = 0;

  printf("\nrtupdate2() called at time %.3f from node %d\n",
         clocktime, source);

  int cost_to_neighbor = linkcost2[source];

  for (i = 0; i < NODES; i++)
  {
    int newcost = cost_to_neighbor + rcvdpkt->mincost[i];

    if (newcost < dt2.costs[i][source])
    {
      printf("Node 2: updating cost to %d via %d from %d to %d\n",
             i, source, dt2.costs[i][source], newcost);
      dt2.costs[i][source] = newcost;
      updated = 1;
    }
  }

  if (updated)
  {
    printf("Node 2 distance table updated:\n");
    printdt2(&dt2);
    send_distance_vector2();
  }
  else
  {
    printf("Node 2 distance table not changed.\n");
  }
}

void printdt2(struct distance_table *dtptr)
{
  printf("                via     \n");
  printf("   D2 |    0     1    3 \n");
  printf("  ----|-----------------\n");
  printf("     0|  %3d   %3d   %3d\n", dtptr->costs[0][0],
         dtptr->costs[0][1], dtptr->costs[0][3]);
  printf("dest 1|  %3d   %3d   %3d\n", dtptr->costs[1][0],
         dtptr->costs[1][1], dtptr->costs[1][3]);
  printf("     3|  %3d   %3d   %3d\n", dtptr->costs[3][0],
         dtptr->costs[3][1], dtptr->costs[3][3]);
}
