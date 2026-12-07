#include<bits/stdc++.h>
using namespace std;

#define MAXN 100005

int n,q,f[MAXN];
char s[MAXN];

int find( int x ){ return f[x] == x ? x : f[x] = find( f[x] ); }

signed main(){
	int t; scanf("%d",&t);
	while( t -- ){
	scanf("%d",&n);
	if( n % 2 == 0 )
	printf("%d %d\n",n / 2,n / 2 * 2);
	else printf("%d %d\n",n / 2,n);
}
	return 0;
}