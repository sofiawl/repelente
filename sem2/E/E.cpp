#include <bits/stdc++.h>
using namespace std;


int main(){
	cin.tie(0)->sync_with_stdio(0);
	int t;
	cin >> t; // 2

	int tam, num, dist, form;
	vector<int> maxdist(t, INT_MIN); // maior dist entre form e cair
	vector<int> mindist(t, INT_MIN); // maior menor dist entre form e cair
	int j = 0;
	while(t>j){ 
		cin >> tam >> num; // 10 3

		int i = num;
		while(i>0){
			cin >> form; // 5
			int dist = tam-form; // 5
			if (form > dist && form > maxdist[j]) 
				maxdist[j] = form;  
			else if (dist > maxdist[j])
				maxdist[j] = dist; // 7

			if (dist < form && mindist[j] < dist) 
				mindist[j] = dist; 
			else if (form <= dist && mindist[j] < form)
				mindist[j] = form; // 3
			i--;
		}
		j++;
	}


	for(int i=0; i<t; i++){
		cout << mindist[i] << " " << maxdist[i] << "\n";
	}

	
}

/*
 *	
 *
 * */
