#include<bits/stdc++.h>
using namespace std;

#define MAXN 200005

int n;
char s[MAXN];

signed main(){
	scanf("%s",s + 1); n = strlen( s + 1 );
	int c0 = 0,c1 = 0;
	for( int i = 1 ; i <= n ; i ++ ) c1 += s[i] == '1';
	int full = 0; c0 = n - c1;
	int maxx = 0,minn = n;
	for( int i = 1 ; i <= n ; i ++ ){
		if( full ) s[i] ^= 1;
		if( s[i] == '1' ) c1 --;
		else c0 --;
		swap( c0 , c1 );
		if( s[i] == '1' ) c1 ++;
		else c0 ++;
		full ^= 1;
		maxx = max( maxx , c1 );
		minn = min( minn , c1 );
		// cerr << c0 << " " << c1 << "\n";
	}
	printf("%d %d\n",minn,maxx);
	return 0;
}