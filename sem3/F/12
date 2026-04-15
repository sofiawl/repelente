#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main(){
  
  int n;
  cin >> n;

  vector<ll> pg(n);

  for (ll&i : pg) cin >> i;

  sort(pg.begin(), pg.end());

  ll q = llround(pow((double)pg[n-1] / pg[0], 1.0 / n));
  for (int i=1; i<n-1; i++){
    if (pg[i]*pg[i] != pg[i-1]*pg[i+1]){
      cout << pg[i-1]*q << "\n";
      return 0;
    }
  }

  ll first = pg[0] / q;
  ll last = pg[n-1] * q;

  if (pg[0] % q == 0)
    cout << first << "\n";
  cout << last << "\n";
}

