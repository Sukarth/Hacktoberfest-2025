/*
 * Binary Indexed Tree (Fenwick Tree) Implementation
 * 
 * A Binary Indexed Tree (BIT) or Fenwick Tree is a data structure that can efficiently
 * update elements and calculate prefix sums in O(log n) time complexity.
 * 
 * Key Operations:
 * - update(index, value): Updates an element at a given index
 * - query(index): Returns the prefix sum from index 0 to given index
 * - rangeQuery(left, right): Returns sum of elements in range [left, right]
 * 
 * Time Complexity:
 * - Construction: O(n log n)
 * - Update: O(log n)
 * - Query: O(log n)
 * 
 * Space Complexity: O(n)
 * 
 * Applications:
 * - Range sum queries with point updates
 * - Frequency counting
 * - Inversion count in arrays
 * - Cumulative frequency tables
 * 
 * Author: Hacktoberfest 2025 Contributor
 * Date: October 28, 2025
 */

#include <iostream>
#include <vector>
#include <cassert>
using namespace std;

class BinaryIndexedTree {
private:
    vector<int> tree;
    int n;
    
    // Helper function to get the least significant bit
    int LSB(int x) {
        return x & (-x);
    }
    
public:
    // Constructor: Initialize BIT with size n
    BinaryIndexedTree(int size) {
        n = size;
        tree.assign(n + 1, 0); // BIT uses 1-based indexing
    }
    
    // Constructor: Initialize BIT with an array
    BinaryIndexedTree(const vector<int>& arr) {
        n = arr.size();
        tree.assign(n + 1, 0);
        
        // Build the tree by updating each element
        for (int i = 0; i < n; i++) {
            update(i, arr[i]);
        }
    }
    
    /**
     * Update the value at index by adding delta
     * @param index: 0-based index to update
     * @param delta: value to add to the element
     */
    void update(int index, int delta) {
        index++; // Convert to 1-based indexing
        
        while (index <= n) {
            tree[index] += delta;
            index += LSB(index); // Move to next responsible index
        }
    }
    
    /**
     * Query the prefix sum from index 0 to index
     * @param index: 0-based index (inclusive)
     * @return sum of elements from 0 to index
     */
    int query(int index) {
        index++; // Convert to 1-based indexing
        int sum = 0;
        
        while (index > 0) {
            sum += tree[index];
            index -= LSB(index); // Move to parent index
        }
        
        return sum;
    }
    
    /**
     * Query the sum of elements in range [left, right]
     * @param left: 0-based left index (inclusive)
     * @param right: 0-based right index (inclusive)
     * @return sum of elements in the range
     */
    int rangeQuery(int left, int right) {
        if (left > right) return 0;
        
        if (left == 0) {
            return query(right);
        }
        
        return query(right) - query(left - 1);
    }
    
    /**
     * Set the value at a specific index (not just update)
     * @param index: 0-based index
     * @param value: new value to set
     */
    void setValue(int index, int value) {
        int currentValue = rangeQuery(index, index);
        update(index, value - currentValue);
    }
    
    /**
     * Get the current value at a specific index
     * @param index: 0-based index
     * @return current value at the index
     */
    int getValue(int index) {
        return rangeQuery(index, index);
    }
    
    // Display the tree (for debugging)
    void display() {
        cout << "BIT Internal State: ";
        for (int i = 1; i <= n; i++) {
            cout << tree[i] << " ";
        }
        cout << endl;
    }
};

// ==================== TEST CASES ====================

