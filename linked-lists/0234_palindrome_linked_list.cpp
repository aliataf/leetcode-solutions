/*
 * Problem: 234. Palindrome Linked List
 * Link: https://leetcode.com/problems/palindrome-linked-list/
 * Difficulty: Easy
 *
 * Description:
 * Given the head of a singly linked list, return true if it is a palindrome or
 * false otherwise.
 *
 * Example 1:
 * Image: https://assets.leetcode.com/uploads/2021/03/03/pal1linked-list.jpg 422x62
 * Input: head = [1,2,2,1]
 * Output: true
 *
 * Example 2:
 * Image: https://assets.leetcode.com/uploads/2021/03/03/pal2linked-list.jpg 182x62
 * Input: head = [1,2]
 * Output: false
 *
 * Constraints:
 * - The number of nodes in the list is in the range [1, 10^5].
 * - 0 <= Node.val <= 9
 *
 * Follow up: Could you do it in O(n) time and O(1) space?
 */

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Definition for singly-linked list.
struct ListNode {
  int val;
  ListNode *next;
  ListNode() : val(0), next(nullptr) {}
  ListNode(int x) : val(x), next(nullptr) {}
  ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
public:
  /*
   * Approach: Copy to a String and Compare With Its Reverse
   *
   * Key Insight: A singly linked list can only be walked forwards, which is
   * what makes a palindrome check awkward. Copying the values into a string
   * gives random access, and then the list is a palindrome exactly when that
   * string equals its own reverse. This is safe here because every value is a
   * single digit (0 <= Node.val <= 9), so each node contributes exactly one
   * character and there is no ambiguity between, say, [1,12] and [11,2].
   *
   * Strategy:
   * 1. Walk the list and append each node's value to a string s.
   * 2. Keep a copy t of s, then reverse s in place.
   * 3. Return whether s equals t.
   *
   * Time Complexity: O(n) - one pass over the list, one reverse and one
   * comparison.
   * Space Complexity: O(n) - two strings of length n.
   */
  bool isPalindrome(ListNode *head) {
    ListNode *temp = head;
    string s = "";
    while (temp != nullptr) {
      s.append(to_string(temp->val));
      temp = temp->next;
    }
    string t = s;
    reverse(s.begin(), s.end());
    return s == t;
  }
};

// ============== Test Cases ==============
// Helper to create list
ListNode *createList(const vector<int> &vals) {
  if (vals.empty()) return nullptr;
  ListNode *head = new ListNode(vals[0]);
  ListNode *curr = head;
  for (size_t i = 1; i < vals.size(); ++i) {
    curr->next = new ListNode(vals[i]);
    curr = curr->next;
  }
  return head;
}

// Helper to free list
void deleteList(ListNode *head) {
  while (head) {
    ListNode *next = head->next;
    delete head;
    head = next;
  }
}

int main() {
  Solution solution;
  cout << boolalpha;

  // Test Case 1: even-length palindrome
  ListNode *head1 = createList({1, 2, 2, 1});
  cout << "Test 1: " << solution.isPalindrome(head1) << endl;
  // Expected: true
  deleteList(head1);

  // Test Case 2
  ListNode *head2 = createList({1, 2});
  cout << "Test 2: " << solution.isPalindrome(head2) << endl;
  // Expected: false
  deleteList(head2);

  // Test Case 3: single node
  ListNode *head3 = createList({7});
  cout << "Test 3: " << solution.isPalindrome(head3) << endl;
  // Expected: true
  deleteList(head3);

  // Test Case 4: odd-length palindrome
  ListNode *head4 = createList({1, 2, 3, 2, 1});
  cout << "Test 4: " << solution.isPalindrome(head4) << endl;
  // Expected: true
  deleteList(head4);

  // Test Case 5: mismatch only in the middle
  ListNode *head5 = createList({1, 2, 3, 4, 2, 1});
  cout << "Test 5: " << solution.isPalindrome(head5) << endl;
  // Expected: false
  deleteList(head5);

  // Test Case 6: all equal values
  ListNode *head6 = createList({0, 0, 0});
  cout << "Test 6: " << solution.isPalindrome(head6) << endl;
  // Expected: true
  deleteList(head6);

  return 0;
}
