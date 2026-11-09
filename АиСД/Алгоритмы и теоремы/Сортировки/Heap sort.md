https://www.geeksforgeeks.org/dsa/heap-sort/
```cpp
// To heapify a subtree rooted with node i
void heapify(vector<int>& arr, int n, int i) {
    // Initialize largest as root
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest])
        largest = left;
    if (right < n && arr[right] > arr[largest])
        largest = right;
    
    if (largest != i) { // If largest is not root
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest); // heapify the affected sub-tree
    }
}

void heapSort(vector<int>& arr) {
    int n = arr.size();
    // Build heap (rearrange vector)
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);
    // One by one extract an element from heap
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]); // Move current root to end
        heapify(arr, i, 0); // Call max heapify on the reduced heap
    }
}
```
## Сложность
$\Theta (n \ log \ {n})$ в любом случае