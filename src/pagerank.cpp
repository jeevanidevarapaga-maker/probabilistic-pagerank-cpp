#include <numeric>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <cmath>
#include <algorithm>
#include <random>
#include <chrono>
#include <map>
#include <sstream>
using namespace std;
const double alpha = 0.85;
const double tol = 1e-5;
vector<double> compute_pagerank(unordered_map<int, vector<int>> nodes, map<int, int> mp, int n)
{
    vector<double> I(n, 1.0 / n);
    map<int, bool> is_dangling;
    for (const auto &entry : mp)
    {
        is_dangling[entry.first] = true;
    }
    for (const auto &entry : nodes)
    {
        is_dangling[entry.first] = false;
    }
    double dangling_weight = 0.0;
    int i = 0;
    for (auto it : is_dangling)
    {
        if (it.second)
        {
            dangling_weight += I[i];
        }
        i++;
    }
    dangling_weight *= alpha;
    while (true)
    {
        vector<double> I_new(n, (1.0 - alpha) / n + dangling_weight / n);
        for (auto &p : nodes)
        {
            vector<int> &edges = p.second;
            for (int dest : edges)
            {
                I_new[mp[dest]] += alpha * I[mp[p.first]] / edges.size();
            }
        }

        double norm = 0.0;
        for (int i = 0; i < n; ++i)
        {
            norm=max(norm,abs(I_new[i] - I[i]));
        }

        if (norm < tol)
        {
            I = I_new;
            break;
        }

        I = I_new;
        dangling_weight = 0.0;
        int i = 0;
        for (auto it : is_dangling)
        {
            if (it.second)
            {
                dangling_weight += I[i];
            }
            i++;
        }
        dangling_weight *= alpha;
    }

    return I;
}

int main()
{
    string line;
    unordered_map<int, vector<int>> graph;
    map<int, int> mp;
    int n = 0;
    while (getline(cin, line) && !line.empty())
    {
        istringstream iss(line);
        int one, two;
        iss >> one >> two;
        graph[one].push_back(two);
        mp[one]++;
        mp[two]++;
    }
    n = mp.size();
    int i = 0;
    for (auto &it : mp)
    {
        it.second = i;
        i++;
    }
    if (n == 0)
{
    cerr << "Error: No webpage connections provided." << endl;
    return 1;
}

    // auto start_time = chrono::high_resolution_clock::now();
    vector<double> pagerank = compute_pagerank(graph, mp, n);
    cout.precision(8);
    i = 0;
    for (auto it : mp)
    {
        cout << it.first << " = " << pagerank[i] << endl;
        i++;
    }
    double sum = accumulate(pagerank.begin(), pagerank.end(), 0.0);
    // auto end_time = chrono::high_resolution_clock::now();
    // auto duration = chrono::duration_cast<chrono::milliseconds>(end_time - start_time);
    // cout << "Time taken: " << duration.count() << " milliseconds" << endl;
    cout << "s = " << sum << endl;
    return 0;
}
