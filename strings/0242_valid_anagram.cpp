/*
 * Problem: 242. Valid Anagram
 * Link: https://leetcode.com/problems/valid-anagram/
 * Difficulty: Easy
 *
 * Description:
 * Given two strings s and t, return true if t is an anagram of s, and false
 * otherwise.
 *
 * Example 1:
 * Input: s = "anagram", t = "nagaram"
 * Output: true
 *
 * Example 2:
 * Input: s = "rat", t = "car"
 * Output: false
 *
 * Constraints:
 * - 1 <= s.length, t.length <= 5 * 10^4
 * - s and t consist of lowercase English letters.
 *
 * Follow up: What if the inputs contain Unicode characters? How would you
 * adapt your solution to such a case?
 */

#include <iostream>
#include <string>

using namespace std;

class Solution {
public:
  /*
   * Approach: Letter Frequency Counting With Early Exit
   *
   * Key Insight: Two strings are anagrams exactly when every letter appears
   * the same number of times in both. Once the lengths are known to be equal,
   * it is enough to count the letters of s up and the letters of t down: if
   * any count ever drops below zero, t has more of that letter than s. No
   * final pass over the counts is needed, because with equal lengths a
   * surplus of one letter in s would force a shortage of another, and that
   * shortage would already have been caught.
   *
   * Strategy:
   * 1. If the lengths differ, return false.
   * 2. Count each letter of s in a 26-entry array.
   * 3. For each letter of t, decrement its count; if the count becomes
   *    negative, return false.
   * 4. If the loop finishes, return true.
   *
   * Time Complexity: O(n) - one pass over each string.
   * Space Complexity: O(1) - the count array has a fixed size of 26.
   */
  bool isAnagram(string s, string t) {
    int m = s.length(), n = t.length();
    if (m != n) return false;
    int v[26] = {};
    for (int i = 0; i < m; i++) {
      v[s[i] - 'a']++;
    }
    for (int i = 0; i < m; i++) {
      v[t[i] - 'a']--;
      if (v[t[i] - 'a'] < 0) return false;
    }

    return true;
  }
};

// ============== Test Cases ==============
int main() {
  Solution solution;
  cout << boolalpha;

  // Test Case 1
  cout << "Test 1: " << solution.isAnagram("anagram", "nagaram") << endl;
  // Expected: true

  // Test Case 2
  cout << "Test 2: " << solution.isAnagram("rat", "car") << endl;
  // Expected: false

  // Test Case 3: different lengths
  cout << "Test 3: " << solution.isAnagram("ab", "a") << endl;
  // Expected: false

  // Test Case 4: single identical character
  cout << "Test 4: " << solution.isAnagram("a", "a") << endl;
  // Expected: true

  // Test Case 5: same letters, different counts
  cout << "Test 5: " << solution.isAnagram("aacc", "ccac") << endl;
  // Expected: false

  // Test Case 6: identical strings
  cout << "Test 6: " << solution.isAnagram("listen", "listen") << endl;
  // Expected: true

  // Test Case 7: same length, mismatch only at the last letter of t
  cout << "Test 7: " << solution.isAnagram("abcd", "abcz") << endl;
  // Expected: false

  return 0;
}
