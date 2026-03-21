#include <bits/stdc++.h>
using namespace std;

int main(){
  cin.tie(0)->sync_with_stdio(0);

  int n;
  cin >> n;
  vector<pair<long int, int>> x(n);

  for (int i=0; i<n; i++){
    cin >> x[i].first >> x[i].second;
    int j = i;
    while(j > 0 && x[j-1].first > x[j].first){
      if (x[j-1].second == x[j].second){
        cout << "NO\n";
        return 0;
      }
      pair<long int, int> aux = x[j];
      x[j] = x[j-1];
      x[j-1] = aux;
      j--;
    }
  }
  
  cout << "YES\n";

}


/* é um insertion sort
 *6
1 2
-1 3
-3 1
3 2
0 1
2 3
 *
 * 1 -1 -3 3 0 2
 * -1 1 -3 3 0 2
 * -1 -3 1 3 0 2
 *
 * */
