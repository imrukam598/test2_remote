#define MAXSIZE 100
#include<iostream>
using namespace std;
typedef struct BiTNode
{
	int data;
	struct BiTNode * Lchild, * Rchild;

}BiTNode,*BiTree;

typedef struct BNode
{
	int weight;
	struct BNode* left, * right;
}BNode, *BTree;
int result = 0;
int WPL(BTree B)
{
	if (B == NULL)
	{
		return 0;
	}
	WPLCount(B, 0);
	return result;
}

void WPLCount(BTree B, int degree)
{
	if (B->left == NULL && B->right == NULL)
	{
		result += B->weight * degree;
	}

	if (B->left != NULL)
	{
		WPLCount(B->left, degree + 1);
	}
	if(B->right != NULL)
	{
		WPLCount(B->right, degree + 1);
	}

}


//线索化结点
typedef struct ThreadNode
{
	int data;
	struct ThreadNode* lchild, * rchild;
	int ltag, rtag;
}ThreadNode,*ThreadTree;

void Visit(BiTree T)
{
	cout << T->data;
}

void Visit(ThreadTree T)
{
	cout << T->data;
}



int caller()//EBP:栈帧基址寄存器,ESP:栈顶指针寄存器,Intel 32 按字节编址，机器字长32位，PUSH是先压栈再减一，POP是先加一再出栈
{
	//ENTER指令：
	//PUSH EBP 把上一个栈的基址压入栈中
	//MOV EBP, ESP 让栈帧基址寄存器指向当前栈顶指针->>完成了切换栈帧的动作
	
	//SUB ESP, 24  被调用进程保存现场，并为新的栈帧分配大小为24B的基础空间(6个栈块)->>用于存放被调用进程的“非静态局部变量”
	/* MOV[EBP - 12], 125 在C语言中，越靠前定义的局部变量越靠近栈顶，三个局部变量 temp1，temp2，sum，每个都是INT型，占4B，
	所以temp1在基址指针的后3 * 4B = 12B处，temp2在8B处，sum在4B处*/
	int temp1 = 125;
	//MOV [EBP - 8], 80
	int temp2 = 80;
	//开始为add的调用做准备 caller将入口实参放到add可以访问到的地方：
	//MOV EAX, dword ptr [EBP - 8]
	//MOV [ESP - 4], EAX 以寄存器EAX为中介，将temp2的值放入add可以访问到的地方
	//MOV EAX, dword ptr [EBP - 12]
	//MOV [ESP], EAX 以寄存器EAX为中介，将temp1的值放入add可以访问到的地方，参数声明语句中，越靠近左侧的参数越接近栈顶
	//（1）P将入口参数（实参）放到Q能访问到的地方
	
 
	//CALL add call指令首先将下一条指令的地址压入栈中作为返回地址，然后无条件转移到add指令的汇编代码区 
	// （2）P将返回地址存到特定的地方，然后将控制权转移到Q
	

	//add指令的第一条指令就是ENTER指令，用于切换栈帧 
	//ENTER语句1： PUSH EBP 压入caller的基址寄存器值，相当于保存了调用者栈底的地址
	//ENTER语句2： MOV EBP, ESP 保存好基址寄存器的值后，即可移动它，将其移动到当前ESP的位置作为add的栈底基址寄存器，控制权移交给add
	int sum = add(temp1, temp2);
	//add保存通用寄存器的内容(保存现场)，x，y属于被调用的参数，add本身没有任何局部变量，所以无需分配空间，直接开始执行即可
	//add执行完毕
	//（3）Q保存P的现场，并为自己的非静态局部变量分配空间->>详见行39 
	 

	//MOV [EBP - 4], EAX 将add的返回值取到caller为sum分配好的栈帧中去
	//MOV EAX, dword ptr [EBP - 4] 将caller的返回值存入EAX中返回
	//LEAVE
	// LEAVE语句1：MOV ESP, EBP 此时EBP还在caller栈帧中的第一行，存储的是调用caller的函数的EBP
	// LEAVE语句2：POP EBP EBP指回了旧值，同时ESP指回了返回地址
	//（5）Q恢复P的现场，将返回结果放到P能访问到的地方，并释放局部变量所占空间

	//RET 从ESP处取得返回地址送交给IP，无条件转移到此地址执行
	//（6）Q取出返回地址，将控制转移到P



	return sum;
}
int add(int x, int y)
{
	//MOV EAX, dword ptr [EBP + 12] 将EBP上方提前准备好的调用参数传入寄存器
	//MOV EDX, dword ptr [EBP + 8]
	//LEA EAX, [EAX + EDX] 执行EAX的内容+EDX的内容
	//（4）执行过程Q

	//开始结束指令
	//x+y的结果就一直保存在EAX中
	
	//RET 

	return x + y;
}

