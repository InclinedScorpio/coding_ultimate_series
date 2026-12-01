// https://leetcode.com/problems/task-scheduler/description/

class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {

        unordered_map<char, int> store;
        for(char task: tasks) {
            store[task]++;
        }

        priority_queue<pair<int, char>> heap;
        for(auto c: store) {
            heap.push({c.second, c.first});
        }


        queue<pair<int, pair<int, char>>> q;
        

        int taskCompleted=0, hop=0;

        while(taskCompleted!=tasks.size()) {
            // check if queue has something
            while(!q.empty() && q.front().first<=hop) {
                heap.push(q.front().second);
                q.pop();
            }
            if(!heap.empty()) {
                // heap has something = pull top and it's a hop
                ++taskCompleted;
                pair<int, char> heapTop = heap.top();
                int heapTopVal = heapTop.first;
                heap.pop();
                if(heapTop.first>1)
                    q.push({1+n+hop, {heapTop.first-1, heapTop.second}});
                hop++;
            } else {
                // heap is empty increment hop to front of queue
                hop=(q.front().first - hop)+hop;
            }
        }
        return hop;
    }
};

// Max heap

// A, 4 - will be free at 4
// B, 5 - will be free at 5
// C, 6

// so FCFS

// queue


// A, A, A, A, B, B, B, B, C , C

// n=2



// 2, C

// Queue-> when to active what -> <3, 4,A>, <4, 3, B>
// A, B, C, A