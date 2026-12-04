#include<bits/stdc++.h>
using namespace std;

#define MAXN 5005

int n,a[MAXN];

signed main(){
	scanf("%d",&n);
	for( int i = 1 ; i <= n ; i ++ ) scanf("%d",&a[i]);
	//每次找后面最小的来刷
	//猜测每次砍半
	vector< pair<int,int> > ans;
	for( int i = 1 ; i <= n ; i ++ ){
		while( 1 ){
			int minv = (int)1e9,id = 0;
			for( int j = i + 1 ; j <= n ; j ++ ){
				if( a[j] < a[i] )
					if( a[j] < minv ) minv = a[j],id = j;
			}
			if( !id ) break;
			int s = a[i] + a[id];
			a[i] = s / 2,a[id] = s - a[i];
			ans.emplace_back( make_pair( i , id ) );
		}
	}
	printf("%d\n",(int)ans.size());
	for( auto [i,j] : ans ) printf("%d %d\n",i,j);
	return 0;
}