#include<bits/stdc++.h>
using namespace std;

#define MAXN 500005

int n;
char s[MAXN];

inline void solve(){
	//意识到诈骗花费 3 分钟
	scanf("%s",s + 1); n = strlen( s + 1 );
	int c = 0;
	for( int i = 1 ; i <= n ; i ++ ) c += s[i] - '0',c %= 3;
	if( c == 0 && ( s[n] - '0' ) % 2 == 0 ){ puts("YES"); }
	else puts("NO");
}

signed main(){
	int t; scanf("%d",&t);
	while( t -- ) solve();
	return 0;
}