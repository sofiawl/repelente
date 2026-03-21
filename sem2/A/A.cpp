#include <bits/stdc++.h>
using namespace std;

int main(){
    cin.tie(0)->sync_with_stdio(0);
    
    int n;
    cin >> n;
    
    deque<int> fifo_dq, lifo_dq;
    priority_queue<int> prio;
    
    bool fifo_ok = true, lifo_ok = true, prio_ok = true;
    
    for(int i = 0; i < n; i++){
        int tipo, idade;
        cin >> tipo >> idade;
        
        if(tipo == 0){
            fifo_dq.push_back(idade);
            lifo_dq.push_back(idade);
            prio.push(idade);
        } else {
            if(fifo_ok){
                if(!fifo_dq.empty() && fifo_dq.front() == idade) fifo_dq.pop_front();
                else fifo_ok = false;
            }
            if(lifo_ok){
                if(!lifo_dq.empty() && lifo_dq.back() == idade) lifo_dq.pop_back();
                else lifo_ok = false;
            }
            if(prio_ok){
                if(!prio.empty() && prio.top() == idade) prio.pop();
                else prio_ok = false;
            }
        }
    }
    
    int valid = fifo_ok + lifo_ok + prio_ok;
    
    if(valid > 1)  cout << "ambiguous\n";
    else if(valid == 0) cout << "unknown\n";
    else if(fifo_ok) cout << "fifo\n";
    else if(lifo_ok) cout << "lifo\n";
    else cout << "priority\n";
    
    return 0;
}

/*
 *
 *
 *
 * */
