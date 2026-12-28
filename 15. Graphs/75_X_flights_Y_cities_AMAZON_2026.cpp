
/* Q. AMAOZN 2026 

You have X flights. Y cities - (O to Y-1). Flights run between two cities. E.g X(i) flight runs between city A to B and costs C rupees. Task - identify min cost to travel from city Src to City Dest.
Incase it is not possible to travel return -1.

Also, you can use one coupon in your journey. which halves the ticket price (50% discount). It can be used on any one flight in the trip. So return price accounting for coupon 

Explanation ----------------------------------------------------------------------------------------------------------------------
This is a classic Graph + Dijkstra's Shortest Path + State Management problem.

The key twist is that you can use a coupon exactly once (or at most once) to get a 50% discount on any one flight.
I'll explain the optimal approach, provide C++ code, dry-run the example, and cover the DSA concepts you might be asked in the interview.

You are given:
Y cities numbered from 0 to Y-1.
X flights.

Each flight has:

Source city u
Destination city v
Ticket price w

Starting city src.
Destination city dest.

One coupon that halves the price of one flight.

Find the minimum cost to travel from src to dest. If no route exists, return -1.

Example

Cities = 3
Flights = 3

0 -> 1 : 10
1 -> 2 : 5
0 -> 2 : 15

Source = 0
Destination = 2
Expected output: 7.5
We take the direct flight from city 0 to city 2:
15 / 2 = 7.5


2. Approach: Dijkstra with two states
Normally, Dijkstra finds the shortest path in a weighted graph.
Here, we need to track one additional piece of information:
Has the coupon been used or not?
For every city, maintain two distances:
dist[city][0] = Minimum cost to reach the city without using the coupon.
dist[city][1] = Minimum cost to reach the city after using the coupon.
When processing a flight from u to v costing w, we have two possibilities.

Case 1: Coupon is not used yet
We have two choices:
Don't use coupon: Pay w.
Use coupon: Pay w / 2.

Case 2: Coupon has already been used
We cannot use it again. We simply pay the full price w.
We use a min-priority queue to always process the state with the smallest current cost.
*/

#include <bits/stdc++.h>
using namespace std;

double minCost(
    int n,
    vector<vector<pair<int, int>>>& adj,
    int src,
    int dest
) {
    // dist[city][0] = coupon not used
    // dist[city][1] = coupon used

    vector<vector<double>> dist(n, vector<double>(2, 1e18));

    // Min heap: {cost, city, couponUsed}
    priority_queue<
        tuple<double, int, int>,
        vector<tuple<double, int, int>>,
        greater<tuple<double, int, int>>
    > pq;

    dist[src][0] = 0.0;

    pq.push({0.0, src, 0});

    while (!pq.empty()) {

        auto [cost, u, used] = pq.top();
        pq.pop();

        // Ignore outdated entries
        if (cost > dist[u][used])
            continue;

        // Explore all outgoing flights
        for (auto [v, w] : adj[u]) {

            // Option 1: Pay full price
            double newCost = cost + w;

            if (newCost < dist[v][used]) {
                dist[v][used] = newCost;
                pq.push({newCost, v, used});
            }

            // Option 2: Use coupon if not used
            if (used == 0) {

                double discountedCost = cost + w / 2.0;

                if (discountedCost < dist[v][1]) {
                    dist[v][1] = discountedCost;
                    pq.push({discountedCost, v, 1});
                }
            }
        }
    }

    double ans = min(dist[dest][0], dist[dest][1]);

    if (ans >= 1e18)
        return -1.0;

    return ans;
}

int main() {

    int n = 3;
    int x = 3;

    vector<vector<pair<int, int>>> adj(n);

    // u -> v, cost
    adj[0].push_back({1, 10});
    adj[1].push_back({2, 5});
    adj[0].push_back({2, 15});

    int src = 0;
    int dest = 2;

    double result = minCost(n, adj, src, dest);

    cout << fixed << setprecision(2) << result << endl;

    return 0;
}
