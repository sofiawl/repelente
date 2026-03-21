#include <bits/stdc++.h>
using namespace std;

int main(){
  cin.tie(0)->sync_with_stdio(0);
  
  int n, med = 0;
  cin >> n;
  vector<int> m(n);

  for (int i=0; i<n; i++){
      cin >> m[i];
  }

  sort(m.begin(), m.end());
 
  // 1 5 6 100  
  // 1 2
  // 7 3 8 1 == 1 3 7 8
  
  cout <<  n/2 << ' ' << m[n/2] - m[n/2-1] << "\n"; 
}



/*
 *  med = 7+3+8+1/4 = 19/4 = 4
 *  
 *6
0 9 3 4 6 5

0 1 2 3 4 5 6 7 8 9 

 *
 *
 * */
