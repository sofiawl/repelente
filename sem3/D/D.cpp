#include <bits/stdc++.h>
using namespace std;

int main(){
  cin.tie(0)->sync_with_stdio(0);
  
  int n;
  cin >>n; // 3
  vector<int> vt(n);
  for (int& i: vt) cin >> i; // 1 5 7

  int minXOR = INT_MAX;
  //mask=00 até 100
  //mask=01
  //mask=10
  //mask=11
  for(int mask=0; mask < (1 << (n-1)); mask++){
    int sameBucket = vt[0];
    int outBucket = 0;
    for(int i=1; i<n; i++){
      if (mask & (1 << i-1)){ // 11&1=1, 11&10=1
        outBucket ^= sameBucket;
        sameBucket = vt[i]; // aux=001^101=100^111=011
      } else
        sameBucket |= vt[i];
    }
    outBucket ^= sameBucket; // 
    
    if (outBucket < minXOR)
      minXOR = outBucket; // 111, 10
  }

  cout << minXOR << "\n";
}
// n=3, pow(2, n-1)=4,  00,01,10,11, 
// 2^3-1 = 7
// 1 5 7
// 1 e 5 7
// 7 e 1 5
// 5 e 1 7
//
// 001 | 101 | 111 = 111
//
// 001 ^ 101 | 111 = 001 | 111 = 110
// 001 ^ 101 | 111 = 100 ^ 010 = 110
//

