#include<bits/stdc++.h>
using namespace std;

#define MAXN 1005

int k;

//方法论可知最小面积 2 有无限多个
//有一种四边形构造

signed main(){
	scanf("%d",&k);
	for( int i = 0 ; i < k ; i ++ ){
		puts("4");
		printf("%d 1\n1 0\n%d 1\n%d -1\n",i + 4,i,-i - 1);
	}
	return 0;
}