/*
 * Problem: 238. Product of Array Except Self
 * Link: https://leetcode.com/problems/product-of-array-except-self/
 * Difficulty: Medium
 *
 * Description:
 * Given an integer array nums, return an array answer such that answer[i] is
 * equal to the product of all the elements of nums except nums[i].
 *
 * The product of any prefix or suffix of nums is guaranteed to fit in a 32-bit
 * integer.
 *
 * You must write an algorithm that runs in O(n) time and without using the
 * division operation.
 *
 * Example 1:
 * Input: nums = [1,2,3,4]
 * Output: [24,12,8,6]
 *
 * Example 2:
 * Input: nums = [-1,1,0,-3,3]
 * Output: [0,0,9,0,0]
 *
 * Constraints:
 * - 2 <= nums.length <= 10^5
 * - -30 <= nums[i] <= 30
 * - The input is generated such that answer[i] is guaranteed to fit in a 32-bit
 *   integer.
 *
 * Follow up: Can you solve the problem in O(1) extra space complexity? (The
 * output array does not count as extra space for space complexity analysis.)
 */

#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
  /*
   * Approach: Prefix and Suffix Products in a Single Pass
   *
   * Key Insight: The product of everything except nums[i] is the product of
   * the elements to its left times the product of the elements to its right.
   * Both can be kept as running products, and since each one only needs to be
   * multiplied into the output once, the left-to-right and right-to-left
   * sweeps can share one loop: every position is visited once from each side,
   * and the order of the two visits does not matter.
   *
   * Strategy:
   * 1. Fill the output with 1 and start both running products at 1.
   * 2. At step i, multiply v[i] by the product of the elements before it.
   * 3. Multiply nums[i] into the left product, after it has been used.
   * 4. Do the same from the right for the mirrored index n - i - 1.
   *
   * Time Complexity: O(n) - a single pass over the array.
   * Space Complexity: O(1) - two running products; the output array does not
   * count as extra space.
   */
  vector<int> productExceptSelf(vector<int> &nums) {
    int n = nums.size();
    vector<int> v(n, 1);
    int fromLeft = 1, fromRight = 1;
    for (int i = 0; i < n; i++) {
      v[i] *= fromLeft;
      fromLeft *= nums[i];
      v[n - i - 1] *= fromRight;
      fromRight *= nums[n - i - 1];
    }

    return v;
  }
};

// ============== Test Cases ==============
void printResult(const vector<int> &result) {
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
  vector<int> nums1 = {1, 2, 3, 4};
  cout << "Test 1: ";
  printResult(solution.productExceptSelf(nums1));
  // Expected: [24,12,8,6]

  // Test Case 2: one zero
  vector<int> nums2 = {-1, 1, 0, -3, 3};
  cout << "Test 2: ";
  printResult(solution.productExceptSelf(nums2));
  // Expected: [0,0,9,0,0]

  // Test Case 3: minimum length
  vector<int> nums3 = {5, 7};
  cout << "Test 3: ";
  printResult(solution.productExceptSelf(nums3));
  // Expected: [7,5]

  // Test Case 4: two zeros
  vector<int> nums4 = {0, 4, 0};
  cout << "Test 4: ";
  printResult(solution.productExceptSelf(nums4));
  // Expected: [0,0,0]

  // Test Case 5: odd length, both sweeps meet at the middle element
  vector<int> nums5 = {2, 3, 5};
  cout << "Test 5: ";
  printResult(solution.productExceptSelf(nums5));
  // Expected: [15,10,6]

  // Test Case 6: negative numbers
  vector<int> nums6 = {-2, -3, 4, -1};
  cout << "Test 6: ";
  printResult(solution.productExceptSelf(nums6));
  // Expected: [12,8,-6,24]

  return 0;
}
