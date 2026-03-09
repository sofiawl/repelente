#include <bits/stdc++.h> 
using namespace std;

int main(){
	cin.tie(0)->sync_with_stdio(0);

	int t;
	cin >> t;
	string x, y;

	while(t){
		cin >> x >> y;
	
		int lastx = x.back() - '0';
		int lasty = y.back() - '0';

		if((lastx+lasty)%2 == 0)
			cout << "PARCEIROS\n";
		else 
			cout <<	"NAO PARCEIROS\n";
		t--;
	}
}

