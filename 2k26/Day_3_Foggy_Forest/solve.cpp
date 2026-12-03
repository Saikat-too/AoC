/*
  Day 3: Foggy Forest
  Part 1 : Count the squares whose four corners are trees ('#'), with sides parallel to the grid.
  Part 2 : Count the squares at any rotation (the straight ones plus the tilted ones).

  Solution :

      Step - 1: Read the map into a vector of strings (skip empty lines).
                Let n = number of rows, m = number of columns.
      Step - 2: Part 1 (and the first half of Part 2): count straight squares.
                  - Treat every tree (i, j) as the top-left corner.
                  - Try every side length k (1 to m-j-1) while i+k stays inside the grid.
                  - The square exists if the other three corners are trees:
                    (i, j+k), (i+k, j) and (i+k, j+k).
      Step - 3: Part 2 only: count tilted squares.
                  - Treat every tree (i, j) as the top vertex of the square.
                  - Try every edge vector (l, k) with l >= 1 and k >= 1,
                    which goes l rows down and k columns right to the next vertex.
                  - The four vertices are then:
                      top    = (i, j)
                      right  = (i+l,   j+k)
                      bottom = (i+l+k, j+k-l)
                      left   = (i+k,   j-l)
                  - Skip the vector if any vertex falls outside the grid
                    (row >= n, or column < 0).
                  - If all four vertices are trees, count one square.
                  - Every tilted square has exactly one top vertex and one such (l, k),
                    so it is counted exactly once.
      Step - 4: Part 1 answer = result of Step 2 only.
                Part 2 answer = result of Step 2 + Step 3.
      Step - 5: Print the total count.
 */
#include<bits/stdc++.h>
#include <fstream>
using namespace std;


int main() {
    ifstream inputFile("input.txt");
    vector<string> grid;
    string line;

    while (getline(inputFile, line)) {
        if (!line.empty()) {
            grid.push_back(line);
        }
    }

    int cnt = 0;
    int n = grid.size(), m = grid[0].size();

    for (int i = 0; i < n ; i++) {
        for (int j = 0; j < m ; j++) {
            if (grid[i][j] == '.') continue;
            for (int k = 1; k < m-j ; k ++) {
                if (i+k < n) {
                   if (grid[i][j+k] == '.') continue;
                   if ((grid[i+k][j] == grid[i][j+k]) && (grid[i][j+k] == grid[i+k][j+k])) cnt+=1;
                }
            }
        }
    }

    for (int i = 0 ; i < n; i++) {
        for (int j = 0 ; j < m; j++) {
            if (grid[i][j] == '.') continue;
            for (int l = 1; l < n - i; l++) {
                for (int k = 1; k < m - j; k++) {
                    if (grid[i+l][j+k] == '.' || i+k+l >= n || j+k-l < 0 || i+k >=n || j-l < 0) continue;
                    if ((grid[i+l][j+k] == grid[i+l+k][j+k-l]) && (grid[i+l][j+k] == grid[i+k][j-l])) cnt+=1;
                }
            }
        }
    }
    cout << cnt << '\n';
    return 0;
}
