#include <bits/stdc++.h>
using namespace std;

int main(){
  cin.tie(0)->sync_with_stdio(0);

  int n, hight;
  char ori;
  stack<pair<int, char>> sta;
  cin >> n;
/*
 * 6
1 L 2 L 2 O 1 O 3 L 3 O

L1 L2 L2
 * */


  pair<int, char> tu;
  for (int i=0; i<n; i++){
    cin >> hight >> ori;
    if (ori == 'L'){
      if ((!sta.empty() && hight < sta.top().first) || sta.empty()){ 
        tu.first = hight;
        tu.second = ori;
        sta.push(tu);
      }
      else {
        cout << "N\n";
        return 0;
      }
    }
    else{
      if (!sta.empty() && sta.top().first == hight)
        sta.pop();
      else {
        cout << "N\n";
        return 0;
      }
    }
  }
  
  if (sta.empty()) cout << "S\n";
  else cout << "N\n";
} 
// TL1 TO1 TL2 TL1 TO1 TO2 TL0 TO0
//
// L1
//
// L2
// L2 L1 
// L2
//
// L0
//



