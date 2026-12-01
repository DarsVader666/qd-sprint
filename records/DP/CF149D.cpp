#include<bits/stdc++.h>
using namespace std;
const int N=1e9+7;
string s;
static int dp[705][705][3][3]={};//黑蓝红三种颜色
static constexpr int cc[]={0,1,0,2,0};//黑蓝，蓝黑，黑红，红黑，黑黑
static constexpr int c[]={0,1,1,0,2,1,2,2,0,0};//黑蓝，蓝黑，黑红，红黑，黑黑

void solve(){
    cin>>s;
    int n=s.size();
    s.insert(s.begin(),'A');
    for(int i=1;i<n;i++){
        if(s[i]=='('&&s[i+1]==')'){
            for(int temp=0;temp<4;temp++){
                dp[i][i+1][cc[temp]][cc[temp+1]]=1;
            }
        }
    }
    for(int len=4;len<=n;len+=2){
        for(int l=1;l<=n-len+1;l++){
            int r=len+l-1;
            //先判断最外层是不是成立
            if(s[l]=='('&&s[r]==')'){
                for(int t=0;t<4;t++){//四种颜色找一圈
                    for(int tt=0;tt<9;tt++){
                        if(c[tt]==cc[t]&&cc[t]) continue;
                        if(c[tt+1]==cc[t+1]&&cc[t+1]) continue;
                        //这里应该怎么计算？
                        dp[l][r][cc[t]][cc[t+1]]+=dp[l+1][r-1][c[tt]][c[tt+1]];//可达，方案数加上来
                        dp[l][r][cc[t]][cc[t+1]]%=N;
                    }
                }
            }
            //int max_jb=INT_MIN;
            for(int k=l+1;k<=l+len-2;k++){
                if(s[k]==')'&&s[k+1]=='('){//找分割点
                    for(int t=0;t<9;t++){//固定一边找另一边
                        for(int tt=0;tt<9;tt++){
                            int lr=c[t+1],rl=c[tt];
                            if(c[t+1]==c[tt]&&c[tt]) continue;//两个相邻括号同色，直接跳过
                            dp[l][r][c[t]][c[tt+1]]+=dp[l][k][c[t]][c[t+1]]*dp[l][k][c[tt]][c[tt+1]];//又是一个可行的
                            dp[l][r][c[t]][c[tt+1]]%=N;//取模;
                        }
                    }
                }
            }
            
        }

    }
    int cnt=0;
    for(int t=0;t<9;t++){
        cnt+=dp[1][n][c[t]][c[t+1]];
        cnt%=N;
    }
    cout<<cnt<<'\n';




    return;
}




int main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int _=1;
    while(_--) solve();


    return 0;
}