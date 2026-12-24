#ifndef GRAPH_HPP
#define GRAPH_HPP

// Graph.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <thread>
#include <vector>
#include <limits>

#include "clsMyQueue.h"

using namespace std;

template <class T> class clsGraph
{
    public:
    
    class Node
    {
        public:
            T Data;
            int index;
            int in_degree;
    };

	private:

    /*Node* node1 = nullptr;
    Node* node2 = nullptr;*/

    int size = 0 , currentnodenum = 0;

    int** Edges;

    Node** DNodes; 

   /* void _Search(Node* node , T Data)
    {
        for (int i = 0; i < size; i++)
        {
            if (DNodes[i]->Data == Data)
            {
                node = DNodes[i];
                return;
            }
        }

    }*/

    //bool _CheckEdge(T Data1, T Data2)
    //{
    //    /*Node* node1 = Search(Data1);
    //    Node* node2 = Search(Data2);*/

    //    thread t1(&clsGraph::_Search, this, node1, Data1);
    //    thread t2(&clsGraph::_Search, this, node2, Data2);

    //    t1.join();
    //    t2.join();

    //    if (node1 == nullptr || node2 == nullptr)
    //        return false;

    //    return Edges[node1->index][node2->index] == 1;

    //}

public:

    clsGraph()
    {
        cin >> size;
        Edges = new int* [size];
        for (int i = 0; i < size; i++)
        {
            Edges[i] = new int[size];
            for (int j = 0; j < size; j++)
            {
                Edges[i][j] = 0;
            }
        }

        DNodes = new Node * [size]();

        return;
    }

    clsGraph(int Size)
    {
        size = Size;
        Edges = new int* [size];
        for (int i = 0; i < size; i++)
        {
            Edges[i] = new int[size];
            for (int j = 0; j < size; j++)
            {
                Edges[i][j] = 0;
            }
        }

        DNodes = new Node * [size]();

        return;
    }

    void InsertNode(T Data)
    {
        if (currentnodenum == size)
        {
            cout << "\nsize is full!\n";
            return;
        }

        Node* Pnode = new Node;
        Pnode->Data = Data;
        Pnode->index = currentnodenum;
        Pnode->in_degree = 0;

        DNodes[currentnodenum] = Pnode;

        currentnodenum++;

        return;
        
    }

    void InsertEdge(size_t Index1 , size_t Index2 , int Weight = 1)
    {
        if (Index1 >= size || Index2 >= size)
        {
            cout << "\nOut of Bounds\n";
            return;
        }
if (Edges[Index1][Index2] == 0)
{
DNodes[Index2]->in_degree++;
}
        Edges[Index1][Index2] = Weight;
        
        return;

    }

    bool CheckNode(T Data)
    {
        for (int i = 0; i < currentnodenum; i++)
        {
            if (DNodes[i]->Data == Data)
                return true;
        }

        return false;
    }
    
    int GetIndex(T Data)
    {
        Node* node = Search(Data);

        if (node)
        {
            return node->index;
        }

        return -1;
    }

    Node* Search(T Data)
    {
        for (int i = 0; i < size; i++)
        {
            if (DNodes[i]->Data == Data)
                return DNodes[i];
        }

        return nullptr;
    }

	int Get_Degree(T Data)
	{
		Node* node = Search(Data);

		if (!node)
		{
			return -1;
		}

		return node->in_degree;
	}

    bool CheckEdge(T Data1, T Data2)
    {
        Node* node1 = Search(Data1);
        Node* node2 = Search(Data2);

        if (node1 == nullptr || node2 == nullptr)
            return false;

        return Edges[node1->index][node2->index] != 0;

    }

    void PrintEdge(T Data1, T Data2)
    {
        Node* node1 = Search(Data1);
        Node* node2 = Search(Data2);

        if (node1 == nullptr || node2 == nullptr)
        {
            cout << "\nElement not found!\n";
            return;
        }
            
        cout << Edges[node1->index][node2->index] << endl;

        return; 
    }

    bool RemoveEdge(size_t Index1 , size_t Index2)
    {
        if (Index1 >= size || Index2 >= size)
        {
            cout << "\nOut of Bounds\n";
            return false;
        }

    if(Edges[Index1][Index2] != 0)
  {  
        Edges[Index1][Index2] = 0;
        DNodes[Index2]->in_degree--;

        return true;
}

return false;
    }

    bool CheckEdge(Node node1, Node node2)
    {

    }

    void BFS(T Data)
    {
        int start = GetIndex(Data);

        if (start == -1)
        {
            cout << "Data not found!\n";
            return;
        }

        clsMyQueue <int> Queue;
        Queue.Push(start);
        bool* visited = new bool [ size ] ();
        visited[start] = 1;

        //cout << DNodes[start]->Data << " -> ";

        while (!Queue.IsEmpty())
        {
            int i = Queue.Front();
            
            for (int j = 0; j < size; j++)
            {
                if (Edges[i][j] != 0 && !visited[j])
                {
                    Queue.Push(j);
                    visited[j] = 1;
                    //cout << DNodes[j]->Data << " -> ";
                }
            }

            Queue.Pop();
            cout << DNodes[i]->Data << " -> ";
        }

        delete[] visited;

    }

	void Dijsktra()
   	{
		int distance[size];
		bool visited[size];
		distance[0] = 0;
		visited[0] = false;
		for (int i = 1 ; i < size ; i++)
		{
			distance[i] = INT_MAX;
			visited[i] = false;
		}
		
		int i = 0;
		int min = INT_MAX;
		int exit = 0;
		bool exist = true;

		while (true)
		{
			if (exit >= size || !exist)
			{
				break;
			}
			exist = false;
			for (int j = 0 ; j < size ; j++)
			{
				if (j == i)
				{
					continue;
				}

				if (Edges[i][j] != 0)
				{
					if ((Edges[i][j]  + distance[i]) < distance[j])
					{
						distance[j] = Edges[i][j] + distance[i];
					}
				}
			}
			visited[i] = true;
			exit++;
			for (int k = 0 ; k < size ; k++)
			{
				if (min > distance[k] && !visited[k])
				{
					min = distance[k];
					i = k;
					exist = true;
				}
			}
			min = INT_MAX;		
		}
		for (int l = 0 ; l < size ; l++)
		{
			cout << distance[l] << " ";
		}		
   	}	
	
	std::vector<int> Kahn()
	{
		clsMyQueue <int> Queue;
		std::vector <int> kahn;
		for ( int i = 0 ; i < currentnodenum ; i++)
		{
			if (DNodes[i]->in_degree == 0)
			{
				Queue.Push(i);
			}
		}

		int temp[size];

		for (int i = 0 ; i < currentnodenum ; i++)
		{
			temp[i] = DNodes[i]->in_degree;
		} 

		 while (!Queue.IsEmpty())
        	{
           		 int i = Queue.Front();
            
            		for (int j = 0; j < currentnodenum; j++)
            		{
                		if (Edges[i][j] != 0)
                		{
                    			temp[j]--;
					if (temp[j] == 0)
					{
						Queue.Push(j);
					}
                		}
            		}
			kahn.push_back(i);
            		Queue.Pop();
        	}

		if (kahn.size() != currentnodenum)
		{
			return {};
		}

		return kahn;
	}

	bool IsEmpty()
	{
		for (int i = 0 ; i < size ; i++)
		{
			if (DNodes[i])
			{
				return false;
			}
		}
		
		return true;
	}
	
	bool IsEmptyFaster()
	{
		return currentnodenum == 0;
	}	

	int Size()
	{
		return size;
	}
	
	int CurrentNumberOfNodes()
	{
		return currentnodenum;
	}	

    void PrintMatrix()
    {
        
        cout << "  ";

        for (int i = 0; i < size; i++)
        {
            cout << DNodes[i]->Data << " ";
        }

        cout << endl ;

        for (int i = 0; i < size; i++)
        {
            cout << DNodes[i]->Data << " ";

            for (int j = 0; j < size; j++)
            {
                cout << Edges[i][j] << " ";
            }
            cout << endl;
        }

        return;
    }

    void PrintNodes()
    {
        for (int i = 0; i < currentnodenum; i++)
        {
            cout << DNodes[i]->Data << " ";
        }

        cout << endl;

    }

    ~clsGraph()
    {

        for (int i = 0; i < size; i++)
            delete DNodes[i];

        delete[] DNodes;

        /*delete node1;
        delete node2;*/

        for (int i = 0; i < size; i++)
            delete[] Edges[i];

        delete[] Edges;
    }
};

#endif
