//
//  CF2252D.cpp
//  
//
//  Created by lukas on 25/12/2026.
//

#include <stdio.h>
#include <iostream>
#include <algorithm>
using namespace std;
#define int long long
int n,a[200005],d[200005];
void solve(){
    scanf("%lld",&n);
    for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
    for(int i=1;i<n;i++) d[i]=a[i+1]-a[i];
    for(int i=1;i<n;){
        int j=i;
        while(j<n&&(d[j]&1)==(d[i]&1)) j++;
        sort(d+i,d+j);
        i=j;
    }
    printf("%lld ",a[1]);
    int res=a[1];
    for(int i=1;i<n;i++){
        res+=d[i];
        printf("%lld ",res);
    }
    printf("\n");
}
signed main(){
    int T=1;
    scanf("%lld",&T);
    while(T--)solve();
    return 0;
}
