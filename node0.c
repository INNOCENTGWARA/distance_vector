#include <stdio.h>

/* routing packet structure (already defined in distance_vector.c) */
extern struct rtpkt
{
  int sourceid;   /* id of sending router sending this pkt */
  int destid;     /* id of router to which pkt being sent
                     (must be an immediate neighbor) */
  int mincost[4]; /* min cost to node 0 ... 3 */
};

extern int TRACE;
extern int YES;
extern int NO;
extern float clocktime; /* defined in distance_vector.c */

/* function to send a packet into the simulator (defined in distance_vector.c) */
void tolayer2(struct rtpkt packet);

#define INFINITY 999
#define NODES 4

struct distance_table
{
  int costs[4][4];
} dt0;

/* forward declaration so we can call it before its definition */
void printdt0(struct distance_table *dtptr);

/* direct link costs from node 0 to 0,1,2,3 */
/* MUST match connectcosts[0][*] in distance_vector.c */
int linkcost0[NODES] = {0, 1, 3, 7};

/* --------------------------------------------------------- */
/* helper: send node 0's current distance vector to neighbors */
/* --------------------------------------------------------- */
void send_distance_vector0(void)
{
  int i, j;
  int mincost[NODES];

  /* 1. compute current min cost to each destination from dt0 */
  for (i = 0; i < NODES; i++)
  {
    int min = INFINITY;
    for (j = 0; j < NODES; j++)
    {
      if (dt0.costs[i][j] < min)
      {
        min = dt0.costs[i][j];
      }
    }
    mincost[i] = min;
  }

  /* 2. send distance vector to all directly connected neighbors */
  for (i = 0; i < NODES; i++)
  {
    if (i == 0)
      continue; /* don't send to self */
    if (linkcost0[i] == INFINITY)
      continue; /* not a neighbor */

    struct rtpkt pkt;
    pkt.sourceid = 0;
    pkt.destid = i;
    for (j = 0; j < NODES; j++)
    {
      pkt.mincost[j] = mincost[j];
    }

    printf("Node 0 at time %.3f sends DV to node %d: [", clocktime, i);
    for (j = 0; j < NODES; j++)
    {
      printf(" %d", mincost[j]);
    }
    printf(" ]\n");

    tolayer2(pkt);
  }
}

/* -------------------------------- */
/* initialization for node 0        */
/* -------------------------------- */
void rtinit0(void)
{
  printf("rtinit0() called at time %.3f\n", clocktime);

  int i, j;

  /* initialize all entries to INFINITY */
  for (i = 0; i < NODES; i++)
  {
    for (j = 0; j < NODES; j++)
    {
      dt0.costs[i][j] = INFINITY;
    }
  }

  /* direct link costs in column 0 (via self) */
  for (i = 0; i < NODES; i++)
  {
    dt0.costs[i][0] = linkcost0[i];
  }

  printf("Node 0 initial distance table:\n");
  printdt0(&dt0);

  /* send initial distance vector to neighbors */
  send_distance_vector0();
}

/* -------------------------------- */
/* update for node 0                */
/* -------------------------------- */
void rtupdate0(struct rtpkt *rcvdpkt)
{
  int i;
  int source = rcvdpkt->sourceid;
  int updated = 0;

  printf("\nrtupdate0() called at time %.3f from node %d\n",
         clocktime, source);

  int cost_to_neighbor = linkcost0[source];

  /* for each destination i, see if going via 'source' is cheaper */
  for (i = 0; i < NODES; i++)
  {
    int newcost = cost_to_neighbor + rcvdpkt->mincost[i];

    if (newcost < dt0.costs[i][source])
    {
      printf("Node 0: updating cost to %d via %d from %d to %d\n",
             i, source, dt0.costs[i][source], newcost);
      dt0.costs[i][source] = newcost;
      updated = 1;
    }
  }

  if (updated)
  {
    printf("Node 0 distance table updated:\n");
    printdt0(&dt0);
    send_distance_vector0();
  }
  else
  {
    printf("Node 0 distance table not changed.\n");
  }
}

/* pretty-print the distance table (given by the assignment) */
void printdt0(struct distance_table *dtptr)
{
  printf("                via     \n");
  printf("   D0 |    1     2    3 \n");
  printf("  ----|-----------------\n");
  printf("     1|  %3d   %3d   %3d\n", dtptr->costs[1][1],
         dtptr->costs[1][2], dtptr->costs[1][3]);
  printf("dest 2|  %3d   %3d   %3d\n", dtptr->costs[2][1],
         dtptr->costs[2][2], dtptr->costs[2][3]);
  printf("     3|  %3d   %3d   %3d\n", dtptr->costs[3][1],
         dtptr->costs[3][2], dtptr->costs[3][3]);
}

void linkhandler0(int linkid, int newcost)
{
  /* optional: handle dynamic link cost changes for node 0 */
}
