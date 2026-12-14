#include<bits/stdc++.h>
using namespace std;

#define int long long
#define mod 998244353

int a,b;

//不难猜到答案

inline void solve(){
	scanf("%lld%lld",&a,&b);
	printf("%lld ",a * ( a + 1 ) / 2 + b * ( b + 1 ) / 2);
	if( a > b ) swap( a , b );
	if( a == 1 ){
		if( b == 1 ) puts("2");
		else if( b == 2 ) puts("3");
		else puts("2");
	}
	else if( a == 2 ){
		if( b == 2 ) puts("6");
		else if( b == 3 ) puts("4");
		else puts("3");
	}
	else{
		if( a == b ) puts("4");
		else if( b == a + 1 ) puts("3");
		else puts("2");
	}
	//原则：每对相同字符都必须产生贡献
}

signed main(){
	int t; scanf("%lld",&t);
	while( t -- ) solve();
	return 0;
}