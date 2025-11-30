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
} dt1;

/* forward declaration */
void printdt1(struct distance_table *dtptr);

/* direct link costs for node 1: 1–0=1, 1–1=0, 1–2=1, 1–3=999 */
int linkcost1[NODES] = {1, 0, 1, INFINITY};

void send_distance_vector1(void)
{
  int i, j;
  int mincost[NODES];

  /* compute min cost to each destination */
  for (i = 0; i < NODES; i++)
  {
    int min = INFINITY;
    for (j = 0; j < NODES; j++)
    {
      if (dt1.costs[i][j] < min)
        min = dt1.costs[i][j];
    }
    mincost[i] = min;
  }

  /* send to directly connected neighbors (0 and 2) */
  for (i = 0; i < NODES; i++)
  {
    if (i == 1)
      continue; /* not to self */
    if (linkcost1[i] == INFINITY)
      continue; /* not a neighbor */

    struct rtpkt pkt;
    pkt.sourceid = 1;
    pkt.destid = i;
    for (j = 0; j < NODES; j++)
      pkt.mincost[j] = mincost[j];

    printf("Node 1 at time %.3f sends DV to node %d: [", clocktime, i);
    for (j = 0; j < NODES; j++)
      printf(" %d", mincost[j]);
    printf(" ]\n");

    tolayer2(pkt);
  }
}

void rtinit1(void)
{
  printf("rtinit1() called at time %.3f\n", clocktime);

  int i, j;

  /* initialize to INFINITY */
  for (i = 0; i < NODES; i++)
    for (j = 0; j < NODES; j++)
      dt1.costs[i][j] = INFINITY;

  /* direct link costs in column “1” (via self) */
  for (i = 0; i < NODES; i++)
    dt1.costs[i][1] = linkcost1[i];

  printf("Node 1 initial distance table:\n");
  printdt1(&dt1);

  send_distance_vector1();
}

void rtupdate1(struct rtpkt *rcvdpkt)
{
  int i;
  int source = rcvdpkt->sourceid;
  int updated = 0;

  printf("\nrtupdate1() called at time %.3f from node %d\n",
         clocktime, source);

  int cost_to_neighbor = linkcost1[source];

  for (i = 0; i < NODES; i++)
  {
    int newcost = cost_to_neighbor + rcvdpkt->mincost[i];

    if (newcost < dt1.costs[i][source])
    {
      printf("Node 1: updating cost to %d via %d from %d to %d\n",
             i, source, dt1.costs[i][source], newcost);
      dt1.costs[i][source] = newcost;
      updated = 1;
    }
  }

  if (updated)
  {
    printf("Node 1 distance table updated:\n");
    printdt1(&dt1);
    send_distance_vector1();
  }
  else
  {
    printf("Node 1 distance table not changed.\n");
  }
}

void printdt1(struct distance_table *dtptr)
{
  printf("                via     \n");
  printf("   D1 |    0     2    3 \n");
  printf("  ----|-----------------\n");
  printf("     0|  %3d   %3d   %3d\n", dtptr->costs[0][0],
         dtptr->costs[0][2], dtptr->costs[0][3]);
  printf("dest 2|  %3d   %3d   %3d\n", dtptr->costs[2][0],
         dtptr->costs[2][2], dtptr->costs[2][3]);
  printf("     3|  %3d   %3d   %3d\n", dtptr->costs[3][0],
         dtptr->costs[3][2], dtptr->costs[3][3]);
}

void linkhandler1(int linkid, int newcost)
{
  /* you can leave this empty if you don't implement dynamic link changes */
}
