#include<bits/stdc++.h>
using namespace std;

#define int long long
#define MAXN 1000005
#define mod 1000000007

const int V = 1000000;
int n,a[MAXN],cnt[MAXN],fac[MAXN],inv[MAXN],ifac[MAXN],f[MAXN];

inline int C( int n , int m ){ return fac[n] * ifac[m] % mod * ifac[n - m] % mod; }

signed main(){
	fac[0] = inv[1] = ifac[0] = 1;
	for( int i = 1 ; i < MAXN ; i ++ ) fac[i] = fac[i - 1] * i % mod;
	for( int i = 2 ; i < MAXN ; i ++ ) inv[i] = ( mod - mod / i ) * inv[mod % i] % mod;
	for( int i = 1 ; i < MAXN ; i ++ ) ifac[i] = ifac[i - 1] * inv[i] % mod;
	scanf("%lld",&n);
	for( int i = 1 ; i <= n ; i ++ ) scanf("%lld",&a[i]),cnt[a[i]] ++;
	for( int g = 1 ; g <= V ; g ++ )
		for( int i = 2 ; i * g <= V ; i ++ ) cnt[g] += cnt[i * g];
	for( int g = 1 ; g <= V ; g ++ ){
		// cerr << g << " " << cnt[g] << "\n";
		f[g] = fac[n - cnt[g]] * C( n , n - cnt[g] + 1 ) % mod * fac[cnt[g]] % mod;
		// cerr << g << " " << f[g] << "\n";
	}
	int ans = 0;
	for( int g = V ; g >= 1 ; g -- ){
		for( int i = 2 ; i * g <= V ; i ++ ) f[g] = ( f[g] - f[i * g] + mod ) % mod;
		// cerr << g << " " << f[g] << "\n";
		ans = ( ans + g * f[g] % mod ) % mod;
	}
	printf("%lld\n",ans);
	return 0;
}