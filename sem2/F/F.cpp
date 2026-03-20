#include <bits/stdc++.h>
using namespace std;

int main(){

	int n;
	cin >> n;

	char = c;
	int idx = 0;
	deque<int> deq;
	while(n>0){
		cin >> c;
		switch(c){
			case 'm':
				int qnt;
				cin >> qnt;
				idx += qnt;
			case 'i':
				int qnt, num;
				cin >> qnt >> num;
				deque.insert(num, deq.begin()+idx, deq.begin()+idx+qnt);
			case 'd':
				deque.erase(deq.begin()+idx);
			case 'q':
				cout << deq[idx];
		}
		n--;
	}
}
