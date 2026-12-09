#include <iostream>
#include <vector>
#include <queue>
#include <stack>

using namespace std;

class Graph
{
private:
    std::vector<std::vector<int>> adjacencyMatrix;
    int vertices;
    int graphType;

    void initializeAdjacencyMatrix(int vertices)
    {
        adjacencyMatrix.assign(vertices, std::vector<int>(vertices, 0));
    }

public:
    Graph(int vertices, int graphType)
    {
        this->vertices = vertices;
        this->graphType = graphType;

        initializeAdjacencyMatrix(vertices);
    }

    void addEdge(int u, int v)
    {
        int n = adjacencyMatrix.size();
        if (u < 0 || u >= n || v < 0 || v >= n)
        {
            cout << "Invalid Edge" << endl;
            return;
        }
        adjacencyMatrix[u][v] = 1;
        if (graphType == 0)
        {
            adjacencyMatrix[v][u] = 1;
        }
    }

    void removeEdge(int u, int v)
    {
        int n = adjacencyMatrix.size();
        if (u < 0 || u >= n || v < 0 || v >= n)
        {
            cout << "Invalid Edge" << endl;
            return;
        }
        adjacencyMatrix[u][v] = 0;
        if (graphType == 0)
        {
            adjacencyMatrix[v][u] = 0;
        }
    }

    void printAdjacencyMatrix()
    {
        for (int i = 0; i < adjacencyMatrix.size(); i++)
        {
            for (int j = 0; j < adjacencyMatrix.size(); j++)
            {
                cout << adjacencyMatrix[i][j] << " ";
            }
            cout << endl;
        }
    }

    void printNeighbours(int vertex)
    {
        if (vertex < 0 || vertex >= vertices)
        {
            cout << "Invalid vertex" << endl;
            return;
        }
        for (int i = 0; i < adjacencyMatrix.size(); i++)
        {
            if (adjacencyMatrix[vertex][i] == 1)
            {
                cout << i << " ";
            }
        }
    }

    void BFS(int start)
    {
        if (start < 0 || start >= vertices)
        {
            cout << "Invalid Starting Index" << endl;
            return;
        }
        vector<bool> visited(vertices, false);
        queue<int> q;
        q.push(start);
        visited[start] = true;
        while (!q.empty())
        {
            int node = q.front();
            q.pop();
            cout << node << " ";
            for (int i = 0; i < vertices; i++)
            {
                if (adjacencyMatrix[node][i] == 1 && !visited[i])
                {
                    q.push(i);
                    visited[i] = true;
                }
            }
        }
        cout << endl;
    }

    void DFS(int start)
    {
        if (start < 0 || start >= vertices)
        {
            cout << "Invalid Starting Index" << endl;
            return;
        }
        vector<bool> visited(vertices, false);
        stack<int> st;
        st.push(start);
        visited[start] = true;
        cout << start << " ";
        while (!st.empty())
        {
            bool neighbourFound = false;
            int node = st.top();
            for (int i = 0; i < vertices; i++)
            {
                if (adjacencyMatrix[node][i] == 1 && !visited[i])
                {
                    st.push(i);
                    visited[i] = true;
                    cout << i << " ";
                    neighbourFound = true;
                    break;
                }
            }
            if (!neighbourFound)
            {
                st.pop();
            }
        }
        cout << endl;
    }
};

int main()
{
    int vertices, graphType;

    std::cout << "0. Undirected Graph\n";
    std::cout << "1. Directed Graph\n";
    std::cout << "Enter graph type: ";
    std::cin >> graphType;

    std::cout << "Enter number of vertices: ";
    std::cin >> vertices;

    if (vertices <= 0 || (graphType != 0 && graphType != 1))
    {
        std::cout << "Invalid graph configuration.\n";
        return 1;
    }

    Graph graph(vertices, graphType);

    int choice, u, v, start;

    do
    {
        std::cout << "\n========== GRAPH MENU ==========\n";
        std::cout << "1. Add Edge\n";
        std::cout << "2. Remove Edge\n";
        std::cout << "3. Print Adjacency Matrix\n";
        std::cout << "4. Print Neighbours\n";
        std::cout << "5. Breadth First Search\n";
        std::cout << "6. Depth First Search\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter choice: ";

        std::cin >> choice;

        switch (choice)
        {
        case 1:
            std::cout << "Enter edge (u v): ";
            std::cin >> u >> v;
            graph.addEdge(u, v);
            break;

        case 2:
            std::cout << "Enter edge (u v): ";
            std::cin >> u >> v;
            graph.removeEdge(u, v);
            break;

        case 3:
            graph.printAdjacencyMatrix();
            break;

        case 4:
            std::cout << "Enter vertex: ";
            std::cin >> start;
            graph.printNeighbours(start);
            break;

        case 5:
            std::cout << "Enter starting vertex: ";
            std::cin >> start;
            graph.BFS(start);
            break;

        case 6:
            std::cout << "Enter starting vertex: ";
            std::cin >> start;
            graph.DFS(start);
            break;

        case 0:
            std::cout << "Exiting program...\n";
            break;

        default:
            std::cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}