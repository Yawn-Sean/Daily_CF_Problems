#include<bits/stdc++.h>
using namespace std;

#define MAXN 600005

int n,que[MAXN],l = 300000,r = 300000;
char s[MAXN];

signed main(){
	scanf("%d%s",&n,s + 1);
	//直接贪心构造
	if( n == 1 ){ printf("1\n%c\n1",s[1]); return 0; }
	que[l] = que[r] = s[1] - '0',que[++r] = s[2] - '0';
	vector<int> ans;
	ans.emplace_back( l );
	ans.emplace_back( l + 1 );
	int now = r;
	for( int i = 3 ; i <= n ; i ++ ){
		if( now > l && que[now - 1] == s[i] - '0' ) now --;
		else if( now < r && que[now + 1] == s[i] - '0' ) now ++;
		else if( now == l ){
			que[-- l] = s[i] - '0';
			now --;
		}
		else{
			que[++ r] = s[i] - '0';
			now ++;
		}
		ans.emplace_back( now );
	}
	printf("%d\n",r - l + 1);
	for( int i = l ; i <= r ; i ++ ) printf("%d",que[i]);
	puts("");
	for( int ele : ans ) printf("%d ",ele - l + 1);
	return 0;
}