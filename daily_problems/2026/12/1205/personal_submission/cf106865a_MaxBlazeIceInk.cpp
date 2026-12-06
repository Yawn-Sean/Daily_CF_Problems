#include<bits/stdc++.h>
using namespace std;

#define MAXN 300005

int n,q,dif[MAXN];
char s[MAXN],t[MAXN];

int minn[MAXN << 2],tag[MAXN << 2];

inline void update( int t , int k ){ minn[t] += k,tag[t] += k; }

inline void push_down( int t ){
	if( tag[t] ) update( t << 1 , tag[t] ),update( t << 1 | 1 , tag[t] );
	tag[t] = 0;
}

void modify( int t , int l , int r , int L , int R , int k ){
	if( L <= l && r <= R ){ update( t , k ); return; }
	push_down( t );
	int mid = ( l + r ) >> 1;
	if( L <= mid ) modify( t << 1 , l , mid , L , R , k );
	if( R > mid ) modify( t << 1 | 1 , mid + 1 , r , L , R , k );
	minn[t] = min( minn[t << 1] , minn[t << 1 | 1] );
}

inline long long solve1(){
	long long p = 1,res = 0;
	for( int i = 1 ; i <= n ; i ++ ){
		if( s[p] != t[i] ){
			// cerr << p << " " << i << "\n";
			while( p <= n && s[p] != t[i] ) p ++;
			if( p > n ) return -1;
			res += p - i;
		}
		while( p <= i ) p ++;
	}
	return res;
}

void build( int t , int l , int r ){
	if( l == r ){ minn[t] = dif[l]; return; }
	int mid = ( l + r ) >> 1;
	build( t << 1 , l , mid ),build( t << 1 | 1 , mid + 1 , r );
	minn[t] = min( minn[t << 1] , minn[t << 1 | 1] );
}

inline void solve(){
	scanf("%d%d%s%s",&n,&q,s + 1,t + 1);
	for( int i = 1 ; i <= n ; i += 2 ) s[i] = 'A' + 'B' - s[i],t[i] = 'A' + 'B' - t[i];
	dif[n] = 0;
	for( int i = n - 1 ; i >= 1 ; i -- ){
		dif[i] = dif[i + 1];
		dif[i] += s[i] != s[i + 1];
		dif[i] -= t[i] != t[i + 1];
	}
	if( n > 1 ) build( 1 , 1 , n - 1 );
	long long p = solve1();
	if( p == -1 ) puts("NO");
	else printf("YES\n%lld\n",p);
	for( int i = 1 ; i <= q ; i ++ ){
		char modi[3]; int p; scanf("%s%d",modi + 1,&p);
		if( modi[1] == 'X' ){
			if( p > 1 ){
				if( s[p] == s[p - 1] ){
					modify( 1 , 1 , n - 1 , 1 , p - 1 , 1 );
				}
				else
					modify( 1 , 1 , n - 1 , 1 , p - 1 , -1 );
			}
			if( p < n ){
				if( s[p] == s[p + 1] ){
					modify( 1 , 1 , n - 1 , 1 , p , 1 );
				}
				else
					modify( 1 , 1 , n - 1 , 1 , p , -1 );
			}
			s[p] = 'A' + 'B' - s[p];
		}
		else{
			if( p > 1 ){
				if( t[p] == t[p - 1] ){
					modify( 1 , 1 , n - 1 , 1 , p - 1 , -1 );
				}
				else
					modify( 1 , 1 , n - 1 , 1 , p - 1 , 1 );
			}
			if( p < n ){
				if( t[p] == t[p + 1] ){
					modify( 1 , 1 , n - 1 , 1 , p , -1 );
				}
				else
					modify( 1 , 1 , n - 1 , 1 , p , 1 );
			}
			t[p] = 'A' + 'B' - t[p];
		}
		if( s[n] == t[n] ){
			if( minn[1] >= 0 ) puts("YES");
			else puts("NO");
		}
		else puts("NO");
	}
	for( int i = 1 ; i <= 4 * n ; i ++ )
		minn[i] = tag[i] = 0;
}

signed main(){
	int t; scanf("%d",&t);
	while( t -- ) solve();
	return 0;
}