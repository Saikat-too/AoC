/*
  Day 2: Fulminating Farmland
  Part 1 : Run the program as given and find the total distance.
  Part 2 : Rearrange the program to get the maximum possible distance.

  Solution :

      Step - 1: Give each color a position: r=1, o=2, y=3, g=4, b=5, v=6.
                The track is circular with 6 positions, and we start at position 1.
      Step - 2: Read all the characters from the input into a vector (the program).
      Step - 3: Part 1 only: skip the rearranging and simulate the program in its original order.
      Step - 4: Part 2 only: keep the frequency of each color in a map.
      Step - 5: Part 2 only: build the arranged program.
                  - Put all the 'r' first (each one costs a full lap of 6, since we start at position 1).
                  - Then add the remaining colors in descending order of position (v, b, g, y, o),
                    grouping the same colors together, so every move goes backward
                    and wraps around the track. Repeating the same color costs a full lap each time.
      Step - 6: Simulate the program and add the distance for each move:
                  - Same position as current : add total (a full lap = 6).
                  - Smaller position         : add total - curr_pos + new_pos (wrap around).
                  - Larger position          : add new_pos - curr_pos.
                Then update curr_pos to the new position.
      Step - 7: Print the total distance.
 */

#include<bits/stdc++.h>
using namespace std;


int main() {
    unordered_map<char, int> mp = {
        {'r',1},
        {'o', 2},
        {'y', 3},
        {'g', 4},
        {'b', 5},
        {'v', 6}
    };

    map<int, char> mp2 = {
        {2, 'o'},
        {3, 'y'},
        {4, 'g'},
        {5, 'b'},
        {6, 'v'}
    };

   int curr_pos = 1, total = 6, answer = 0;

   ifstream inputFile("input.txt");
   char alpha;

   vector<char> program;
   while (inputFile >> alpha) {
      program.push_back(alpha);
   }

  int n = program.size();

  map<char,int>freq;
  for (int i = 0 ; i < n ; i ++) {
      freq[program[i]]++;
  }

  vector<char> arranged_program;
  for (int i = 0 ;i < freq['r']; i++) arranged_program.push_back('r');
  freq['r'] = 0;
  for (int i = 6; i > 1; i-- ) {
      int state = i;
      if (freq[mp2[state]] == 0) continue;
      while(freq[mp2[state]]!=0) {
          arranged_program.push_back(mp2[state]);
          freq[mp2[state]]--;
      }
  }

  for (int i = 0 ; i < n ; i++) {
      if (mp[arranged_program[i]] == curr_pos) {
          answer += total;
      }

      else if (mp[arranged_program[i]] < curr_pos) {
          answer += total - curr_pos + mp[arranged_program[i]];
          curr_pos = mp[arranged_program[i]];
      }

      else {
          answer += mp[arranged_program[i]] - curr_pos;
          curr_pos = mp[arranged_program[i]];
      }
  }

 cout << answer << "\n";
}
