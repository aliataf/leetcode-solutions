/*
 * Problem: 225. Implement Stack using Queues
 * Link: https://leetcode.com/problems/implement-stack-using-queues/
 * Difficulty: Easy
 *
 * Description:
 * Implement a last-in-first-out (LIFO) stack using only two queues. The
 * implemented stack should support all the functions of a normal stack
 * (push, top, pop, and empty).
 *
 * Implement the MyStack class: void push(int x) pushes element x to the top
 * of the stack; int pop() removes the element on the top of the stack and
 * returns it; int top() returns the element on the top of the stack;
 * boolean empty() returns true if the stack is empty, false otherwise.
 *
 * You must use only standard operations of a queue, which means that only
 * push to back, peek/pop from front, size and is empty operations are valid.
 *
 * Example 1:
 * Input: ["MyStack", "push", "push", "top", "pop", "empty"]
 * [[], [1], [2], [], [], []]
 * Output: [null, null, null, 2, 2, false]
 * Explanation: push(1), push(2), top() returns 2, pop() returns 2, and
 * empty() returns false because 1 is still on the stack.
 *
 * Constraints:
 * - 1 <= x <= 9
 * - At most 100 calls will be made to push, pop, top, and empty.
 * - All the calls to pop and top are valid.
 *
 * Follow-up: Can you implement the stack using only one queue?
 */

#include <iostream>
#include <queue>

using namespace std;

class MyStack {
public:
  /*
   * Approach: Lazy Pop With a Cached Top
   *
   * Key Insight: In a queue the newest element sits at the back, which is the
   * one place a queue cannot read or remove from. Instead of paying to
   * reorder on every push, keep pushes trivial and remember the last pushed
   * value separately so top() never has to touch the queue. Only pop() does
   * real work: it drains everything except the last element into a second
   * queue, which preserves the order of the remaining elements.
   *
   * Strategy:
   * 1. push(x): append x to the main queue and store it in topValue.
   * 2. top(): return topValue.
   * 3. pop(): move elements from the main queue into a temporary queue until
   *    one is left, updating topValue with each moved element so it ends up
   *    holding the new top. Remove and return the remaining element, then
   *    make the temporary queue the main queue.
   * 4. empty(): the stack is empty exactly when the main queue is.
   *
   * Time Complexity: O(n) - pop moves every remaining element; push, top and
   * empty are O(1).
   * Space Complexity: O(n) - the queues hold every element currently on the
   * stack.
   */
  queue<int> a;
  int topValue;

  MyStack() {}

  void push(int x) {
    a.push(x);
    this->topValue = x;
  }

  int pop() {
    queue<int> b;
    int res;

    while (a.size() > 1) {
      b.push(a.front());
      this->topValue = a.front();
      a.pop();
    }

    res = a.front();
    a.pop();
    this->a = b;
    return res;
  }

  int top() { return this->topValue; }

  bool empty() { return a.empty(); }
};

// ============== Test Cases ==============
int main() {
  cout << boolalpha;

  // Test Case 1: example from the problem statement
  MyStack s1;
  s1.push(1);
  s1.push(2);
  cout << "Test 1: " << s1.top() << " " << s1.pop() << " " << s1.empty()
       << endl;
  // Expected: 2 2 false

  // Test Case 2: new stack is empty, and empty again after its only pop
  MyStack s2;
  cout << "Test 2: " << s2.empty();
  s2.push(5);
  cout << " " << s2.pop() << " " << s2.empty() << endl;
  // Expected: true 5 true

  // Test Case 3: pops come out in LIFO order
  MyStack s3;
  s3.push(1);
  s3.push(2);
  s3.push(3);
  cout << "Test 3: " << s3.pop() << " " << s3.pop() << " " << s3.pop() << endl;
  // Expected: 3 2 1

  // Test Case 4: top is refreshed after a pop
  MyStack s4;
  s4.push(4);
  s4.push(7);
  s4.push(9);
  s4.pop();
  cout << "Test 4: " << s4.top() << endl;
  // Expected: 7

  // Test Case 5: interleaved pushes and pops
  MyStack s5;
  s5.push(1);
  s5.push(2);
  s5.pop();
  s5.push(3);
  cout << "Test 5: " << s5.top() << " " << s5.pop() << " " << s5.top() << " "
       << s5.pop() << " " << s5.empty() << endl;
  // Expected: 3 3 1 1 true

  return 0;
}
