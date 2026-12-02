#include "common.h"


class Solution {
public:
    int maxClothes(int ropeLength, vector<int>& widths) {

        sort(widths.begin(), widths.end());

        long long used = 0;
        int count = 0;

        for (int width : widths) {

            if (used + width > ropeLength)
                break;

            used += width;
            count++;
        }

        return count;
    }
};
