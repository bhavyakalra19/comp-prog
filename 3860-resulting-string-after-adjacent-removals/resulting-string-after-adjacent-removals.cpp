class Solution {
public:
    string resultingString(string s) {
        stack<char> st;
        for(auto &a : s){
            if(st.empty()){
                st.push(a);
            }else{
                int x = abs((int)(a - st.top()));
                if(x == 1 || (x == 25 && (a == 'a' || a == 'z'))){
                    st.pop();
                }else{
                    st.push(a);
                }
            }
        }
        int n = st.size();
        string ans(n, 'a');
        int i = n-1;
        while(!st.empty()){
            ans[i] = st.top();
            i--;
            st.pop();
        }
        return ans;
    }
};