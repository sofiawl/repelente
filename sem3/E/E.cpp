#include <bits/stdc++.h>
using namespace std;


int main(){
  
  int n;
  cin >> n;
  vector<int> vt(n);
  for (int&i : vt) cin >> i;

  map<int, int> dicLeft; // value, freq
  int valueLeft = 0;  
  for (int a=0; a<n; a++)
    for (int b=0; b<n; b++)
      for (int c=0; c<n; c++){
        valueLeft = vt[a]*vt[b]+vt[c];
        dicLeft[valueLeft] += 1;
      }

  int sumSex = 0;
  int valueRight = 0;  
  for (int d=0; d<n; d++){
    if (vt[d]==0) continue;
    for (int e=0; e<n; e++)
      for (int f=0; f<n; f++){
        valueRight = (vt[d]*vt[e]) + (vt[f]*vt[d]);
        if (dicLeft.find(valueRight) != dicLeft.end()) 
          sumSex += dicLeft[valueRight];
      }
  }
  
  cout << sumSex << "\n";
}

/*
 * (ab + c)/d - e = f
 *
 *  (ab + c)/d = f+e
 *  
 *  ab+c = fd+ed
 *
 * */
