class Solution {
public:
    string lexGreaterPermutation(string s, string target) {
        unordered_map<char,int> freq;

        int n = s.size();
        int m = target.size();

        for(int i = 0; i < n; i++)
            freq[s[i]]++;

        string ans = "";

        for(int i = 0; i < m; i++) {

            if(freq[target[i]] > 0) {

                if(i < m - 1) {
                    ans += target[i];
                    freq[target[i]]--;
                }
                else {
                    bool found = false;

                    for(char c = target[i] + 1; c <= 'z'; c++) {
                        if(freq[c] > 0) {
                            ans += c;
                            freq[c]--;
                            found = true;
                            break;
                        }
                    }

                    if(!found) {
                        // Backtrack
                        for(int j = i - 1; j >= 0; j--) {

                            // Restore target[j]
                            freq[target[j]]++;

                            // Remove it from ans
                            ans.pop_back();

                            // Try to make this position bigger
                            for(char c = target[j] + 1; c <= 'z'; c++) {

                                if(freq[c] > 0) {
                                    ans += c;
                                    freq[c]--;

                                    // Fill remaining positions
                                    for(char x = 'a'; x <= 'z'; x++) {
                                        if(freq[x] > 0) {
                                            ans += string(freq[x], x);
                                        }
                                    }

                                    return ans;
                                }
                            }
                        }

                        return "";
                    }
                }
            }
            else {

                bool found = false;

                for(char c = target[i] + 1; c <= 'z'; c++) {
                    if(freq[c] > 0) {
                        ans += c;
                        freq[c]--;
                        found = true;
                        break;
                    }
                }

                if(!found) {
                    // Backtrack
                    for(int j = i - 1; j >= 0; j--) {

                        freq[target[j]]++;
                        ans.pop_back();

                        for(char c = target[j] + 1; c <= 'z'; c++) {

                            if(freq[c] > 0) {
                                ans += c;
                                freq[c]--;

                                for(char x = 'a'; x <= 'z'; x++) {
                                    if(freq[x] > 0) {
                                        ans += string(freq[x], x);
                                    }
                                }

                                return ans;
                            }
                        }
                    }

                    return "";
                }

                // Fill remaining characters
                for(char c = 'a'; c <= 'z'; c++) {
                    if(freq[c] > 0 && ans.size() < m) {
                        ans += string(freq[c], c);
                        freq[c] = 0;
                    }
                }

                return ans;
            }
        }

        return "";
    }
};