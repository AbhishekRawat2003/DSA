/*Count the Clothes Visible

Difficulty: Medium

A rope has sections numbered 0 to ropeLength - 1, each 1 meter long.

Clothes are hung one after another. A cloth hung later lies on top of every cloth hung earlier.

Each cloth is given as clothes[i] = [L, W]. It covers sections L, L+1, ..., L+W-1.

A cloth is visible if at least one of its sections is not covered by any cloth hung after it. Partially visible and fully visible both count.

Return the number of visible clothes.


Cases:

Example 1

Input:  ropeLength = 10, clothes = [[0,4],[6,3],[1,5],[6,4],[7,2]]
Output: 4

Explanation: The covered sections are 0–3, 6–8, 1–5, 6–9 and 7–8. The cloth [6,3] is fully covered by [6,4], so it is hidden. The other four each have at least one visible section.

Example 2

Input:  ropeLength = 10, clothes = [[2,6],[0,4],[4,6]]
Output: 2

Explanation: The cloth [2,6] covers sections 2–7. It is hidden by [0,4] (sections 0–3) and [4,6] (sections 4–9) together, even though neither hides it alone.

Example 3

Input:  ropeLength = 5, clothes = [[0,5],[1,3]]
Output: 2

Explanation: The last cloth is always visible. The first cloth still shows sections 0 and 4.

Constraints
1 <= ropeLength <= 10^4
1 <= clothes.length <= 10^4
0 <= L
1 <= W
L + W <= ropeLength
Follow-up

Can you solve it in O(N + M) time, where N is ropeLength and M is the number of clothes?
*/

#include "common.h"

class Solution {
public:
    int getVisibleCount(int ropeLength, vector<vector<int>>& clothes) {
        // nxt[s] = s ya uske baad ka pehla section jo abhi uncovered hai
        vector<int> nxt(ropeLength + 2);
        
        iota(nxt.begin(), nxt.end(), 0);

        auto find = [&](int x) {
            while (nxt[x] != x) {
                nxt[x] = nxt[nxt[x]];
                x = nxt[x];
            }
            return x;
        };

        int count = 0;
        for (int i = (int)clothes.size() - 1; i >= 0; i--) { 
            int lo = clothes[i][0];
            int hi = min(lo + clothes[i][1], ropeLength);
            int s = find(lo);
            if (s < hi) {
                count++;
                while (s < hi) {           
                    nxt[s] = s + 1;
                    s = find(s + 1);
                }
            }
        }
        return count;
    }
};