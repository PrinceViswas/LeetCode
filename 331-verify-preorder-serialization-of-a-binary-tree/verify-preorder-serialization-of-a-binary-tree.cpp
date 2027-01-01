class Solution {
public:
    bool isValidSerialization(string preorder) {
        int slots = 1;
        int n = preorder.size();
        for (int i = 0; i < n; ) {
            int j = i;
            while (j < n && preorder[j] != ',') ++j;
            string tok = preorder.substr(i, j - i);
            if (--slots < 0) return false;
            if (tok != "#") slots += 2;
            i = j + 1;
        }
        return slots == 0;
    }
};