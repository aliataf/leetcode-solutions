/*
 * Problem: 226. Invert Binary Tree
 * Link: https://leetcode.com/problems/invert-binary-tree/
 * Difficulty: Easy
 *
 * Description:
 * Given the root of a binary tree, invert the tree, and return its root.
 *
 * Example 1:
 * Image: https://assets.leetcode.com/uploads/2021/03/14/invert1-tree.jpg 911x301
 * Input: root = [4,2,7,1,3,6,9]
 * Output: [4,7,2,9,6,3,1]
 *
 * Example 2:
 * Image: https://assets.leetcode.com/uploads/2021/03/14/invert2-tree.jpg 761x182
 * Input: root = [2,1,3]
 * Output: [2,3,1]
 *
 * Example 3:
 * Input: root = []
 * Output: []
 *
 * Constraints:
 * - The number of nodes in the tree is in the range [0, 100].
 * - -100 <= Node.val <= 100
 */

#include <climits>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

// Definition for a binary tree node.
struct TreeNode {
  int val;
  TreeNode *left;
  TreeNode *right;
  TreeNode() : val(0), left(nullptr), right(nullptr) {}
  TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
  TreeNode(int x, TreeNode *left, TreeNode *right)
      : val(x), left(left), right(right) {}
};

class Solution {
public:
  /*
   * Approach: Recursive DFS
   *
   * Key Insight: Inverting a tree means every node swaps its two children,
   * and each child subtree is itself inverted. So the inverted tree at a node
   * is: left = inverted right subtree, right = inverted left subtree. The one
   * trap is that assigning root->left overwrites the original left pointer,
   * so it has to be saved first — otherwise both children end up pointing at
   * the same subtree and the original left subtree is lost.
   *
   * Strategy:
   * 1. Base case: an empty tree is its own inverse, return nullptr.
   * 2. Save the original left child in a local variable.
   * 3. Set root->left to the inverted right subtree.
   * 4. Set root->right to the inverted saved left subtree.
   * 5. Return root.
   *
   * Time Complexity: O(n) - every node is visited exactly once.
   * Space Complexity: O(h) - recursion stack, where h is the height of the
   * tree (O(n) in the worst case of a skewed tree).
   */
  TreeNode *invertTree(TreeNode *root) {
    if (root == nullptr) return nullptr;
    TreeNode *left = root->left;
    root->left = invertTree(root->right);
    root->right = invertTree(left);
    return root;
  }
};

// ============== Helper Functions ==============
const int NIL = INT_MIN;

// Builds a tree from a LeetCode-style level-order list (NIL marks a missing
// node).
TreeNode *buildTree(const vector<int> &vals) {
  if (vals.empty() || vals[0] == NIL) return nullptr;
  TreeNode *root = new TreeNode(vals[0]);
  queue<TreeNode *> q;
  q.push(root);
  size_t i = 1;
  while (!q.empty() && i < vals.size()) {
    TreeNode *node = q.front();
    q.pop();
    if (i < vals.size() && vals[i] != NIL) {
      node->left = new TreeNode(vals[i]);
      q.push(node->left);
    }
    i++;
    if (i < vals.size() && vals[i] != NIL) {
      node->right = new TreeNode(vals[i]);
      q.push(node->right);
    }
    i++;
  }
  return root;
}

// Serializes a tree back to a LeetCode-style level-order list.
string toString(TreeNode *root) {
  vector<string> out;
  queue<TreeNode *> q;
  q.push(root);
  while (!q.empty()) {
    TreeNode *node = q.front();
    q.pop();
    if (node == nullptr) {
      out.push_back("null");
      continue;
    }
    out.push_back(to_string(node->val));
    q.push(node->left);
    q.push(node->right);
  }
  while (!out.empty() && out.back() == "null") out.pop_back();

  string res = "[";
  for (size_t i = 0; i < out.size(); i++) {
    if (i > 0) res += ",";
    res += out[i];
  }
  return res + "]";
}

void deleteTree(TreeNode *root) {
  if (root == nullptr) return;
  deleteTree(root->left);
  deleteTree(root->right);
  delete root;
}

// ============== Test Cases ==============
int main() {
  Solution solution;

  // Test Case 1
  TreeNode *root1 = solution.invertTree(buildTree({4, 2, 7, 1, 3, 6, 9}));
  cout << "Test 1: " << toString(root1) << endl;
  // Expected: [4,7,2,9,6,3,1]
  deleteTree(root1);

  // Test Case 2
  TreeNode *root2 = solution.invertTree(buildTree({2, 1, 3}));
  cout << "Test 2: " << toString(root2) << endl;
  // Expected: [2,3,1]
  deleteTree(root2);

  // Test Case 3: empty tree
  TreeNode *root3 = solution.invertTree(buildTree({}));
  cout << "Test 3: " << toString(root3) << endl;
  // Expected: []

  // Test Case 4: single node
  TreeNode *root4 = solution.invertTree(buildTree({1}));
  cout << "Test 4: " << toString(root4) << endl;
  // Expected: [1]
  deleteTree(root4);

  // Test Case 5: only a left child becomes only a right child
  TreeNode *root5 = solution.invertTree(buildTree({1, 2}));
  cout << "Test 5: " << toString(root5) << endl;
  // Expected: [1,null,2]
  deleteTree(root5);

  // Test Case 6: left-skewed tree becomes right-skewed
  TreeNode *root6 = solution.invertTree(buildTree({1, 2, NIL, 3}));
  cout << "Test 6: " << toString(root6) << endl;
  // Expected: [1,null,2,null,3]
  deleteTree(root6);

  // Test Case 7: unbalanced tree with missing nodes
  TreeNode *root7 = solution.invertTree(buildTree({1, 2, 3, NIL, 4, 5}));
  cout << "Test 7: " << toString(root7) << endl;
  // Expected: [1,3,2,null,5,4]
  deleteTree(root7);

  return 0;
}
