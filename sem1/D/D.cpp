#include <bits/stdc++.h>
using namespace std;

int main(){
	cin.tie(0)->sync_with_stdio(0);

	int n;
	long long mov;
	cin >> n;
	vector<long long> x(n);
	for (int i=0; i<n; i++){
		cin >> x[i];
	}

	mov = 0;
	for (int i=0; i < n-1; i++){
		if (x[i] > x[i+1]){
			mov += x[i]-x[i+1];
			x[i+1] += x[i]-x[i+1];
		}
	}

	cout << mov << "\n";
}
/*
 * 5
 * 3 2 5 1 7
 * 
 * 3 3 5 5 7
 *
 *
 * 8 
 *
 * 2 3 1 8 4 3 8 4 
 * 2 3 3   mov=2
 * 2 3 3 8 8   mov=6
 * 2 3 3 8 8 8   mov=11
 * 2 3 3 8 8 8 8 8   mov=15
 *
 * 
 *
 *
 * */

