#include <iostream>
#include <vector>
using namespace std;

class Solution
{
public:
    int maxNumberOfFamilies(int n, vector<vector<int>> &reservedSeats)
    {
        

    }
};
int main()
{
    vector<vector<int>> reservedSeats = {{1, 2}, {1, 3}, {1, 8}, {2, 6}, {3, 1}, {3, 10}};
    int n = 3;
    Solution s;
    cout << s.maxNumberOfFamilies(n, reservedSeats) << endl;

    return 0;
}