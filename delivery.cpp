#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main() {
    int n = 7;
    string namaLokasi[] = {"Restoran", "A", "B", "C", "D", "E", "Pelanggan"};
    vector<pair<int, int>> adj[7];

    adj[0].push_back({1, 4}); 
    adj[0].push_back({2, 2}); 
    adj[0].push_back({3, 7}); 

    adj[1].push_back({2, 3}); 
    adj[1].push_back({5, 6}); 
    
    adj[2].push_back({3, 3}); 
    adj[2].push_back({4, 2}); 
    adj[2].push_back({5, 3}); 
    
    adj[3].push_back({4, 4}); 
    
    adj[4].push_back({6, 3}); 
    
    adj[5].push_back({6, 4});

    int asal = 0;  
    int tujuan = 6; 
    int INF = 9999;

    vector<int> jarak(n, INF);
    vector<int> parent(n, -1);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    jarak[asal] = 0;
    pq.push({0, asal});

    while (!pq.empty()) {
        int u = pq.top().second;
        int d = pq.top().first;
        pq.pop();

        if (d > jarak[u]) continue;

        for (auto tetangga : adj[u]) {
            int v = tetangga.first;
            int waktu = tetangga.second;

            if (jarak[u] + waktu < jarak[v]) {
                jarak[v] = jarak[u] + waktu;
                parent[v] = u;
                pq.push({jarak[v], v});
            }
        }
    }
    cout << "FOOD DELIVERY" << endl;

    if (jarak[tujuan] == INF) {
        cout << "Rute tidak ditemukan!" << endl;
    } else {
        vector<int> rute;
        for (int v = tujuan; v != -1; v = parent[v]) {
            rute.push_back(v);
        }
        reverse(rute.begin(), rute.end());
        cout << "Rute Tercepat: ";
        for (int i = 0; i < rute.size(); i++) {
            cout << namaLokasi[rute[i]];
            if (i < rute.size() - 1) cout << " -> ";
        }
        cout << "\nTotal Waktu  : " << jarak[tujuan] << " Menit" << endl;
    }

    return 0;
}