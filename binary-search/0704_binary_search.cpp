/*
 * Problem: 704. Binary Search
 * Link: https://leetcode.com/problems/binary-search/
 * Difficulty: Easy
 *
 * Description:
 * Given an array of integers nums which is sorted in ascending order, and an
 * integer target, write a function to search target in nums. If target exists,
 * then return its index. Otherwise, return -1.
 *
 * You must write an algorithm with O(log n) runtime complexity.
 *
 * Example 1:
 * Input: nums = [-1,0,3,5,9,12], target = 9
 * Output: 4
 * Explanation: 9 exists in nums and its index is 4
 *
 * Example 2:
 * Input: nums = [-1,0,3,5,9,12], target = 2
 * Output: -1
 * Explanation: 2 does not exist in nums so return -1
 *
 * Constraints:
 * - 1 <= nums.length <= 10^4
 * - -10^4 < nums[i], target < 10^4
 * - All the integers in nums are unique.
 * - nums is sorted in ascending order.
 */

#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
  /*
   * Approach: Binary Search on a Half-Open Range
   *
   * Key Insight: Because the array is sorted, comparing the middle element
   * with the target rules out half of the range at once. If the middle is too
   * large, so is everything to its right; if it is too small, so is
   * everything to its left.
   *
   * Strategy:
   * 1. Search the half-open range [left, right), starting with the whole
   *    array.
   * 2. If the middle element is the target, return its index.
   * 3. If it is greater than the target, set right to middle. The range
   *    excludes right, so this already drops the middle element.
   * 4. Otherwise, set left to middle + 1.
   * 5. If the range becomes empty, return -1.
   *
   * Time Complexity: O(log n) - each step halves the range.
   * Space Complexity: O(1) - only the range boundaries are stored.
   */
  int search(vector<int> &nums, int target) {
    int left = 0, right = nums.size();
    while (left < right) {
      int middle = (left + right) / 2;
      if (nums[middle] == target) {
        return middle;
      }
      if (nums[middle] > target) {
        right = middle;
      } else {
        left = middle + 1;
      }
    }

    return -1;
  }
};

// ============== Test Cases ==============
int main() {
  Solution solution;

  // Test Case 1
  vector<int> nums1 = {-1, 0, 3, 5, 9, 12};
  cout << "Test 1: " << solution.search(nums1, 9) << endl;
  // Expected: 4

  // Test Case 2: target is missing from the middle
  cout << "Test 2: " << solution.search(nums1, 2) << endl;
  // Expected: -1

  // Test Case 3: first element
  cout << "Test 3: " << solution.search(nums1, -1) << endl;
  // Expected: 0

  // Test Case 4: last element
  cout << "Test 4: " << solution.search(nums1, 12) << endl;
  // Expected: 5

  // Test Case 5: single element, found
  vector<int> nums2 = {5};
  cout << "Test 5: " << solution.search(nums2, 5) << endl;
  // Expected: 0

  // Test Case 6: target larger than every element
  cout << "Test 6: " << solution.search(nums1, 100) << endl;
  // Expected: -1

  return 0;
}
