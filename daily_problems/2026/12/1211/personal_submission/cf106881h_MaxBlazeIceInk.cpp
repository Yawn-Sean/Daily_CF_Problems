#include<bits/stdc++.h>
#include<cassert>
using namespace std;

#define int long long
#define MAXN 200005
#define LOGN 19

int n,q,a[MAXN],s[LOGN][MAXN],st[LOGN][MAXN],lg2[MAXN];

inline int query( int l , int r ){
	int len = lg2[r - l + 1];
	return max( st[len][l] , st[len][r - ( 1 << len ) + 1] );
}

signed main(){
	lg2[0] = -1;
	for( int i = 1 ; i < MAXN ; i ++ ) lg2[i] = lg2[i >> 1] + 1;
	scanf("%lld",&n);
	for( int i = 1 ; i <= n ; i ++ ) scanf("%lld",&a[i]),st[0][i] = a[i];
	for( int j = 1 ; j < 19 ; j ++ )
		for( int i = 1 ; i + ( 1 << j ) - 1 <= n ; i ++ )
			st[j][i] = max( st[j - 1][i] , st[j - 1][i + ( 1 << ( j - 1 ) )] );
	for( int j = 1 , len = 2 ; j < 19 ; j ++ , len *= 2 )
		for( int l = 1 ; l + len - 1 <= n ; l ++ )
			s[j][l] = ( l > len ? s[j][l - len] : 0 ) + st[j][l];
	scanf("%lld",&q);
	for( int i = 1 ; i <= q ; i ++ ){
		int l,r,res = 0,ext = 0,cnt = 0; scanf("%lld%lld",&l,&r); int L = l,R = r;
		ext = ( r - l + 1 ) % 2 ? a[r] : 0;
		if( ext ) r --;
		int tail = 0;
		//有可能转到队首
		for( int j = 1 ; j <= 18 ; j ++ ){
			//保证 [l,r] 的区间长度是 1 << j 的倍数
			if( cnt == R - L - 1 ){ res += query( L , R ); break; }
			if( cnt == R - L ) break;
			int c = ( r - l + 1 ) / ( 1 << j );
			cnt += c;
			if( r - ( 1 << j ) + 1 >= 1 )
				res += s[j][r - ( 1 << j ) + 1] - s[j][l] + st[j][l];
			// cerr << res << "\n";
			// cerr << c << " " << ext << "\n";
			if( tail ){
				if( c % 2 ){
					cnt ++;
					res += ext = max( ext , st[j][r - ( 1 << j ) + 1] );
					r -= 1 << j;		
				}
				else{
					tail = 0;
				}
			}
			else
			if( c % 2 == 0 && ext ){
				cnt ++;
				res += ext = max( ext , st[j][l] );
				l += 1 << j;
				cnt ++;
				res += ext = max( ext , st[j][r - ( 1 << j ) + 1] );
				r -= 1 << j;
				tail = 1;
			}
			else if( c % 2 && ext ){
				cnt ++;
				res += ext = max( ext , st[j][l] );
				l += 1 << j;
			}
			else if( c % 2 ){
				ext = st[j][r - ( 1 << j ) + 1];
				r -= 1 << j;
			}
		}
		printf("%lld\n",res);
	}
	return 0;
}