//先序遍历
void PreOrder(BiTree T)
{
	if (T != NULL)
	{
		Visit(T);
		PreOrder(T->Lchild);
		PreOrder(T->Rchild);
	}
}

//中序遍历
void InOrder(BiTree T)
{
	if (T != NULL)
	{
		InOrder(T->Lchild);
		Visit(T);
		InOrder(T->Rchild);
	}
}

//后序遍历
void PostOrder(BiTree T)
{
	if (T != NULL)
	{
		PostOrder(T->Lchild);
		PostOrder(T->Rchild);
		Visit(T);
	}
}

//中序线索化
void InThread(ThreadTree& p, ThreadTree& Pre)//p指向当前结点，Pre指向p的前驱结点
{
	if (p != NULL)
	{
		InThread(p->lchild, Pre);//整体上是在中序遍历进行修改，只是把Visit函数修改成一个处理p和Pre指针的过程。
		if (p->lchild == NULL)//若p的左孩子指针为空，则说明无左孩子，根据左中右遍历顺序，下一个遍历的就是p结点。
		{
			p->ltag = 1;//Pre指向的结点为p的前继，将p的左指针指向Pre。
			p->lchild = Pre;
		}
		if (Pre != NULL && Pre->rchild == NULL)//若Pre为空则不指向任何结点，此时无需对Pre进行处理，否则修改Pre的后继指针指向p。
		{
			Pre->rtag = 1;
			Pre->rchild = p;
		}
		Pre = p;//无论上方两个if是否修改，都标志着一个结点的处理结束了，应修改Pre指针指向p，每个InThread函数共用Pre，但p会随着传参改变。
		InThread(p->rchild, Pre);
	}
}

//中序线索二叉树的构造
void CreateInThread(ThreadTree& T)
{
	ThreadTree Pre = NULL;
	if (T != NULL)
	{
		InThread(T, Pre);
		Pre->rtag = 1;
		Pre->rchild = NULL;//最后一个结点必无左右孩子，其左右指针都是线索，由于其孩子为空，会导致最后Pre=p，可以直接对Pre进行处理，让遍历序列尾部最后指空。
	}
}

//求中序线索二叉树中结点p在中序排列的后继

ThreadNode* NextNode(ThreadTree T)
{
	if (T->rtag == 0)
	{
		return FirstNode(T->rchild);
	}
	else
	{
		return T->rchild;
	}
}

//求中序线索二叉树的中序序列下的第一个结点
ThreadNode* FirstNode(ThreadTree T)
{
	while(T->ltag != 1)
	{
		T = T->lchild;
	}

	return T;
}


//中序线索二叉树遍历
void Inorder(ThreadTree T)
{
	for (ThreadNode* p = FirstNode(T); p != NULL; p = NextNode(p))
	{
		Visit(p);
	}
}

//二叉排序树的构造
void Creat_BST(BiTree& T, int str[], int n)
{
	T = NULL;//包含了对树的初始化 
	int i = 0;
	while (i < n)
	{
		BST_Insert(T, str[i]);//将str的数组数据转化为链式存储的树
		i++;
	}
}

//二叉排序树的查找
BiTNode* BST_Search(BiTree T, int key)
{
	while (T != NULL && T->data != key)
	{
		if (key < T->data)
		{
			T = T->Lchild;
		}
		else
		{
			T = T->Rchild;
		}
	}

	return T;
}

//二叉排序树的插入，*插入的一定是叶结点
bool BST_Insert(BiTree& T, int key)
{
	if (T == NULL)//树空时，直接创建树根插入
	{
		T = (BiTree)malloc(sizeof(BiTNode));
		T->data = key;
		T->Lchild = T->Rchild = NULL;

		return true;
	}
	else if (key == T->data)//树中存在相同关键字结点，插入失败
	{
		return false;
	}
	else if (key > T->data)//关键字大于当前根结点，插入右子树
	{
		return BST_Insert(T->Rchild, key);
	}
	else//关键字小于当前根结点，插入左子树
	{
		return BST_Insert(T->Lchild, key);
	}
}


int main(void)
{
	

	return 0;
}