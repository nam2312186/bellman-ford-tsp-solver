#include"bellman.h"

void BF(int graph[][20], int numV, char start, int BFValue[], int BFPre[])
{
	int pre[20];
	int st = start - 'A';
	if (BFValue[st] == -1)
	{
		for (int i = 0;i < numV;i++)
		{
			pre[i] = BFValue[i];
		}
		for (int i = 0;i < numV;i++)
		{
			if (i == st)
			{
				BFValue[i] = 0;
			}
			else
			{
				BFValue[i] = 100000;
			}

		}
	}
	for (int i = 0;i < numV;i++)
	{
	 if(BFValue[i]==-1&&i!=st) BFValue[i]=100000;
	}

	for (int i = 0;i < numV;i++)
	{
		pre[i] = BFValue[i];
	}

	for (int i = 0;i < numV;i++)
	{
		
			for (int j = 0;j < numV;j++)
			{
				if (pre[j] != 100000)
				{

					if (graph[j][i] + pre[j] < BFValue[i]&&graph[j][i]!=0)
					{
						BFValue[i] = graph[j][i] + pre[j];
						BFPre[i] = j;
					}
				}
			}
	   if(BFValue[i]==100000&&i!=st) BFValue[i]=-1;
	}
}

string BF_Path(int graph[][20], int numV, char start, char finish)
{

	if (start == finish)
	{
		string a = "";
		a.push_back(start);
		return a;
	}

	int BFValue[20];
	int BFPre[20];

	for (int i = 0;i < numV;i++) {
		BFValue[i] = -1;
		BFPre[i] = -1;
	}
	for (int i = 0;i < numV - 1;i++)
	{
		BF(graph, numV, start, BFValue, BFPre);
	}

	int st = start - 'A';
	int fs = finish - 'A';

	string a = "";

	a.push_back(finish);
	a += " ";
	int i = fs;
	int j;
	while (i != st)
	{
		 if(BFPre[i]+'A'<'A'||BFPre[i]+'A'>'Z') 
        {
            a="";
            break;
        }
		j = BFPre[i];
		char tmp = j + 'A';
		a.push_back(tmp);
		a += " ";
		i = j;
	}
	a.pop_back();
	reverse(a.begin(), a.end());
	return a;

}