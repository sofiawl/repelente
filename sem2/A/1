#include <bits/stdc++.h>
using namespace std;

int main(){
	cin.tie(0)->sync_with_stdio(0);
	int n;
	cin >> n;

	deque<int> dq;
	bool isFifo = false;
	bool isLifo = false;
	bool isPrio = false;
	int maxIdade = 0;

	for (int i=0; i<n; i++){
		int tipo, idade;
		cin >> tipo >> idade;
		if (tipo == 0){
			dq.push_back(idade);
			if (idade > maxIdade)
				maxIdade = idade;
		} else if (tipo == 1){	
			if (idade == maxIdade){
				isPrio = true;
				maxIdade = 0;
				// exclui um elemento mas percorre até n, suspeito
				
				for (int i=dq.size(); i<n; i++){
					if (dq[i] == idade){
						dq.erase(dq.begin()+i);
						
					}

					if (dq[i] > maxIdade)
						maxIdade = dq[i];
				}	
				continue;
			}
			if (dq.front() == idade){
				isFifo = true;
				dq.pop_front();
				continue;
			}
			if (dq.back() == idade){
				isLifo = true;
				dq.pop_back();
				continue;
			}
			cout << "unknown\n";
			return 1;
		}

	}


	if ((isPrio && (isFifo || isLifo)) || (isFifo && isLifo))
		cout << "ambiguous\n";
	else if (isPrio)
		cout << "priority\n";
	else if (isFifo)
		cout << "fifo\n";
	else
		cout << "lifo\n";

}


/*
 *
 *
 *
 * */
