// Directed Graph Class
#include <iostream>
#include <vector>
#include <string>
#include <fstream>  // loading from files
using namespace std;

class DirectedGraph {
    int n;                              // Number of vertices
    vector<vector<int> > adj_matrix;    // Adjacency matrix  
    vector<string> vertex_names;        // Names of vertices 

public:
    // Constructor with vertex names
    DirectedGraph(int size, vector<string> names)
    {
        n = size;
        adj_matrix = vector<vector<int> >(n, vector<int>(n, 0));
        vertex_names = names;  // names needs to be of size n
    }

    // Constructor without vertex names
    DirectedGraph(int size)
    {
        n = size;
        adj_matrix = vector<vector<int> >(n, vector<int>(n, 0));
        // Use vertex numbers as names
        vertex_names = vector<string>(n);
        for (int i = 0; i < n; i++)
            vertex_names[i] = to_string(i);
    }

    // Add a directed edge from u to v
    void add_edge(int u, int v)
    {
        adj_matrix[u][v] = 1;
    }

    
    // Print adjacency matrix
    void PrintAdjacencyMatrix()
    {
        cout << "Adjacency Matrix:" << endl;
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
                cout << adj_matrix[i][j] << " ";
            cout << endl;
        }
    }

    // ToDo2 : Implement PrintEdges()
    // List edges in the format vertex_names[i] -> vertex_names[j]
    void PrintEdges()
    {
        cout << endl << "Edges:" << endl;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (adj_matrix[i][j] == 1) {
                    cout << vertex_names[i] << "->" << vertex_names[j] << endl;
                }
            }
        }
    }
    
    // ToDo3 : Implement TopologicalSort()
    // Output the vertices in a valid order, 
    // so if there is an edge a->b then a comes before b in the order.
    // Use any algorithm you like. Wikipedia has two options: 
    // https://en.wikipedia.org/wiki/Topological_sorting#Algorithms
    // Alternatively, you can use a modified verion of NotDFS.
    void TopologicalSort()
    {
        // this is NOT correct
        cout << endl << "Topological Sort: " << endl;
        // for (int i = n - 1; i >= 0; i--)
        //     cout << vertex_names[i] << endl;
        vector<int> indegree(n, 0);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (adj_matrix[i][j] == 1) {
                    indegree[j]++;
                }
            }
        }

        vector<int> available;
        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                available.push_back(i);
            }
        }

        vector<int> sorted;

        while (!available.empty()) {
            int current = available.back();
            available.pop_back();

            sorted.push_back(current);

            for (int neighbor = 0; neighbor < n; neighbor++) {
                if (adj_matrix[current][neighbor] == 1) {
                    indegree[neighbor]--;

                    if (indegree[neighbor] == 0) {
                        available.push_back(neighbor);
                    }
                }
            }
        }

        for (int i = 0; i < sorted.size(); i++) {
            cout << vertex_names[sorted[i]] << endl;
        }
    }

    // This is not DFS, but it nearly does a backwards Topological Sort
    // Problems : 1) might not visit all vertices 2) backwards
    // If you like you can modify it to create Topological Sort.
    void NotDFS(int v)
    {
        vector<bool> visited(n, false);
        NotDFS(v, visited);
    }
    void NotDFS(int v, vector<bool>& visited)
    {
        visited[v] = true;
        for (int i = 0; i < n; i++)
            if (adj_matrix[v][i] == 1 && !visited[i])
                NotDFS(i, visited);
        cout << vertex_names[v] << endl;
    }
};

int main()
{
    // some local variables needed to load in graph data
    int vertex, to, from;
    string label;
    vector<string> vertex_labels;
    
    // load the vertex labels
    ifstream fin("Project2_Vertices.csv");
    if (!fin) {
        cout << "Error opening Project2_Vertices.csv!" << endl;
        return 1;
    }
    while (fin >> vertex) {
        fin.ignore();  // Skip comma
        getline(fin, label);
        // resize vertex_labels if needed
        if (vertex >= vertex_labels.size()) { 
            vertex_labels.resize(vertex + 1);
        }
        vertex_labels[vertex] = label;
    }
    fin.close();

    // create graph
    DirectedGraph g(vertex_labels.size(), vertex_labels);

    // read in edges and add to graph
    ifstream fin2("Project2_Edges.csv");
    if (!fin2) {
        cout << "Error opening Project2_Edges.csv!" << endl;
        return 1;
    }
    while (fin2 >> from) {
        fin2.ignore();
        fin2 >> to;
        g.add_edge(from, to);
    }
    fin2.close();
    // ToDo1 : Read in the edges and add them to the adjacency matrix
    // You can use code similar to the above and read to,from from the file


    // Print adjacency matrix
    g.PrintAdjacencyMatrix();
    g.PrintEdges();

    // Not DFS
    cout << endl << "Not DFS: " << endl;
    g.NotDFS(0);

    // Topological Sort
    g.TopologicalSort();

    // ToDo4 : make sure the Topological Sort output a valid order.

    // main() completed successfully
    return 0;
}
