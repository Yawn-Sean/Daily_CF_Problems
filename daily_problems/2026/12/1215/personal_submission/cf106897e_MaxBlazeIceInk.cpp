#include<bits/stdc++.h>
using namespace std;

#define MAXN 2505
#define double long double

int n,a[MAXN],bigp[MAXN],vis[MAXN];
int ps[15] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47},S[MAXN];

inline void solve(){
	scanf("%d",&n);
	for( int i = 1 ; i <= n ; i ++ ){
		scanf("%d",&a[i]);
		S[i] = bigp[i] = 0;
		int tmp = a[i];
		for( int j = 2 ; j * j <= tmp ; j ++ ){
			if( tmp % j == 0 ){
				while( tmp % j == 0 ) tmp /= j;
				if( j > 50 ) bigp[i] = j;
				else{
					for( int k = 0 ; k < 15 ; k ++ )
						if( ps[k] == j ) S[i] |= 1 << k;
				}
			}
		}
		if( tmp > 1 ){
			if( tmp <= 50 ){
				for( int k = 0 ; k < 15 ; k ++ )
					if( ps[k] == tmp ) S[i] |= 1 << k;
			}
			else bigp[i] = tmp;
		}
	}
	double ans = -1;
	for( int SS = 0 ; SS < 1 << 15 ; SS ++ ){
		double res = 1;
		for( int i = 0 ; i < 15 ; i ++ ) if( SS >> i & 1 ) res *= ps[i];
		bool flg = 0;
		vector<int> A;
		for( int i = 1 ; i <= n ; i ++ ){
			if( SS & S[i] ) continue;
			if( !bigp[i] ){ flg = 1; break; }
			if( !vis[bigp[i]] ) 
			res *= bigp[i],vis[bigp[i]] = 1,A.emplace_back( bigp[i] );
		}
		for( int ele : A ) vis[ele] = 0;
		if( flg ) continue;
		if( ans < 0 ) ans = res;
		else ans = min( ans , res );
		// cerr << ans << "\n";
	}
	printf("%LE\n",ans);
}

signed main(){
	int t; scanf("%d",&t);
	while( t -- ) solve();
	return 0;
}