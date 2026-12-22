#include<bits/stdc++.h>
using namespace std;

#define MAXN 200005

int n,a[MAXN],c[MAXN],vis[MAXN];

inline void solve(){
	scanf("%d",&n);
	for( int i = 1 ; i <= n ; i ++ ) scanf("%d",&a[i]);
	for( int i = 1 ; i <= n ; i ++ ) scanf("%d",&c[i]);
	int ans = 0;
	for( int i = 1 ; i <= n ; i ++ ){
		if( !vis[i] ){
			int now = i,wr = 0,cnt = 0;
			while( 1 ){
				cnt ++;
				wr += c[now] != c[a[now]];
				vis[now] = 1;
				now = a[now];
				if( vis[now] ) break;
			}
			ans += cnt - 1 + wr / 2;
			// cerr << cnt << " " << wr << "\n";
		}
	}
	printf("%d\n",ans);
	for( int i = 1 ; i <= n ; i ++ ) vis[i] = 0;
}

//猜测答案是每个置换环的异色数量额外贡献 1

signed main(){
	int t; scanf("%d",&t);
	while( t -- ) solve();
	return 0;
}