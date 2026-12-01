
#include <bits/stdc++.h>
using namespace std;

/* Q. Find the maximum GCD of any two nodes in a binary tree. - AMAZON 2026
   Approach:
   1. Brute Force Approach:
      - Traverse the binary tree and store all the node values in a vector.
      - Iterate through all pairs of node values and calculate their GCD.
      - Keep track of the maximum GCD found.

   2. Optimized Approach:
      - Traverse the binary tree and store all the node values in a vector.
      - Find the maximum value among the node values.
      - Create a frequency array to count occurrences of each value.
      - Iterate from the maximum value down to 1, checking for multiples of each value.
      - If at least two multiples are found, return that value as the maximum GCD.


1. What is GCD?
GCD (Greatest Common Divisor) is the largest number that divides two numbers completely (without leaving a remainder).

For example:

Take two numbers: 18 and 24.

Factors of 18: 1, 2, 3, 6, 9, 18

Factors of 24: 1, 2, 3, 4, 6, 8, 12, 24

Common factors: 1, 2, 3, 6

The greatest common factor is 6.
Therefore: GCD(18,24)=6


2. What exactly is the problem asking?
Suppose we have this binary tree:

The tree contains these values: 12, 18, 24, 6, 30, 36
We need to select any two distinct nodes and find their GCD.

Some possible pairs:

Pair

(12, 18) 6
(12, 24) 12
(18, 24) 6
(18, 36) 18
(30, 36) 6
(24, 36) 12

The maximum GCD is: 18
​
 
Because: GCD(18,36)=18
Our task is to find this maximum without checking every pair.

3. Understanding the optimized approach
The main idea is:
Instead of selecting every pair of nodes, we check possible GCD values from largest to smallest.
Suppose our tree has: 12, 18, 24, 6, 30, 36
The maximum node value is 36.

Can the maximum GCD be greater than 36?
No. GCD cannot be greater than either of the two numbers.

So we start checking: decreasing order from 36 down to 1.
36
35
34
33
...
18
17
...
1
We stop as soon as we find a number that divides at least two nodes.

Why?

Because we are checking in descending order. The first valid GCD is automatically the maximum possible GCD.

4. How do we check whether a GCD is possible?
This is the most important part of the optimized code.

Suppose we want to check whether GCD 18 is possible.

We need to find all multiples of 18:
18, 36, 54, 72, 90, ...
Now look at our tree values:

12, 18, 24, 6, 30, 36
Which values are divisible by 18?

18 is divisible by 18.
36 is divisible by 18.

We found two nodes!
Therefore, we can select these two nodes:
So 18 is a possible GCD.
And because we check values from largest to smallest, we can immediately return 18.


Why do we check multiples?
Suppose we want to check whether g = 6 can be a GCD.

Any number divisible by 6 is a candidate:
6, 12, 18, 24, 30, 36, 42, ...
If at least two nodes are divisible by 6, then their GCD must be at least 6.

It might be greater than 6, but we have already checked all greater candidates.
Therefore, the first valid candidate is the answer.
*/


struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};


// Brute Force Approach -------------------------------------------------------------------
void dfs(Node* root, vector<int>& values) {
    if (root == nullptr) return;

    values.push_back(root->data);

    dfs(root->left, values);
    dfs(root->right, values);
}

int maxGCD(Node* root) {
    vector<int> values;

    dfs(root, values);

    int ans = 0;
    int n = values.size();

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            ans = max(ans, gcd(values[i], values[j]));
        }
    }

    return ans;
}





// Optimized Approach -------------------------------------------------------------------

void dfs(Node* root, vector<int>& values, int& mx) {
    if (!root) return;

    values.push_back(root->data);
    mx = max(mx, root->data);

    dfs(root->left, values, mx);
    dfs(root->right, values, mx);
}

int maxGCD(Node* root) {
    vector<int> values;
    int mx = 0;

    dfs(root, values, mx);

    if (values.size() < 2)
        return 0;

    vector<int> freq(mx + 1, 0);

    for (int x : values) {
        freq[x]++;
    }

    for (int g = mx; g >= 1; g--) {
        int count = 0;

        for (int j = g; j <= mx; j += g) {
            count += freq[j];

            if (count >= 2)
                return g;
        }
    }

    return 0;
}

int main() {
    /*
              12
             /  \
            18   24
           / \   /
          6  30  36
    */

    Node* root = new Node(12);
    root->left = new Node(18);
    root->right = new Node(24);

    root->left->left = new Node(6);
    root->left->right = new Node(30);

    root->right->left = new Node(36);

    cout << "Maximum GCD: " << maxGCD(root) << endl;

    return 0;
}