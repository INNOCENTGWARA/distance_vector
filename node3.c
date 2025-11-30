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
} dt3;

/* forward declaration */
void printdt3(struct distance_table *dtptr);

/* direct link costs for node 3: 3–0=7, 3–1=999, 3–2=2, 3–3=0 */
int linkcost3[NODES] = {7, INFINITY, 2, 0};

void send_distance_vector3(void)
{
  int i, j;
  int mincost[NODES];

  for (i = 0; i < NODES; i++)
  {
    int min = INFINITY;
    for (j = 0; j < NODES; j++)
    {
      if (dt3.costs[i][j] < min)
        min = dt3.costs[i][j];
    }
    mincost[i] = min;
  }

  for (i = 0; i < NODES; i++)
  {
    if (i == 3)
      continue;
    if (linkcost3[i] == INFINITY)
      continue;

    struct rtpkt pkt;
    pkt.sourceid = 3;
    pkt.destid = i;
    for (j = 0; j < NODES; j++)
      pkt.mincost[j] = mincost[j];

    printf("Node 3 at time %.3f sends DV to node %d: [", clocktime, i);
    for (j = 0; j < NODES; j++)
      printf(" %d", mincost[j]);
    printf(" ]\n");

    tolayer2(pkt);
  }
}

void rtinit3(void)
{
  printf("rtinit3() called at time %.3f\n", clocktime);

  int i, j;

  for (i = 0; i < NODES; i++)
    for (j = 0; j < NODES; j++)
      dt3.costs[i][j] = INFINITY;

  for (i = 0; i < NODES; i++)
    dt3.costs[i][3] = linkcost3[i];

  printf("Node 3 initial distance table:\n");
  printdt3(&dt3);

  send_distance_vector3();
}

void rtupdate3(struct rtpkt *rcvdpkt)
{
  int i;
  int source = rcvdpkt->sourceid;
  int updated = 0;

  printf("\nrtupdate3() called at time %.3f from node %d\n",
         clocktime, source);

  int cost_to_neighbor = linkcost3[source];

  for (i = 0; i < NODES; i++)
  {
    int newcost = cost_to_neighbor + rcvdpkt->mincost[i];

    if (newcost < dt3.costs[i][source])
    {
      printf("Node 3: updating cost to %d via %d from %d to %d\n",
             i, source, dt3.costs[i][source], newcost);
      dt3.costs[i][source] = newcost;
      updated = 1;
    }
  }

  if (updated)
  {
    printf("Node 3 distance table updated:\n");
    printdt3(&dt3);
    send_distance_vector3();
  }
  else
  {
    printf("Node 3 distance table not changed.\n");
  }
}

void printdt3(struct distance_table *dtptr)
{
  printf("                via     \n");
  printf("   D3 |    0     1    2 \n");
  printf("  ----|-----------------\n");
  printf("     0|  %3d   %3d   %3d\n", dtptr->costs[0][0],
         dtptr->costs[0][1], dtptr->costs[0][2]);
  printf("dest 1|  %3d   %3d   %3d\n", dtptr->costs[1][0],
         dtptr->costs[1][1], dtptr->costs[1][2]);
  printf("     2|  %3d   %3d   %3d\n", dtptr->costs[2][0],
         dtptr->costs[2][1], dtptr->costs[2][2]);
}
