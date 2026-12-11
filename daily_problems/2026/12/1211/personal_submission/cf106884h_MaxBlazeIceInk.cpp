#include<bits/stdc++.h>
#include<cassert>
using namespace std;

#define int long long
#define MAXN 200005
#define LOGN 19

int l,r;

inline int check( int x ){
	int p = sqrtl( x );
	while( p * p < x ) p ++;
	return p * p - x;
}

inline void solve(){
	scanf("%lld%lld",&l,&r);
	if( l == r ){ printf("%lld\n",check( l ) + 1); return; }
	if( l == r - 1 ){
		printf("%lld\n",min( { check( l ) + 1 , check( r ) + 1 , check( l * r ) + 2 } ));
	}
	else{
		//答案不超过 3
		//两个数乘起来是平方数，中间必然有平方数
		int p = sqrtl( l );
		while( p * p < l ) p ++;
		if( p * p <= r ){ puts("1"); return; }
		if( p * p == r + 1 ){ puts("2"); return; }
		puts("3");
	}
}

signed main(){
	int t; scanf("%lld",&t);
	while( t -- ) solve();
	return 0;
}