void runTests() {
    cout << "\n========== Binary Indexed Tree Test Cases ==========\n" << endl;
    
    // Test Case 1: Basic construction and queries
    cout << "Test 1: Basic Construction and Queries" << endl;
    vector<int> arr1 = {3, 2, -1, 6, 5, 4, -3, 3, 7, 2, 3};
    BinaryIndexedTree bit1(arr1);
    
    cout << "Array: ";
    for (int val : arr1) cout << val << " ";
    cout << endl;
    
    // Test prefix sums
    cout << "Prefix sum [0..4]: " << bit1.query(4) << " (Expected: 15)" << endl;
    assert(bit1.query(4) == 15);
    
    cout << "Prefix sum [0..6]: " << bit1.query(6) << " (Expected: 16)" << endl;
    assert(bit1.query(6) == 16);
    
    cout << "✓ Test 1 Passed!\n" << endl;
    
    // Test Case 2: Range queries
    cout << "Test 2: Range Queries" << endl;
    cout << "Sum [2..5]: " << bit1.rangeQuery(2, 5) << " (Expected: 14)" << endl;
    assert(bit1.rangeQuery(2, 5) == 14);
    
    cout << "Sum [0..10]: " << bit1.rangeQuery(0, 10) << " (Expected: 31)" << endl;
    assert(bit1.rangeQuery(0, 10) == 31);
    
    cout << "Sum [7..9]: " << bit1.rangeQuery(7, 9) << " (Expected: 12)" << endl;
    assert(bit1.rangeQuery(7, 9) == 12);
    
    cout << "✓ Test 2 Passed!\n" << endl;
    
    // Test Case 3: Point updates
    cout << "Test 3: Point Updates" << endl;
    cout << "Initial sum [0..4]: " << bit1.query(4) << endl;
    
    bit1.update(2, 5); // Add 5 to index 2
    cout << "After update(2, 5), sum [0..4]: " << bit1.query(4) << " (Expected: 20)" << endl;
    assert(bit1.query(4) == 20);
    
    bit1.update(4, -3); // Add -3 to index 4
    cout << "After update(4, -3), sum [0..4]: " << bit1.query(4) << " (Expected: 17)" << endl;
    assert(bit1.query(4) == 17);
    
    cout << "✓ Test 3 Passed!\n" << endl;
    
    // Test Case 4: setValue functionality
    cout << "Test 4: Set Value" << endl;
    BinaryIndexedTree bit2({1, 2, 3, 4, 5});
    
    cout << "Initial array: 1 2 3 4 5" << endl;
    cout << "Initial sum [0..4]: " << bit2.query(4) << " (Expected: 15)" << endl;
    assert(bit2.query(4) == 15);
    
    bit2.setValue(2, 10); // Set index 2 to value 10
    cout << "After setValue(2, 10), sum [0..4]: " << bit2.query(4) << " (Expected: 22)" << endl;
    assert(bit2.query(4) == 22);
    
    cout << "Value at index 2: " << bit2.getValue(2) << " (Expected: 10)" << endl;
    assert(bit2.getValue(2) == 10);
    
    cout << "✓ Test 4 Passed!\n" << endl;
    
    // Test Case 5: Edge cases
    cout << "Test 5: Edge Cases" << endl;
    BinaryIndexedTree bit3({5});
    
    cout << "Single element array: [5]" << endl;
    cout << "Query(0): " << bit3.query(0) << " (Expected: 5)" << endl;
    assert(bit3.query(0) == 5);
    
    bit3.update(0, 10);
    cout << "After update(0, 10), query(0): " << bit3.query(0) << " (Expected: 15)" << endl;
    assert(bit3.query(0) == 15);
    
    cout << "✓ Test 5 Passed!\n" << endl;
    
    // Test Case 6: Negative numbers
    cout << "Test 6: Negative Numbers" << endl;
    BinaryIndexedTree bit4({-1, -2, -3, -4, -5});
    
    cout << "Array with negatives: -1 -2 -3 -4 -5" << endl;
    cout << "Sum [0..4]: " << bit4.query(4) << " (Expected: -15)" << endl;
    assert(bit4.query(4) == -15);
    
    cout << "Sum [1..3]: " << bit4.rangeQuery(1, 3) << " (Expected: -9)" << endl;
    assert(bit4.rangeQuery(1, 3) == -9);
    
    cout << "✓ Test 6 Passed!\n" << endl;
    
    cout << "\n========== All Tests Passed! ==========\n" << endl;
}

// ==================== EXAMPLE USAGE ====================

void demonstrateUsage() {
    cout << "\n========== Binary Indexed Tree Demo ==========\n" << endl;
    
    // Create a BIT with an initial array
    vector<int> prices = {100, 200, 150, 300, 250, 400};
    BinaryIndexedTree salesBIT(prices);
    
    cout << "Daily Sales: ";
    for (int price : prices) cout << price << " ";
    cout << endl << endl;
    
    // Query total sales for different periods
    cout << "Total sales for first 3 days: " << salesBIT.query(2) << endl;
    cout << "Total sales for days 2-4: " << salesBIT.rangeQuery(1, 3) << endl;
    cout << "Total sales for all days: " << salesBIT.query(5) << endl;
    cout << endl;
    
    // Update sales (add additional sale)
    cout << "Adding 50 to day 3 sales..." << endl;
    salesBIT.update(2, 50);
    cout << "New total sales for first 3 days: " << salesBIT.query(2) << endl;
    cout << endl;
    
    // Set a new value
    cout << "Setting day 5 sales to 500..." << endl;
    salesBIT.setValue(4, 500);
    cout << "Day 5 sales: " << salesBIT.getValue(4) << endl;
    cout << "New total sales for all days: " << salesBIT.query(5) << endl;
    
    cout << "\n========================================\n" << endl;
}

// ==================== MAIN FUNCTION ====================

int main() {
    cout << "\n╔════════════════════════════════════════════════════════╗" << endl;
    cout << "║   Binary Indexed Tree (Fenwick Tree) Implementation   ║" << endl;
    cout << "║              Hacktoberfest 2025 Contribution          ║" << endl;
    cout << "╚════════════════════════════════════════════════════════╝" << endl;
    
    // Run demonstration
    demonstrateUsage();
    
    // Run all test cases
    runTests();
    
    cout << "\n🎉 Binary Indexed Tree implementation complete!" << endl;
    cout << "Thank you for checking out this Hacktoberfest 2025 contribution!\n" << endl;
    
    return 0;
}

/*
 * COMPLEXITY ANALYSIS:
 * -------------------
 * Construction: O(n log n) - Building tree by updating each element
 * Update: O(log n) - Traverse up the tree
 * Query: O(log n) - Traverse down the tree
 * Range Query: O(log n) - Two prefix sum queries
 * Space: O(n) - Array to store the tree
 * 
 * ADVANTAGES:
 * -----------
 * 1. Efficient updates and queries in O(log n) time
 * 2. Simple implementation compared to segment trees
 * 3. Low memory overhead
 * 4. Cache-friendly due to array-based structure
 * 
 * COMMON APPLICATIONS:
 * -------------------
 * 1. Calculating cumulative frequency
 * 2. Range sum queries with updates
 * 3. Counting inversions in an array
 * 4. 2D range sum queries (with 2D BIT)
 * 5. Order statistics problems
 * 
 * COMPARISON WITH ALTERNATIVES:
 * ----------------------------
 * - Prefix Sum Array: O(n) construction, O(1) query, but O(n) update
 * - Segment Tree: Similar performance but more complex and uses more memory
 * - BIT: Best balance of simplicity and performance for cumulative operations
 */
