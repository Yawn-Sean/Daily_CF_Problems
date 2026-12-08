#include<bits/stdc++.h>
using namespace std;

#define int long long
#define MAXN 105

//任意对角线特征排序，i+j 绝对支配

int n,m,ans[MAXN][MAXN];

signed main(){
	scanf("%lld%lld",&n,&m);
	for( int S = 2 ; S <= n + m ; S ++ ){
		int c = 0;
		for( int i = 1 ; i <= n ; i ++ ){
			int j = S - i;
			if( j >= 1 && j <= m ){
				ans[i][j] = ( 1ll << S ) + c;
				c ++;	
			}
		}
	}
	for( int i = 1 ; i <= n ; i ++ , puts("") )
		for( int j = 1 ; j <= m ; j ++ )
			printf("%lld ",ans[i][j]);
	return 0;
}