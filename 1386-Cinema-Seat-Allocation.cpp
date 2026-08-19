class Solution {
public:
    int maxNumberOfFamilies(int n, vector<vector<int>>& reservedSeats) {
        unordered_map<int, vector<int>> reserved;

        for (auto seat : reservedSeats) {
            reserved[seat[0]].push_back(seat[1]);
        }

        int answer = (n - reserved.size()) * 2;

        for (auto& row : reserved) {
            int mask = 0;

            for (int seat : row.second) {
                mask |= (1 << seat);
            }

            bool left = !(mask & ((1 << 2) | (1 << 3) | (1 << 4) | (1 << 5)));
            bool right = !(mask & ((1 << 6) | (1 << 7) | (1 << 8) | (1 << 9)));
            bool middle = !(mask & ((1 << 4) | (1 << 5) | (1 << 6) | (1 << 7)));

            if (left && right)
                answer += 2;
            else if (left || right || middle)
                answer += 1;
        }

        return answer;
    }
};
