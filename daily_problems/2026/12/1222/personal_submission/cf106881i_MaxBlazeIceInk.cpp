#include<bits/stdc++.h>
using namespace std;

#define MAXN 1000005
#define int long long

int n,a[MAXN],s[MAXN],st[MAXN],top,alika[MAXN],ans[MAXN];

inline void solve(){
	scanf("%lld",&n);
	for( int i = 1 ; i <= n ; i ++ ) scanf("%lld",&a[i]),s[i] = s[i - 1] + a[i] - i;
	st[++top] = 0,s[0] = 0;
	for( int r = 1 ; r <= n ; r ++ ){
		while( top > 1 && ( s[r] - s[st[top]] ) * ( st[top] - st[top - 1] ) <= ( s[st[top]] - s[st[top - 1]] ) * ( r - st[top] ) ) top --;
		alika[r] = st[top];
		st[++top] = r;
	}
	int R = n;
	for( int i = n ; i >= 1 ; i -- ){
		int Lim = a[i] + n - 1;
		while( R > 1 && ( Lim - R ) * ( R - alika[R] ) < ( s[R] - s[alika[R]] ) ) R --;
		ans[i] = n - R;
	}
	for( int i = 1 ; i <= n ; i ++ ) printf("%lld ",ans[i] + 1);
	puts("");
	for( int i = 1 ; i <= n ; i ++ ) a[i] = s[i] = st[i] = alika[i] = ans[i] = 0;
	top = 0;
}

signed main(){
	int t = 1; scanf("%lld",&t);
	while( t -- ) solve();
	return 0;
}