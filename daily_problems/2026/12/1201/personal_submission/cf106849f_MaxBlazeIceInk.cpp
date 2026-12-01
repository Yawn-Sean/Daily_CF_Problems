#include<bits/stdc++.h>
using namespace std;

#define MAXN 200005

int n,a[MAXN],pre[MAXN],nxt[MAXN];
vector<int> A[MAXN];

signed main(){
	scanf("%d",&n);
	for( int i = 1 ; i <= n ; i ++ ) scanf("%d",&a[i]),A[a[i]].emplace_back( i );
	int ans = n,dif = 0;
	for( int i = 1 ; i < n ; i ++ ) dif += a[i] != a[i + 1];
	for( int i = 1 ; i <= n ; i ++ ){
		int l = 0,tmp = dif;
		while( l < A[i].size() ){
			int r = l;
			while( r + 1 < (int)A[i].size() && A[i][r + 1] == A[i][r] + 1 ) r ++;
			if( A[i][l] > 1 ) tmp --;
			if( A[i][r] < n ) tmp --;
			if( A[i][l] > 1 && A[i][r] < n && a[A[i][l] - 1] != a[A[i][r] + 1] ) tmp ++;
			// cerr << tmp << "\n";
			l = r + 1;
		}
		// cerr << i << " " << tmp << "\n";
		ans = min( ans , tmp );
	}
	printf("%d\n",ans);
	return 0;
}