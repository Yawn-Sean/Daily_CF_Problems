#include<bits/stdc++.h>
using namespace std;

#define int long long
#define MAXN 800005

int n,k,a[MAXN],s[MAXN],S[MAXN],scnt,tr[MAXN],cnt[MAXN],dif[MAXN];

inline void add( int x , int k ){ for( ; x <= scnt ; x += x & -x ) tr[x] += k; }
inline int sum( int x ){ int ret = 0; for( ; x ; x -= x & -x ) ret += tr[x]; return ret; }

inline void solve(){
	scanf("%lld%lld",&n,&k);
	for( int i = 1 ; i <= n ; i ++ ) scanf("%lld",&a[i]),s[i] = s[i - 1] + a[i] - k;
	for( int i = 0 ; i <= n ; i ++ ) S[++scnt] = s[i],S[++scnt] = s[i] - 1,S[++scnt] = s[i] + 1,S[++scnt] = s[i] + 2;
	//修改过
	s[0] = 0;
	sort( S + 1 , S + scnt + 1 );
	scnt = unique( S + 1 , S + scnt + 1 ) - ( S + 1 );
	for( int i = 0 ; i <= n ; i ++ ) s[i] = lower_bound( S + 1 , S + scnt + 1 , s[i] ) - S;
	// for( int i = 0 ; i <= n ; i ++ ) cerr << S[s[i]] << " ";
	cerr << "\n";
	//统计有多少对
	add( s[0] , 1 );
	int ans = 0,res = 0;
	for( int i = 1 ; i <= n ; i ++ ) ans += sum( s[i] ),add( s[i] , 1 );
	res = ans;
	//统计相差恰好为 1 的数对数量。从左往右移动的时候，只有两个元素有关的部分被计算了
	cnt[s[0]] = 1;
	for( int i = 1 ; i < n ; i ++ ){
		//i 推到 i+1
		dif[i + 1] = -cnt[s[i] + 1],cnt[s[i]] ++;
	}
	for( int i = 0 ; i <= scnt ; i ++ ) cnt[i] = 0;
	for( int i = n ; i > 1 ; i -- ){
		cnt[s[i]] ++;
		// cerr << i << " " << cnt[s[i - 1] - 1] << " " << cnt[s[i - 1]] << "\n";
		// cerr << S[s[i - 1]] << " " << S[s[i - 1] - 1] << "\n";
		dif[i] += cnt[s[i - 1] - 1];
	}
	//-1 -2 -2 1 -2
	//0 -1 -3 -5 -4 -6
	// cerr << res << "\n";
	for( int i = 1 ; i <= n ; i ++ ) dif[1] += S[s[i]] == -1;
	// ans = max( ans , res + delt[1] );
	for( int i = 1 ; i <= n ; i ++ ) res += dif[i],ans = max( ans , res );
	printf("%lld\n",ans);
	for( int i = 0 ; i <= max( n , scnt ) ; i ++ ) a[i] = s[i] = S[i] = tr[i] = cnt[i] = dif[i] = 0;
	scnt = 0;
}

signed main(){
	int t; scanf("%lld",&t);
	while( t -- ) solve();
	return 0;
}