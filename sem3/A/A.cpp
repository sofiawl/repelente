#include <bits/stdc++.h>
using namespace std;

void bt(vector<int>shelf, vector<int>remaining, vector<pair<int,int>>constrains, int n){
  if (shelf.size() == n){
    for (int i= 0; i<n; i++) {cout << shelf[i] << " ";}
    cout << "\n";
    return;
  }

  for (int i=0; i<remaining.size(); i++){
    bool valid = true;
    
    for (int j=0; j<constrains.size(); j++)
      if(constrains[j].second == remaining[i] && 
      find(shelf.begin(), shelf.end(), constrains[j].first) == shelf.end())
        valid = false;

    if (valid){
      int book = remaining[i];
      shelf.push_back(book);
      remaining.erase(remaining.begin() + i);
      bt(shelf, remaining, constrains, n);
      remaining.insert(remaining.begin()+i, book);
      shelf.pop_back();    
    } 
  }
}

int main(){
  cin.tie(0)->sync_with_stdio(0);

  int n, res;
  cin >> n >> res;

  vector<pair<int, int>> constrains(res);
  vector<int> shelf;
  vector<int> remaining(n);
  for (int i=0; i<n; i++) {remaining[i] = i+1;}
  
  for (int i=0; i<res; i++){
    cin >> constrains[i].first >> constrains[i].second;
  } 

  bt(shelf, remaining, constrains, n);
}

