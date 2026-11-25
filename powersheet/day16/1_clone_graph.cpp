// https://leetcode.com/problems/clone-graph/description/

/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/

class Solution {
public:

    Node* helper(Node* node, unordered_map<Node*, Node*>& mapper) {
        if(!node) return NULL;
        if(mapper.find(node)!=mapper.end()) return mapper[node];

        // create this a new node
        Node* newNode = new Node(node->val);
        mapper[node] = newNode;
        // iterate and reach end
        for(auto nei: node->neighbors) {
            Node* newNei = this->helper(nei, mapper);
            newNode->neighbors.push_back(newNei);
        }

        mapper[node]=newNode;
        return newNode;
    }


    Node* cloneGraph(Node* node) {
        unordered_map<Node*, Node*> mapper;
        return this->helper(node, mapper);
    }
};