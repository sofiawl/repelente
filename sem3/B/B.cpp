#include <bits/stdc++.h>
using namespace std;


int main(){
  cin.tie(0)->sync_with_stdio(0);

  int n;
  cin >> n;
  vector<int> weight(n);
  
  int totSum = 0;

  for (int& i : weight){
    cin >> i;
    totSum += i;
  }

  int subConj = 1 << n; // (2^n)-1 máximo de combinações possível com bitset de tamanho n
  int stackW;

  int minDif = INT_MAX;
  for (int mask=0; mask<=subConj; mask++){
    stackW = 0;
    for (int i=0; i<n; i++){
      if (mask & (1 << i)) // mask=100, 100&1=0, 100&10=00, 100&100=100 
        stackW+=weight[i];
    }
    int dif = abs(2*stackW - totSum);
    if (dif < minDif)
      minDif = dif;
  }

  cout << minDif << "\n";
}
