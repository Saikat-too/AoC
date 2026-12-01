/*
  Day 1: Dusty Shed
  Part 1 : Take the three most common numbers.
  Part 2 : Take the three least common numbers.

  Solution :

      Step - 1: Keep all the unique numbers with their frequency in a map.
      Step - 2: Take all those pair of values in a vector.
      Step - 3: Sort them in asc and desc by the frequency of that number.
      Step - 4: Then multiply first three numbers.

 */

#include<bits/stdc++.h>
using namespace std;

#define ll long long


int main() {
    ifstream inputFile("input.txt");

    vector<int> numbers;
    int num;

    while(inputFile >> num) {
            numbers.push_back(num);
    }

    int n = numbers.size();
    map<ll , int> mp;
    ll answer = 1;

    for (int i = 0 ; i < n ; i++) {
        mp[numbers[i]]++;
    }

    vector<pair<ll , int>> vec(mp.begin(), mp.end());
  /* Part 1 : Where we have to take the three most common numbers
  sort(vec.begin(), vec.end(), [](const auto &a, const auto &b){
        return a.second > b.second;
    });
    */

    // Part 2: Where we have to take the three least common numbers
    sort(vec.begin(), vec.end(), [](const auto &a , const auto &b){
        return a.second < b.second;
    });

    for (int i = 0 ; i < 3 ; i++) {
        answer *= vec[i].first;
    }
    cout << answer << '\n';
}
