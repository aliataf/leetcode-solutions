/*
 * Problem: 167. Two Sum II - Input Array Is Sorted
 * Link: https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/
 * Difficulty: Medium
 *
 * Description:
 * You are given a 1-indexed array of integers numbers that is already sorted in
 * non-decreasing order.
 *
 * Find two numbers such that they add up to a specific target number. Let these
 * two numbers be numbers[index1] and numbers[index2] where
 * 1 <= index1 < index2 <= numbers.length.
 *
 * Return the indices of the two numbers index1 and index2 as an integer array
 * [index1, index2] of length 2.
 *
 * The tests are generated such that there is exactly one solution. You may not
 * use the same element twice.
 *
 * Your solution must use only constant extra space.
 *
 * Example 1:
 * Input: numbers = [2,7,11,15], target = 9
 * Output: [1,2]
 * Explanation: The sum of 2 and 7 is 9. Therefore, index1 = 1, index2 = 2. We
 * return [1, 2].
 *
 * Example 2:
 * Input: numbers = [2,3,4], target = 6
 * Output: [1,3]
 * Explanation: The sum of 2 and 4 is 6. Therefore index1 = 1, index2 = 3. We
 * return [1, 3].
 *
 * Example 3:
 * Input: numbers = [-1,0], target = -1
 * Output: [1,2]
 * Explanation: The sum of -1 and 0 is -1. Therefore index1 = 1, index2 = 2. We
 * return [1, 2].
 *
 * Constraints:
 * - 2 <= numbers.length <= 3 * 10^4
 * - -1000 <= numbers[i] <= 1000
 * - numbers is sorted in non-decreasing order.
 * - -1000 <= target <= 1000
 * - The tests are generated such that there is exactly one solution.
 */

#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
  /*
   * Approach: Two Pointers From Both Ends
   *
   * Key Insight: Because the array is sorted, comparing the sum of the two
   * ends with the target always rules out one element. If the sum is too
   * large, numbers[r] is too big even with the smallest remaining partner, so
   * it can be dropped. If the sum is too small, numbers[l] is too small even
   * with the largest remaining partner, so it can be dropped instead.
   *
   * Strategy:
   * 1. Start l at the first element and r at the last.
   * 2. If numbers[l] + numbers[r] is greater than target, move r left.
   * 3. If it is less than target, move l right.
   * 4. Otherwise the pair is found: return both positions, 1-indexed.
   *
   * Time Complexity: O(n) - each step discards one element.
   * Space Complexity: O(1) - only two indices are stored.
   */
  vector<int> twoSum(vector<int> &numbers, int target) {
    int l = 0, r = numbers.size() - 1;
    while (l <= r) {
      if (numbers[l] + numbers[r] > target) {
        r--;
      } else if (numbers[l] + numbers[r] < target) {
        l++;
      } else {
        return {l + 1, r + 1};
      }
    }

    return {};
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
  vector<int> numbers1 = {2, 7, 11, 15};
  cout << "Test 1: ";
  printResult(solution.twoSum(numbers1, 9));
  // Expected: [1,2]

  // Test Case 2: the pair is at both ends
  vector<int> numbers2 = {2, 3, 4};
  cout << "Test 2: ";
  printResult(solution.twoSum(numbers2, 6));
  // Expected: [1,3]

  // Test Case 3: negative target, minimum length
  vector<int> numbers3 = {-1, 0};
  cout << "Test 3: ";
  printResult(solution.twoSum(numbers3, -1));
  // Expected: [1,2]

  // Test Case 4: the pair is made of equal values
  vector<int> numbers4 = {1, 3, 3, 10};
  cout << "Test 4: ";
  printResult(solution.twoSum(numbers4, 6));
  // Expected: [2,3]

  // Test Case 5: both pointers have to move
  vector<int> numbers5 = {-10, -3, 1, 4, 8, 20};
  cout << "Test 5: ";
  printResult(solution.twoSum(numbers5, 12));
  // Expected: [4,5]

  return 0;
}
