#include <stdio.h>
#include <stdlib.h>
// #include <time.h>
#include <vector>
#include <iostream>
#include <cmath>
using namespace std;


//build the nodes of the adjacency list, which store weight and number(for identification)
struct Node
{
    double weight;//weight of the edge
    int num;//number of the node
};

//set up the MST structure for Prim's
struct MST_data
{
    double tree_weight;
    bool isMST;
};

//get the euclidean distance from two vectors
double distance(vector<double> v1, vector<double> v2)
{
    //calculate distance
    double sum = 0.0;
    for (size_t i = 0; i < v1.size(); i++)
    {
        double diff = v1[i] - v2[i];
        sum += pow(diff,2);//add the square of the distance
    }
    return sqrt(sum);
}


vector<vector<double> > generateGraph(int numpoints, int dimension)
{
    srand((unsigned)time(NULL));// generate random numbers
    if (dimension == 0)
    {
        dimension = 1;//change it since dimension 0 isn't literally the 0th dimension
    }
    vector<vector<double> > v(numpoints, vector<double>(dimension)); // this 2D vector will store the coordinates for each node
    for (int i = 0; i < numpoints; i++)
    {
        for (int j = 0; j < dimension; j++)
        {
            v[i][j] = static_cast<double>(rand()) / RAND_MAX;//generate the random numbers from 0,1
        }
    } 

    return v;
}

//build an adjacency list for graph
vector<vector<Node> > adjacencyList(vector<vector<double> > graph)
{
    vector<vector<Node> > list;
    int num_points = graph.size();

    for (int i = 0; i < num_points; i++)
    {
        vector<Node> m;

        for (int j = 0; j < num_points; j++)
        {
            if (i == j)
                continue;//same node, no edge between
            double thresh;
            //thresh is inverse of the ratio of the length of the minimum spanning tree to the previous minimum spanning tree(half the vertices) + 20%, starting at 2^7, 
            //at higher numbers we begin to have too many edges to consider and need to prune
            //This is value we saw balanced the runtime complexity and prevented overpruning
            Node n;
            n.num = j;
            //assign the weight
            if (graph[i].size() == 1)
            {
                n.weight = (double)rand() / RAND_MAX; //weight is a random number between 0 and 1
            }
            else
            {
                n.weight = distance(graph[i], graph[j]); //weight is the euclidean distance between the two points
            }

            //determining the pruning threshold based on the dimension and number of points
            if (graph[i].size() == 1)
            {
                thresh = 1.25;
            }
            else if (graph[i].size() == 2)
            {
                thresh = (double)1 * pow((0.9595098106), log2(num_points) - 7);
            }
            else if (graph[i].size() == 3)
            {
                thresh = (double)1 * pow((0.88160055741), log2(num_points) - 7);
            }
            else if (graph[i].size() == 4)
            {
                thresh = (double)1 * pow((0.850122782), log2(num_points) - 7);
            }
            // prune if the weight of the edge in the adjacency list is greater than k(n) = thresh, see comment above to see what thresh is
            if (n.weight >= thresh)
                continue; //ignore this edge

            m.push_back(n);
        }
        list.push_back(m); // push back all the connections from k to nodes h with the node structure.
    }

    return list;
}

//heap operations
void heapify(vector<Node> &heap, int i)
{
    int minimum = i;
    int left_par = i * 2 + 1;
    int right_par = i * 2 + 2;

    // Check to see if we can move to parents, and that they are valid
    if (left_par < heap.size() &&  heap[left_par].weight < heap[minimum].weight)
    {
        minimum = left_par;
    }

    if (right_par < heap.size() && heap[right_par].weight < heap[minimum].weight)
    {
        minimum = right_par;
    }

    // swap heap
    if (minimum != i)
    {
        swap(heap[i], heap[minimum]);
        heapify(heap, minimum);
    }
};

void insertHeap(vector<Node> &heap, int node, double weight)
{
    //from lecture notes pseudocode
    Node v = {weight, node};
    heap.push_back(v);
    if (heap.size() > 1)
    {
        const int mid = (heap.size() / 2) - 1;
        for (int i = mid; i >= 0; i--)
        {
            heapify(heap, i);
        }
    }
};

struct Node extractMin(vector<Node> &heap)
{
    //from lecture notes pseudocode
    swap(heap.front(), heap.back());
    double min_weight = heap.back().weight;
    int min_vertex = heap.back().num;
    heap.pop_back();
    heapify(heap, 0);
    Node min_node = {min_weight, min_vertex};
    return min_node;
};

//run prims on the graph represented by an adjacency list
struct MST_data primsMST(int num_vertices, vector<vector<Node> > graph)
{
    double treeWeight = 0.0;
    bool isMST = true;
    vector<Node> heap;
    Node m;
    bool in_MST[graph.size()];//intialize an array to keep track of the tree
    memset(in_MST, false, sizeof(bool) * graph.size());
    m.weight = 0;
    m.num = 0;
    heap.push_back(m);

    //From lecture pseudocode
    while (!heap.empty())
    {
        Node m;
        m = extractMin(heap);
        if (in_MST[m.num])
        {
            continue;
        }

        in_MST[m.num] = true; // keep track of the tree
        treeWeight += m.weight;
        for (int i = 0; i < graph[m.num].size(); i++)
        {
            int neighbor = graph[m.num][i].num;
            if (in_MST[neighbor])
            {
                continue;
            }
            insertHeap(heap, neighbor, graph[m.num][i].weight);
        }
    };

    //check to make sure the minimum spanning tree is complete
    for (int i = 0; i < graph.size(); i++)
    {
        if (!in_MST[i])//if not break and set isMST to false
        {
            isMST = false;
            break;
        }
    }
    MST_data prims = {.tree_weight = treeWeight, .isMST = isMST};
    return prims;
};

int main(int argc, char *argv[])
{
    if (argc != 5)
    {
        printf("Wrong number of arguments\n");
        abort();
    } 
    // get the flag, numpoints, numtrials, and dimension from the command line arguments
    int flag = atoi(argv[1]);
    int numpoints = atoi(argv[2]);
    int numtrials = atoi(argv[3]);
    int dimension = atoi(argv[4]);

    //intialize average
    double average;

    // time_t start = time(0); ///time data commented out

    //for each trial: create adjacency list from generated graph.
    for (int i = 0; i < numtrials; i++)
    {
        vector<vector<Node> > k = adjacencyList(generateGraph(numpoints, dimension));
        MST_data ans = primsMST(numpoints, k); //run prims on that 
        average += ans.tree_weight/numtrials; //add the average weight you get 
        assert(ans.isMST);//make sure it is a minimum spanning tree
    }
    // time_t end = time(0);
    //print out the number of points, dimensions, and average weight of the tree that Prims comes up with
    cout << "number of points: " << numpoints << " "
         << "dimensions: " << dimension << "\naverage weight: " << average << "\n";
    // double time = difftime(end, start) * 1000.0 / numtrials;
    // cout << "time: " << time << "\n";

    return 0;
}