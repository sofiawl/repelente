#include <bits/stdc++.h>
using namespace std;

int main(){
  cin.tie(0)->sync_with_stdio(0);
  
  long long a, b, n;
  cin >> a >> b >> n;

  vector<long long> vet(n);
  
  for (long long& i : vet) {cin >> i;}

  // vet 2 3 5 7
  // a=4 b=14
  long long numOut = 0;
  // mask 1, até mask 10000
  // mask 10
  // mask 11 
  // mask 100 
  // mask 101 
  // mask 110 
  // mask 111
  // mask 1000
  // mask 1001
  for (long long mask=1;mask < (1LL << n); mask++){
    int bitsOne = 0;
    long long prod = 1;

    for (long long i=0; i<n; i++){
      // 1&1=1, 1&10=0, 1&100=0, 1&1000=0
      // 10&1=0, 10&10=1, 10&100=0, 10&1000=0
      // 11&1=1, 11&10=1, 11&100=0, 11&1000=0
      // 100&1=0, 100&10=0, 100&100=1, 100&1000=0
      // 101&1=1, 101&10=0, 101&100=1, 101&1000=0
      // 110&1=0, 110&10=1, 110&100=1, 110&1000=0
      // 111&1=1, 111&10=1, 111&100=1, 111&1000=0
      //  0, 0, 0, 1 
      if (mask & (1LL << i)){
        bitsOne++;
        prod *= vet[i];
      }
    }
    
    // prod=2
    // prod=3
    // prod=6
    // prod=5
    // prod=10
    // prod=15
    // prod=30
    // prod=7
    if (bitsOne % 2 == 1) numOut += b/prod - (a-1)/prod;
    else numOut -= b/prod - (a-1)/prod; 
}

  cout << (b-a+1)- numOut << "\n";
}

/*
 *  2 3 5 7
 *
 *  4 5 6 7 8 9 10 11 12 13 14 
 * */
