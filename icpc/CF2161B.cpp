//
//  CF2161B.cpp
//  
//
//  Created by lukas on 25/12/2026.
//

#include <stdio.h>
#include <iostream>
#include <algorithm>
using namespace std;
int n;
char s[105][105];
void solve(){
    scanf("%d",&n);
    for(int i=1;i<=n;i++) scanf("%s",s[i]+1);
    int mx1=-1e9,mx2=-1e9,mn1=1e9,mn2=1e9;
    int cnt=0;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++) cnt+=(s[i][j]=='#');
    if(cnt==0){
        printf("YES\n");
        return;
    }
    if(cnt==4){
        cnt=0;
        for(int i=1;i<n;i++)
            for(int j=1;j<n;j++){
                if(s[i][j]=='#'&&s[i][j+1]=='#'&&s[i+1][j]=='#'&&s[i+1][j+1]=='#') cnt++;
            }
        if(cnt==1){
            printf("YES\n");
            return;
        }
    }
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++){
            if(s[i][j]!='#') continue;
            if(j+2<=n&&s[i][j]=='#'&&s[i][j+1]=='#'&&s[i][j+2]=='#'){
                printf("NO\n");
                return;
            }
            if(i+2<=n&&s[i][j]=='#'&&s[i+1][j]=='#'&&s[i+2][j]=='#'){
                printf("NO\n");
                return;
            }
            mx1=max(mx1,i+j);
            mx2=max(mx2,i-j);
            mn1=min(mn1,i+j);
            mn2=min(mn2,i-j);
        }
    if(mx1-mn1<=1||mx2-mn2<=1) printf("YES\n");
    else printf("NO\n");
}
int main(){
    int T=1;
    scanf("%d",&T);
    while(T--) solve();
    return 0;
}
