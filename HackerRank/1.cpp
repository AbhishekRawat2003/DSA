#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int sockMerchant(int n, vector<int> ar)
{
    unordered_map<int, int> mp;
    for (auto num : ar)
    {
        mp[num]++;
    }
    int ans=0;
    for(auto num: mp){
        int sum=0;
        if(num.second>1){
            sum=num.second/2;
        }
        ans+=sum;
    }

    return ans;
}
int main()
{
    vector<int> ar = {1, 2, 1, 2, 1, 3, 2};
    int n = 7;
    cout << sockMerchant(n, ar) << endl;
    return 0;
}