#include <bits/stdc++.h>
using namespace std;

// Achar o menor elemento de subvetores de vetor 
// fila em tempo constante O(1)

int main(){
	int n, k;
	cin >> n >> k;

	vector<int> v(n);
	for (auto& x : v) {cin >> x};
	queue<int> q;

	for(int i=0; i<n; i++){
		if(i >= k && !q.empty() && q.front() == v[i-k] )
			q.pop_front();
		while(!q.empty && q.back > v[i])
			q.pop_back():
		q.push_back(v[i]);
		if(i+1 >= k)
			cout << q.front() << " ";
	}
	cout << "\n";
}

/*6 3 
 * 1 2 3 3 5 8 
 *
 * saida 1 2 3 3
 * */
