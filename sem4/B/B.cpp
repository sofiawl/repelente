#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void merge_sort(vector<ll>& v, int left, int right, ll& sw) {
    if (right <= left) return;
    
    int mid = (left + right) / 2;
    merge_sort(v, left, mid, sw);
    merge_sort(v, mid+1, right, sw);
    
    vector<ll> aux(right - left + 1);
    int l = left;   
    int d = mid + 1; 
    int k = 0;       
    
    while (l <= mid && d <= right) {
        if (v[l] <= v[d]) {
            aux[k] = v[l];
            l++;
        } else {
            aux[k] = v[d];
            sw += mid-l+1; 
            d++;
        }
        k++;
    }
   
    while (l <= mid)   aux[k++] = v[l++];
    while (d <= right) aux[k++] = v[d++];

    copy(aux.begin(), aux.end(), v.begin() + left);
}

int main(){
  cin.tie(0)->sync_with_stdio(0);

  int numPart;
  cin >> numPart;
  int onTime;
  cin >> onTime;

  vector<ll> vet(numPart);
  for (ll& i: vet) cin >> i;

  ll sw = 0;
  ll sw2 = 0;
  vector<ll> vet_copia = vet; 
  merge_sort(vet, 0, numPart-1, sw);    
  merge_sort(vet_copia, 0, onTime-1, sw2);  
  cout << sw-sw2 << "\n";
}

/*
 *  Inversões!
 *
 *  4 0 
 *  3 1 2 4
 *
 *  1 3 2 4, swap=1
 *  1 2 3 4, swap=2
 *
 *  4 2
 *  3 1 2 4
 *
 *  1 3 2 4, swap=0
 *  1 2 3 4, swap=1
 *
 * */
