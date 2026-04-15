#include <bits/stdc++.h>
using namespace std;

int main(){

	int n;
	cin >> n; // 10

//   v
// 3 4 3
//
// cout 3 4 5 4
	char c;
	int idx = 0;
  int qnt, num;
	deque<int> deq;
	while(n>0){
		cin >> c;
		switch(c){
			case 'm':
				cin >> qnt;
				idx += qnt; 
        break;
			case 'i': 
				cin >> qnt >> num;
				deq.insert(deq.begin()+idx, qnt, num);
			  break;
      case 'd':
				deq.erase(deq.begin()+idx);
        break;
			case 'q':
				cout << deq[idx] << "\n"; // 3
        break; 
		}
		n--;
	}
}
