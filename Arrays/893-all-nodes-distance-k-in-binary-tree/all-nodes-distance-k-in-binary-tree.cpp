/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Solution {
public:
    void attachParent(TreeNode* parent, TreeNode* root,
                      unordered_map<TreeNode*, TreeNode*>& p) 
    {
        if (!root)
            return;
        p[root] = parent;
        attachParent(root, root->left, p);
        attachParent(root, root->right, p);
    }
    vector<int> distanceK(TreeNode* root, TreeNode* target, int k) 
    {
        unordered_map<TreeNode*, TreeNode*> p;
        attachParent(nullptr, root, p);
        queue<pair<TreeNode*, int>> q;
        unordered_set<TreeNode*> visited;
        vector<int> result;

        q.push({target, 0});
        visited.insert(target);
        while (!q.empty()) {
            
            auto [node, dist] = q.front();
            q.pop();
            if (dist == k) {
                result.push_back(node->val);
                continue;
            }
            TreeNode* neighbours[3] = {
             node->left,
            node->right,
            p.count(node) ? p[node] : nullptr
        };
        for (TreeNode* nb : neighbours) {
            if (nb && !visited.count(nb)) {
                visited.insert(nb);
                q.push({nb, dist + 1});
                
            }
        }
    }
        return result;
    }
};