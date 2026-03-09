#include <bits/stdc++.h>
using namespace std;

#define OP 1
#define IMP 2

int main(){
	
	int tamText, consult;
	cin >> tamText >> consult;
	string in;
	cin >> in;
	deque<char> text(in.begin(), in.end());

	int tipo, x; 
	string out = "";
	int firstNum = 0;
	for(int i=0; i<consult; i++){
		cin >> tipo >> x;

		if (x <= text.size()){
			if (tipo == IMP){			// n v		
								//abczsha     zshaabc     bczshaa
								
					//	2    +3-1 % 3 = 1	  //   V
				out += text[(firstNum+x-1)%tamText];      // abc   
				out += "\n";
			} else {

				firstNum = (firstNum + tamText - x) % tamText;    
			}
		}
	}

	cout << out;
}

/*3 3
abc
2 2   b
1 1   cab   
2 2   a

10 8
dsabzxalnl
2 4   b   
2 7   a   
1 2   subtext=nl text=dsabzxal text=nldsabzxal
2 7   z
1 1   subtext=l text=nldsabzxa text=lnldsabzxa
1 2   subtext=xa text=lnldsabz text=xalnldsabz
1 3   subtext=abz text=xalnlds text=abzxalnlds
2 5   a




abc  cab  bca  
bc   a    bca

 v
abc   c
 * */
