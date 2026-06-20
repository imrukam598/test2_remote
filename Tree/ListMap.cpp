#define MaxVertexNum 100 //图中顶点数目最大值
#include<iostream>
using namespace std;
typedef struct ArcNode
{
	int adjvex;//v结点链表上弧链接的另一端w结点
	struct ArcNode* nextarc;
}ArcNode;

typedef struct VNode
{
	int data;
	ArcNode* firstarc;
}VNode,AdjList[MaxVertexNum];

typedef struct
{
	AdjList vertices;
	int vexnum, arcnum;
}ALGraph;

bool visited[MaxVertexNum];//标记数组

typedef struct Quene
{

}Quene;

void visit(int i)
{
	
}

void InitQuene(Quene& Q)
{

}

void EnQuene(Quene& Q, int i)//入队
{

}

bool IsEmpty(Quene& Q)
{
	return true;
}

bool DeQuene(Quene& Q, int &v)
{


	return true;
}

int FirstNeighbor(ALGraph G, int v)
{
	ArcNode* p = G.vertices[v].firstarc;
	if (p != NULL)
	{
		return p->adjvex;
	}
	else
	{
		return -1;
	}
}

int NextNeighbor(ALGraph G, int v, int w)//寻找邻接表中w结点后面的那个与v连接的边
{
	ArcNode* p = G.vertices[v].firstarc;
	while (p != NULL)
	{
		if (p->adjvex == w)
		{
			return p->nextarc->adjvex;
		}
		p = p->nextarc;
	}

	return -1;
}

//广度优先遍历BFS
void BFSTraverse(ALGraph G,int v,Quene &Q)
{
	visit(v);
	visited[v] = true;
	EnQuene(Q, v);
	while (!IsEmpty(Q))
	{
		DeQuene(Q,v);
		for (int w = FirstNeighbor(G, v); w >= 0; w = NextNeighbor(G, v, w))
		{
			if (!visited[w])
			{
				visit(w);
				visited[w] = true;
				EnQuene(Q, w);
			}
		}
	}
}

void BFS(ALGraph G, int v,Quene &Q)
{
	for (int i = 0; i < G.vexnum; i++)
	{
		visited[i] = false;
	}

	InitQuene(Q);

	for (int i = 0; i < G.vexnum; i++)
	{
		if (!visited[i])
		{
			BFSTraverse(G, i, Q);
		}
	}
}

void DFSTraverse(ALGraph G, int i)
{
	visit(i);
	visited[i] = true;
	for (int w = FirstNeighbor(G, i); ; w = NextNeighbor(G, i, w))
	{
		if (!visited[w])
		{
			DFSTraverse(G, w);
		}
	}
}

void DFS(ALGraph G)
{
	for (int i = 0; i < G.vexnum; i++)
	{
		visited[i] = false;
	}

	for (int v = 0; v < G.vexnum; v++)
	{
		DFSTraverse(G, v);
	}
}


int main(void)
{



	return 0;
}