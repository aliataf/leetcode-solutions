/*
 * Problem: 567. Permutation in String
 * Link: https://leetcode.com/problems/permutation-in-string/
 * Difficulty: Medium
 *
 * Description:
 * Given two strings s1 and s2, return true if s2 contains a permutation of s1,
 * or false otherwise.
 *
 * In other words, return true if one of s1's permutations is the substring of
 * s2.
 *
 * Example 1:
 * Input: s1 = "ab", s2 = "eidbaooo"
 * Output: true
 * Explanation: s2 contains one permutation of s1 ("ba").
 *
 * Example 2:
 * Input: s1 = "ab", s2 = "eidboaoo"
 * Output: false
 *
 * Constraints:
 * - 1 <= s1.length, s2.length <= 10^4
 * - s1 and s2 consist of lowercase English letters.
 */

#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
  /*
   * Approach: Fixed-Size Sliding Window With Letter Counts
   *
   * Key Insight: A substring of s2 is a permutation of s1 exactly when it has
   * the same length and the same count of every letter. So it is enough to
   * slide a window of length s1.length over s2 and compare letter counts,
   * and moving the window by one only changes two of those counts.
   *
   * Strategy:
   * 1. If s2 is shorter than s1, return false.
   * 2. Count the letters of s1 and of the first window of s2.
   * 3. If the counts match, return true.
   * 4. Slide the window: add the letter entering on the right, remove the
   *    letter leaving on the left, and compare the counts again.
   * 5. If no window matches, return false.
   *
   * Time Complexity: O(n) - where n is the length of s2; each step compares
   * 26 counts, which is a constant.
   * Space Complexity: O(1) - two count arrays with a fixed size of 26.
   */
  bool checkInclusion(string s1, string s2) {
    if (s2.size() < s1.size()) return false;
    int l = 0, r = s1.size();
    vector<int> v(26), vv(26);

    for (int i = l; i < r; i++) {
      v[s1[i] - 'a']++;
      vv[s2[i] - 'a']++;
    }

    if (compareTwoVectors(v, vv)) return true;

    while (r < s2.size()) {
      vv[s2[r] - 'a']++;
      vv[s2[l] - 'a']--;
      if (compareTwoVectors(v, vv)) return true;
      l++;
      r++;
    }

    return false;
  }

  bool compareTwoVectors(vector<int> &v1, vector<int> &v2) {
    for (int i = 0; i < v1.size(); i++) {
      if (v1[i] != v2[i]) return false;
    }

    return true;
  }
};

// ============== Test Cases ==============
int main() {
  Solution solution;
  cout << boolalpha;

  // Test Case 1
  cout << "Test 1: " << solution.checkInclusion("ab", "eidbaooo") << endl;
  // Expected: true

  // Test Case 2: both letters appear, but never next to each other
  cout << "Test 2: " << solution.checkInclusion("ab", "eidboaoo") << endl;
  // Expected: false

  // Test Case 3: s1 is longer than s2
  cout << "Test 3: " << solution.checkInclusion("abc", "ab") << endl;
  // Expected: false

  // Test Case 4: the match is the first window
  cout << "Test 4: " << solution.checkInclusion("abc", "cbaxyz") << endl;
  // Expected: true

  // Test Case 5: the match is the last window
  cout << "Test 5: " << solution.checkInclusion("abc", "xyzbca") << endl;
  // Expected: true

  // Test Case 6: same letters, but the counts differ
  cout << "Test 6: " << solution.checkInclusion("aab", "abbabb") << endl;
  // Expected: false

  // Test Case 7: single characters
  cout << "Test 7: " << solution.checkInclusion("a", "a") << endl;
  // Expected: true

  return 0;
}
