#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

void solve(){
    int n;
    cin >> n;
    vector<int> a(n+1,0);
    for(int i = 1;i <= n;i++) cin >> a[i];
    set<int> s;
    for(int i = 1;i <= n;i++){
        auto it = s.lower_bound(a[i]);
        if(it != s.end()){
            cout << *(it)-1 << ' ';
        }else cout << n << ' ';
        s.insert(a[i]);
    }
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T = 1;
    // cin >> T;
    while(T --){
        solve();
    }
    return 0;
}