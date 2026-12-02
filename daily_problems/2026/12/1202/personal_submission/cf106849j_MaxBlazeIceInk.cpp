#include<bits/stdc++.h>
using namespace std;

#define MAXN 200005

int r,c;

signed main(){
	scanf("%d%d",&r,&c);
	if( r == 2 || c == 2 ){ puts("*"); return 0; }
	if( r != c ){ puts("1 1"); return 0; }
	if( r <= 4 ){ puts("*"); return 0; }
	puts("1 2");
	/*
	*****
	*****
	*****
	*****
	*****
	*/
	return 0;
}