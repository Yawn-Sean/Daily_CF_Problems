#include<bits/stdc++.h>
using namespace std;

#define MAXN 200005

int n,a[MAXN],pos[MAXN],neg[MAXN];

inline void solve(){
	scanf("%d",&n);
	for( int i = 0 ; i <= n ; i ++ ) pos[i] = neg[i] = 0;
	int zer = 0;
	for( int i = 1 ; i <= n ; i ++ ){
		scanf("%d",&a[i]);
		if( !a[i] ) zer = i;
		else if( a[i] > 0 ) pos[a[i]] = i;
		else neg[-a[i]] = i;
	}
	if( zer ){ printf("1 %d\n",zer); return; }
	for( int i = 1 ; i <= n ; i ++ ){
		if( pos[i] && neg[i] ){
			printf("2 %d %d\n",pos[i],neg[i]);
			return;
		}
	}
	//否则必然每个值都是二选一
	//考察 1 在的一侧，1~x x+1 必然是一个解
	//1 在一侧，2 在另一侧等等
	if( pos[1] ){
		for( int j = 2 ; j < n ; j ++ ){
			if( pos[j] && neg[j + 1] ){
				printf("3 %d %d %d\n",pos[1],pos[j],neg[j + 1]);
				return;
			}
		}
		//否则是正负正 pattern，选四个数
		for( int j = 3 ; j < n ; j ++ ){
			if( neg[j] && pos[j + 1] ){
				printf("4 %d %d %d %d\n",pos[1],neg[2],neg[j],pos[j + 1]);
				return;
			}
		}
	}
	else{
		for( int j = 2 ; j < n ; j ++ ){
			if( neg[j] && pos[j + 1] ){
				printf("3 %d %d %d\n",neg[1],neg[j],pos[j + 1]);
				return;
			}
		}
		for( int j = 3 ; j < n ; j ++ ){
			if( pos[j] && neg[j + 1] ){
				printf("4 %d %d %d %d\n",neg[1],pos[2],pos[j],neg[j + 1]);
				return;
			}
		}
	}
	puts("-1");
}

signed main(){
	int t; scanf("%d",&t);
	while( t -- ) solve();
	return 0;
}