#include<bits/stdc++.h>
using namespace std;

vector<vector<int>> dp(5005,vector<int>(5005,INT_MIN));
vector<vector<int>> rl(5005,vector<int>(5005,INT_MIN));
vector<int> nums(5005);
int n;


void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>nums[i];
        rl[i][i]=nums[i];
        dp[i][i]=nums[i];
    }
    for(int len=2;len<=n;len++){
        for(int l=1;l+len-1<=n;l++){
            int r=l+len-1;
            rl[l][r]=rl[l][r-1]^rl[l+1][r];
            int max_dp=max(dp[l][r-1],dp[l+1][r]);
            int max_cur=max(rl[l][r],dp[l][r]);
            dp[l][r]=max(max_dp,max_cur);
        }
    }

    int t;
    cin>>t;
    while(t--){
        int l,r;
        cin>>l>>r;
        cout<<dp[l][r]<<'\n';
    }


    return;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int _=1;
    while(_--) solve();

    return 0;
}