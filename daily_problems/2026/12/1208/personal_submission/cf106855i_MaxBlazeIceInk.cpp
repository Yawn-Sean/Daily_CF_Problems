#include<bits/stdc++.h>
using namespace std;

#define int long long
#define MAXN 100005

struct vec2{
	int x,y;
	inline vec2 operator +( vec2 B ){ return vec2{ x + B.x , y + B.y }; }
	inline vec2 operator -( vec2 B ){ return vec2{ x - B.x , y - B.y }; }
	inline int operator ^( vec2 B ){ return x * B.y - y * B.x; }
};

int n;

inline bool cmp( vec2 X , vec2 Y ){
	int posx = X.y > 0 || ( X.x > 0 && X.y == 0 );
	int posy = Y.y > 0 || ( Y.x > 0 && Y.y == 0 );
	if( posx != posy ) return posx > posy;
	return ( X ^ Y ) > 0;
}

inline bool cmp2( vec2 A , vec2 B ){ return A.y == B.y ? A.x < B.x : A.y < B.y; }

inline vector<vec2> Minkv( vector<vec2> A , vector<vec2> B ){
	int n = A.size(),m = B.size();
	int p = 0;
	for( int i = 1 ; i < n ; i ++ ) if( cmp2( A[i] , A[p] ) ) p = i;
	rotate( A.begin() , A.begin() + p , A.end() );
	p = 0;
	for( int i = 1 ; i < m ; i ++ ) if( cmp2( B[i] , B[p] ) ) p = i;
	rotate( B.begin() , B.begin() + p , B.end() );
	vector<vec2> C( n + m + 1 ),DA( n ),DB( m );
	C[0] = A[0] + B[0];
	//取差分，不要原地取
	for( int i = 0 ; i < n ; i ++ ) DA[i] = A[(i + 1) % n] - A[i];
	for( int i = 0 ; i < m ; i ++ ) DB[i] = B[(i + 1) % m] - B[i];
	merge( DA.begin() , DA.end() , DB.begin() , DB.end() , C.begin() + 1 , cmp );
	for( int i = 1 ; i < C.size() ; i ++ ) C[i] = C[i] + C[i - 1];
	C.pop_back();
	return C;
}

vector<vec2> Merge( int l , int r ){
	if( l == r ){
		vector<vec2> A(3);
		for( int i = 0 ; i < 3 ; i ++ )
			scanf("%lld%lld",&A[i].x,&A[i].y);
		//不能直接裸排
		if( ( ( A[1] - A[0] ) ^ ( A[2] - A[0] ) ) < 0 ) swap( A[1] , A[2] );
		// cerr << A[0].x << " " << A[0].y << " " << A[1].x << " " << A[1].y << " " << A[2].x << " " << A[2].y << "\n";
		return A;
	}
	int mid = ( l + r ) >> 1;
	vector<vec2> X = Merge( l , mid ),Y = Merge( mid + 1 , r );
	return Minkv( X , Y );
}

signed main(){
	scanf("%lld",&n);
	vector<vec2> Ans = Merge( 1 , n );
	int res = 0;
	for( vec2 v : Ans ){
		res = max( res , v.x * v.x + v.y * v.y );
	}
	printf("%lld\n",res);
	return 0;
}