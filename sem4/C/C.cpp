#include <bits/stdc++.h>
using ll = long long;

int bb(deque<ll> dq, int left, int right, ll value){
  if (left >= right){ 
    if (value >= dq[right]){
      // review
      erase(dq.begin()+right);
      return dq[right];
    }
    else
      return -1;
  }

  int mid = left+right/2;

  if (dq[mid] < value)
    bb(dq, left, mid-1, value); 
  else 
    bb(dq, mid+1, right, value);
/*
 * 0     3
 * 8 7 5 5
 *
 *     2 3
 *     5 5
 *
 *     3 3
 *     5
 * */
  
}

int main(){

  int ing, fas;
  cin >> ing, fas;

  deque<ll> preco(ing);
  for (ll& i: preco) cin >> i;

  // rever
  sort(preco);

  ll pago;
  for (int i=0; i<fas; i++){
    cin >> pago;
    cout << bb(preco, 0, ing, pago) << "\n";
  }
}

/*
 * 3 5
 *
 * 7 8 10
 * 10 6 10 11 12
 *
 * 7 8 10
 * 10 
 *
 * 7 8 
 * 6
 *
 * 7 8 
 * 10
 *
 * 7
 * 11
 *
 * 10 -1 8 7 -1
 *
 * */


/*
 * 5 3
 * 5 3 7 8 5
 * 4 8 3
 *
 * 3 5 7 8 5
 * 3 5 5 7 8
 *
 *
 * */
