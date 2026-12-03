class Solution {
public:
    queue<int> q;
    vector<int> group_degree;
    vector<vector<int>> main_map;

    void decreaseDegree(vector<int> &mp, vector<int> &degree, vector<int> &group, int &curr){
        for(auto &a : mp){
            degree[a] -= 1;
            if(group[a] != -1) group_degree[group[a]]--;
            if(group[a] == -1){
                if(degree[a] == 0) q.push(a);
            }else if(group_degree[group[a]] == 0){
                q.push(main_map[group[a]][0]);
            }
        }
    }

    void handleGroup(vector<vector<int>> &beforemp, vector<int> &degree, vector<int> &mp, vector<int> &ans, vector<int> &group){
        queue<int> curr_q;
        unordered_set<int> st;
        for(auto &a : mp){
            if(degree[a] == 0) curr_q.push(a);
            st.insert(a);
        }
        
        while(!curr_q.empty()){
            auto it = curr_q.front();
            curr_q.pop();
            ans.push_back(it);
            degree[it] = -1;
            
            for(auto &a : beforemp[it]){
                degree[a] -= 1;
                if(group[a] != -1 && group[a] != group[it]){
                    group_degree[group[a]]--;
                    if(group_degree[group[a]] == 0) q.push(main_map[group[a]][0]);
                }
                if(degree[a] == 0){
                    if(st.find(a) != st.end()){
                        curr_q.push(a);
                    }else if(group[a] == -1) q.push(a);
                }
            }
        }
    }

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        vector<vector<int>> mp(m);
        main_map.resize(m);
        vector<vector<int>> beforemp(n);
        vector<int> degree(n, 0);
        vector<int> ans;
        group_degree.resize(m, 0);
        for(int i = 0; i < n; i++){
            if(group[i] >= 0) main_map[group[i]].push_back(i);
            degree[i] += beforeItems[i].size();
            for(auto &a : beforeItems[i]){
                if(group[i] != -1 && group[a] != group[i]){
                    group_degree[group[i]] += 1;
                }
                beforemp[a].push_back(i);
            }
        }
        for(int i = 0; i < n; i++){
            if(degree[i] == 0) q.push(i);
        }

        while(!q.empty()){
            auto it = q.front();
            q.pop();
            // degree can be 0 or -1 as pushed to q must be 0 but can be part of group and can be included
            if(degree[it] != -1){
                if(group[it] == -1){
                    ans.push_back(it);
                    degree[it] = -1;
                    decreaseDegree(beforemp[it], degree, group, it);
                }else if(group_degree[group[it]] == 0){
                    //non group members
                    handleGroup(beforemp, degree, main_map[group[it]], ans, group);
                }
            }
        }
        vector<int> emptyArry;
        return ans.size() < n ? emptyArry : ans;
    }
};

 // check for the 0 degrees values and add them to queue 
 // once a num is pulled out of queue and added to list mark degree as -1 so that it cant be picked again
 // remove the degrees of the numbers from which they need to come before so that they can be added to the queues 
 // create a single queue unversal and one queue which will be inititated inside the group handling function