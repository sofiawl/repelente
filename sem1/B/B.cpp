#include <bits/stdc++.h>
using namespace std;

int main(){
	cin.tie(0)->sync_with_stdio(0);

	string a, out;
	vector<int> freq(26, 0);
	cin >> a;

	for (int i=0; i<a.size(); i++){
		freq[a[i] - 'A']++; // 'A'== 65, então: 'A'-'A'==0, 'B'-'A'==1 e assim em diante até 'Z'==25
	}

	int freq_imp = 0;
	int imp_idx;
	for (int i=0; i<freq.size(); i++){
		if (freq[i]%2 == 1){
			freq_imp++;
			imp_idx = i;
		}
	}

	if (a.size()%2 == 1){
		if (freq_imp == 1){
			out.insert(0, freq[imp_idx], 'A' + imp_idx);
			a.erase(remove(a.begin(), a.end(),'A' + imp_idx), a.end());
			freq[imp_idx] = 0;
	} else {
			cout << "NO SOLUTION\n";
			return 0;		
		}
	} else {
			if (freq_imp > 0){
				cout << "NO SOLUTION\n";
				return 0;		
			}
	}

	
	string left, right;
	// se a freq for zero não é inserido
	for (int i=0; i<freq.size(); i++){
		string chuck(freq[i]/2, 'A' + i); // chuck(reterições, desse número)
		left += chuck;
		right += chuck;
	}

	reverse(left.begin(), left.end());

	cout << right + out + left << "\n";
}

/* 
caso impar AAABB, ou XABAB
se impar e existe somente uma frequencia impar: insert letra de freq impar e 
back e front insert para cada num da freq
senão: nao tem solucao

caso par BBAACC
se par e existe frequencia impar: nao tem solucao
senao insert back insert front para cada num da freq
*/

