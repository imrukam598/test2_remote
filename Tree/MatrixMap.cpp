#define MAXVERTEXNUM 100
#include <iostream>
using namespace std;
typedef char VertexType;
typedef int EdgeType;
typedef struct
{
	VertexType vex[MAXVERTEXNUM];//图的最大顶点数数组
	EdgeType edge[MAXVERTEXNUM][MAXVERTEXNUM];//图的最大边数数组
	int vexnum, arcnum;//图的当前顶点数和边数
}MGraph;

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

bool DeQuene(Quene& Q, int& v)
{


	return true;
}

bool visited[MAXVERTEXNUM];

void BFS(MGraph G, int i,Quene& Q)
{
	visit(i);
	visited[i] = true;
	EnQuene(Q, i);
	while (!IsEmpty(Q))
	{
		DeQuene(Q, i);
		for (int w = 0; w < G.vexnum; w++)
		{
			if (G.edge[i][w] == 1 && visited[w] == false)
			{
				visit(w);
				visited[w] = true;
				EnQuene(Q, w);
			}
		}
	}
}


void DFS(MGraph G,int i)
{
	visit(i);
	visited[i] = true;
	for (int v = 0; v < G.vexnum; v++)
	{
		if (G.edge[i][v] == 1 && visited[v] == false)
		{
			DFS(G, v);
		}
	}
}



int main(void)
{


	return 0;
}