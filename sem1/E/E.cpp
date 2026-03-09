#include <bits/stdc++.h>
using namespace std;

int main(){
	int a, b, c;
	cin >> a >> b >> c;

	if (a == 0 && b == 0)
		cout << b-c << "\n";
	else if (b == 1)
		cout << a-b-c << "\n";
	else
		cout << a-(b*c) << "\n";
}

/*
 * sempre em ordem não decrescente
 *
 * 0  -  1  -  3   = -4
 *
 *
 * 1  -  2  x  3   = -5
 * 
 * 6  -  6  x  6   = -30
 * 
 * 2  -  3  x  8   = -22
 *
 * 0  -  6  x  6   = -36
 *
 * 0  ?  0  -  6   = -6  
 *
 * 0     0     0   = 0
 *
 *
 * */
