/*
 * Problem: 219. Contains Duplicate II
 * Link: https://leetcode.com/problems/contains-duplicate-ii/
 * Difficulty: Easy
 *
 * Description:
 * Given an integer array nums and an integer k, return true if there are two
 * distinct indices i and j in the array such that nums[i] == nums[j] and
 * abs(i - j) <= k.
 *
 * Example 1:
 * Input: nums = [1,2,3,1], k = 3
 * Output: true
 *
 * Example 2:
 * Input: nums = [1,0,1,1], k = 1
 * Output: true
 *
 * Example 3:
 * Input: nums = [1,2,3,1,2,3], k = 2
 * Output: false
 *
 * Constraints:
 * - 1 <= nums.length <= 10^5
 * - -10^9 <= nums[i] <= 10^9
 * - 0 <= k <= 10^5
 */

#include <iostream>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
  /*
   * Approach: Hash Map of Last Seen Index
   *
   * Key Insight: For any value, the only earlier occurrence worth comparing
   * against is the most recent one — it is the closest to the current index,
   * so if it is not within k, no older occurrence can be either. That means
   * one index per value is enough state.
   *
   * Strategy:
   * 1. Walk the array left to right, keeping a map from value to the last
   *    index where it appeared.
   * 2. At index i, if nums[i] is already in the map and i - mp[nums[i]] <= k,
   *    we found a nearby duplicate: return true.
   * 3. Otherwise record (or overwrite) mp[nums[i]] = i and continue.
   * 4. If the loop finishes, no such pair exists: return false.
   *
   * Time Complexity: O(n) - single pass with O(1) average map operations.
   * Space Complexity: O(n) - the map holds at most one entry per distinct
   * value.
   */
  bool containsNearbyDuplicate(vector<int>& nums, int k) {
    unordered_map<int, int> mp;
    for (int i = 0; i < nums.size(); i++) {
      int num = nums[i];
      if (mp.contains(num) && i - mp[num] <= k) {
        return true;
      }
      mp[num] = i;
    }

    return false;
  }
};

// ============== Test Cases ==============
int main() {
  Solution solution;
  cout << boolalpha;

  // Test Case 1
  vector<int> nums1 = {1, 2, 3, 1};
  cout << "Test 1: " << solution.containsNearbyDuplicate(nums1, 3) << endl;
  // Expected: true

  // Test Case 2: adjacent duplicates
  vector<int> nums2 = {1, 0, 1, 1};
  cout << "Test 2: " << solution.containsNearbyDuplicate(nums2, 1) << endl;
  // Expected: true

  // Test Case 3: duplicates exist but are too far apart
  vector<int> nums3 = {1, 2, 3, 1, 2, 3};
  cout << "Test 3: " << solution.containsNearbyDuplicate(nums3, 2) << endl;
  // Expected: false

  // Test Case 4: k = 0 can never be satisfied by distinct indices
  vector<int> nums4 = {1, 1};
  cout << "Test 4: " << solution.containsNearbyDuplicate(nums4, 0) << endl;
  // Expected: false

  // Test Case 5: single element
  vector<int> nums5 = {7};
  cout << "Test 5: " << solution.containsNearbyDuplicate(nums5, 5) << endl;
  // Expected: false

  // Test Case 6: far first pair, close later pair (last index must be updated)
  vector<int> nums6 = {1, 2, 3, 4, 1, 1};
  cout << "Test 6: " << solution.containsNearbyDuplicate(nums6, 1) << endl;
  // Expected: true

  return 0;
}
