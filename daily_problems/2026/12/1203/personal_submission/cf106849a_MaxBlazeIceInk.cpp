#include<bits/stdc++.h>
using namespace std;

#define MAXN 400005

int n,S[MAXN],len,a[MAXN],delt[MAXN][3],col[MAXN];

signed main(){
	scanf("%d",&n);
	puts("2"); fflush( stdout );
	if( n % 2 || n % 4 == 0 ){
		for( int i = 1 ; i <= n ; i ++ ){
			if( i % 4 == 1 || i % 4 == 2 ) a[i] = 1;
			else a[i] = 2;
		}
		//太短了也得标上
		col[1] = col[2] = 1;
		col[0] = col[3] = 2;
	}
	else if( n % 4 == 2 ){
		for( int i = 1 ; i <= n ; i ++ ){
			if( i % 4 == 1 || i % 4 == 0 ) a[i] = 1;
			else a[i] = 2;
		}
		//太短了也得标上
		col[1] = col[0] = 1;
		col[2] = col[3] = 2;
	}
	for( int i = 1 ; i <= n ; i ++ ) printf("%d ",a[i]),col[i % 4] = a[i];
	for( int i = 0 ; i < 4 ; i ++ ){
		delt[i][col[( i + 3 ) % 4]] = -1;
		delt[i][col[( i + 1 ) % 4]] = 1;
	}
	puts(""); fflush( stdout );
	int q; scanf("%d",&q);
	for( int i = 1 ; i <= q ; i ++ ){
		int len; scanf("%d",&len);
		for( int j = 1 ; j <= len ; j ++ ) scanf("%d",&S[j]);
		//枚举一个 mod 4 的余数
		for( int st = 0 ; st < 4 ; st ++ ){
			//给定上一步的余数，下一步的颜色，可以确定方向
			if( col[st] != S[1] ) continue;
			int now = st,maxd = 0,mind = 0,nowd = 0;
			for( int j = 2 ; j <= len ; j ++ ){
				int d = delt[now][S[j]];
				nowd += d;
				maxd = max( maxd , nowd );
				mind = min( mind , nowd );
				now = ( now + d + 4 ) % 4;
			}
			if( maxd <= n - 1 && mind >= -(n - 1) && maxd - mind + 1 == n ){
				int real_st = -mind + 1;
				if( real_st % 4 == st ){
					int now = real_st;
					printf("%d ",now);
					for( int j = 2 ; j <= len ; j ++ ){
						int d = delt[now % 4][S[j]];
						now += d;
						printf("%d ",now);
					}
					puts(""); fflush( stdout );
					break;
				}
			}
		}
	}
	return 0;
}