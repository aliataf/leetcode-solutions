/*
 * Problem: 347. Top K Frequent Elements
 * Link: https://leetcode.com/problems/top-k-frequent-elements/
 * Difficulty: Medium
 *
 * Description:
 * Given an integer array nums and an integer k, return the k most frequent
 * elements. You may return the answer in any order.
 *
 * Example 1:
 * Input: nums = [1,1,1,2,2,3], k = 2
 * Output: [1,2]
 *
 * Example 2:
 * Input: nums = [1], k = 1
 * Output: [1]
 *
 * Example 3:
 * Input: nums = [1,2,1,2,1,2,3,1,3,2], k = 2
 * Output: [1,2]
 *
 * Constraints:
 * - 1 <= nums.length <= 10^5
 * - -10^4 <= nums[i] <= 10^4
 * - k is in the range [1, the number of unique elements in the array].
 * - It is guaranteed that the answer is unique.
 *
 * Follow up: Your algorithm's time complexity must be better than O(n log n),
 * where n is the array's size.
 */

#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

class Solution {
public:
  /*
   * Approach: Count With a Hash Map, Then Sort by Frequency
   *
   * Key Insight: The problem splits into two independent steps: find how
   * often each value occurs, then pick the k values with the largest counts.
   * A hash map gives the counts in one pass, and once they are copied into a
   * vector of (value, count) pairs, sorting that vector by count in
   * descending order puts the answer in the first k positions.
   *
   * Strategy:
   * 1. Count the occurrences of every number in a hash map.
   * 2. Copy the map's (value, count) entries into a vector.
   * 3. Sort the vector by count, highest first.
   * 4. Take the value from each of the first k entries.
   *
   * Time Complexity: O(n + k log k) - where k is the number of unique values;
   * O(n log n) in the worst case when all values are distinct.
   * Space Complexity: O(k) - the map and the vector each hold one entry per
   * unique value.
   */
  vector<int> topKFrequent(vector<int> &nums, int k) {
    vector<int> res;
    unordered_map<int, int> mp;

    for (int num : nums) {
      mp[num]++;
    }

    vector<pair<int, int>> vec(mp.begin(), mp.end());

    sort(vec.begin(), vec.end(), [](const auto &a, const auto &b) {
      return a.second > b.second;
    });

    for (int i = 0; i < k; i++) {
      res.push_back(vec[i].first);
    }

    return res;
  }
};

// ============== Test Cases ==============
// The answer may come back in any order, so sort it before printing.
void printResult(vector<int> result) {
  sort(result.begin(), result.end());
  cout << "[";
  for (size_t i = 0; i < result.size(); ++i) {
    cout << result[i];
    if (i < result.size() - 1) cout << ",";
  }
  cout << "]" << endl;
}

int main() {
  Solution solution;

  // Test Case 1
  vector<int> nums1 = {1, 1, 1, 2, 2, 3};
  cout << "Test 1: ";
  printResult(solution.topKFrequent(nums1, 2));
  // Expected: [1,2]

  // Test Case 2: single element
  vector<int> nums2 = {1};
  cout << "Test 2: ";
  printResult(solution.topKFrequent(nums2, 1));
  // Expected: [1]

  // Test Case 3: the two top values have equal counts
  vector<int> nums3 = {1, 2, 1, 2, 1, 2, 3, 1, 3, 2};
  cout << "Test 3: ";
  printResult(solution.topKFrequent(nums3, 2));
  // Expected: [1,2]

  // Test Case 4: negative numbers
  vector<int> nums4 = {-1, -1, -2, -2, -2, 5};
  cout << "Test 4: ";
  printResult(solution.topKFrequent(nums4, 1));
  // Expected: [-2]

  // Test Case 5: k equals the number of unique elements
  vector<int> nums5 = {4, 4, 7, 9, 9, 9};
  cout << "Test 5: ";
  printResult(solution.topKFrequent(nums5, 3));
  // Expected: [4,7,9]

  // Test Case 6: the most frequent value appears last in the input
  vector<int> nums6 = {3, 0, 1, 0, 8, 8, 8};
  cout << "Test 6: ";
  printResult(solution.topKFrequent(nums6, 2));
  // Expected: [0,8]

  return 0;
}
