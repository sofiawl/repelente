#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(){
	int n, k;
	ll mx, w;

	while(cin >> n >> k){
		vector<int> a(n); 		//0 1 2 3 4 5 6 7
		for(int& x : a) {cin >> x};	//1 2 5 7 3 2 4 5 

		mx = w = accumulate(a.begin, a.begin()+k, OLL); //1+2+5=8
		for(int i = k; i<n; i++){  
			w -= a[i-k];    //w-1
			w += a[i];	//w+7
			mx = max(mx, w);
		} cout << mx << "\n";
	}	
}


