#include <bits/stdc++.h>
using namespace std;

int main(){
  int t;
  cin >> t;

  int bread, hamb, chick, priceHamb, priceChick, val;
  while(t>0){
    cin >> bread >> hamb >> chick >> priceHamb >> priceChick;
    int twoBread = bread/2;
    int completeHamb = 0;
    int completeChick = 0;
    if (priceHamb > priceChick){
      for (int i=0; i<hamb && twoBread != 0; i++){
        completeHamb++;
        hamb--;
        twoBread--;
      }
      
      for (int i=0; i<chick && twoBread != 0; i++){
        completeChick++;
        chick--;
        twoBread--;
      }
    }
    else {
      for (int i=0; i<chick && twoBread != 0; i++){
        completeChick++;
        chick--;
        twoBread--;
      }

      for (int i=0; i<hamb && twoBread != 0; i++){
        completeHamb++;
        hamb--;
        twoBread--;
      }      
    }

    val = completeHamb*priceHamb + completeChick*priceChick;
    cout << val << "\n";
    t--;
  }

}

/*
 *  3
 *  11 5 5 4 10
 *  11/2=5*10=50
 *
 *  4 6 2 3 9
 *  4/2=2*9=18
 *
 *
 *  1 100 100 100 100
 *  1/2=0*100=0
 * */
