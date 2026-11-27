# C++ Exam Master Study Guide & Practice Problems (Topics 2–11)

> **Exam Constraints Reminder:** Unless a question explicitly allows `<iomanip>` or `<cstring>`, write pure C++ with fixed-size arrays (`const int SIZE = ...`), C-style `char[]` strings (never `std::string`), manual length/compare functions when requested, and zero pointers/dynamic memory.

---

## Topic 2: Functions

### Key Concepts
1. **Three Parts of Using a Function:**
   * **Prototype (Declaration):** Above `main()`, ends with a semicolon. Tells the compiler the return type, name, and parameter types: `int findHighest(const int arr[], int size);`
   * **Call:** Inside `main()` or another function. Pass **variable names/values only—never data types**: `int idx = findHighest(marks, 5);`
   * **Definition:** Below `main()`, contains the `{ body }` and `return` statement. Parameter list must match the prototype **100% identically**.
2. **Return Types:**
   * `void`: Performs an action (printing, modifying an array in-place). Does not return a value (`return;` alone is optional).
   * `int` / `float` / `bool`: Must end every path with `return value;`.
   * **Flag / Index Functions:** Return `true`/`false` (or `1`/`0`) for search/validation checks, or return the matching index `i` and `-1` if not found.
3. **"Make as many functions as possible":** Break input, validation, processing, searching, and printing into separate small functions. Keep `main()` short—mainly variable declarations, menu loop, and function calls.

### Common Pitfalls (Exam Traps)
* ❌ `calc(int a);` in a call $\rightarrow$ ✅ `calc(a);` (never put types in a call).
* ❌ `int x = printMenu();` when `printMenu` is `void` $\rightarrow$ ✅ `printMenu();` (cannot assign `void` to a variable).
* ❌ Calling `swap(5, 10)` when prototype is `void swap(int &a, int &b)` $\rightarrow$ ✅ Reference parameters (`&`) require **variables**, never literal numbers.
* ❌ Writing a "write the call" answer without declaring and initializing the arguments first $\rightarrow$ ✅ Always declare and initialize dummy variables/arrays right above your call on written exams.

---

## Topic 3: Parameter Passing

### Key Concepts
| Mechanism | Syntax in Prototype | Copies Data? | Modifies Original? | How to Call |
| :--- | :--- | :--- | :--- | :--- |
| **Pass by Value** | `void f(int x)` | Yes | **No** | `f(a);` |
| **Pass by Reference** | `void f(int &x)` | **No** (alias) | **Yes** | `f(a);` (no `&` in call!) |
| **Const Reference / Array** | `void f(const int a[], int n)` | **No** | **No** (read-only) | `f(arr, 5);` |
| **1D Array** | `void f(int a[], int n)` | **No** (passes base address) | **Yes** (automatically!) | `f(arr, 5);` |

### Common Pitfalls
* ❌ `void update(int &arr[])` $\rightarrow$ ✅ `void update(int arr[])` (arrays are already passed by address; adding `&` is a syntax error).
* ❌ `float test(float array, int n)` $\rightarrow$ ✅ `float test(float array[], int n)` (missing `[]` turns it into a single `float`).
* **Tracing Tip:** Draw a small column table for every variable (`x | y | z`) and cross out old values line-by-line. Never trace references in your head.

---

## Topic 4: Scope & Variables

### Key Concepts
* **Local vs. Global:** Variables declared inside `{ ... }` live only inside that block. If a local variable has the **exact same name** as a global variable, the local variable **shadows (hides)** the global one inside that function.
* **Initialization Rules:**
  * Counters (`count`) and accumulators (`total`, `sum`, `votes[i]`) **must start at `0`**.
  * Running maximum (`maxVal`): If values can be negative, **never start `maxVal = 0`**. Start with `maxVal = arr[0];` and loop from `i = 1`.

### Common Pitfalls
* Resetting `total = 0;` *inside* the `for` loop instead of *before* it.
* Declaring `int foundIndex = -1;` inside an `if` or `for` block and trying to print it after the loop ends.

---

## Topic 5: Arrays (1D)

### Key Concepts & Essential Algorithms
* **Constant Size & Memory:** `const int SIZE = 5; int a[SIZE];` $\rightarrow$ occupies $5 \times 4 = 20\text{ bytes}$. The array name `a` evaluates to the memory address of `a[0]`.
* **0-Based Indexing:** Size `N` has valid indexes `0` to `N - 1`. Candidate `1` maps to `votes[0]` (`votes[choice - 1]++`).
* **In-Place Reversal (Stop at `size / 2`!):**
  ```cpp
  void reverseArray(int arr[], int size) {
      for (int i = 0; i < size / 2; i++) {
          int temp = arr[i];
          arr[i] = arr[size - 1 - i];
          arr[size - 1 - i] = temp;
      }
  }
  ```
* **Bubble Sort (Outer `size - 1`, Inner `size - i - 1`):**
  ```cpp
  for (int i = 0; i < size - 1; i++) {
      for (int j = 0; j < size - i - 1; j++) {
          if (arr[j] > arr[j + 1]) {
              int temp = arr[j];
              arr[j] = arr[j + 1];
              arr[j + 1] = temp;
              // CRITICAL: If using parallel arrays, swap ALL parallel arrays here too!
          }
      }
  }
  ```

### Common Pitfalls
* ❌ Looping `i < size` during `reverseArray` (swaps everything twice, leaving the array unchanged!).
* ❌ Updating `marks[i] += 5;` and then trying to print "Original Marks" afterward (copy the array first or print original before updating).
* ❌ Using `sizeof(arr) / sizeof(arr[0])` inside a function (inside a function, `arr` decays to an address, so `sizeof(arr)` returns pointer size 4 or 8 bytes, not the array's byte size).

---

## Topic 6: C-Strings (`char` Arrays)

### Key Concepts
* Every C-string ends with the null terminator `'\0'`. Storing `"Alice"` (5 letters) requires `char name[6];`.
* **ASCII Values to Memorize:** `'0'` = 48, `'A'` = 65, `'Z'` = 90, `'a'` = 97, `'z'` = 122 (`'a' - 'A' == 32`).
* **Manual Length & Compare Functions (When `<cstring>` is disallowed):**
  ```cpp
  int myStrLen(const char str[]) {
      int len = 0;
      while (str[len] != '\0') {
          len++;
      }
      return len;
  }

  // Returns true if identical, false otherwise
  bool myStrEqual(const char a[], const char b[]) {
      int i = 0;
      while (a[i] != '\0' && b[i] != '\0') {
          if (a[i] != b[i]) return false;
          i++;
      }
      return (a[i] == '\0' && b[i] == '\0');
  }
  ```

### Common Pitfalls
* ❌ `if (id1 == id2)` $\rightarrow$ compares memory addresses, always `false` for two separate arrays!
* ❌ `name = "Ali";` after declaration $\rightarrow$ compile error. Copy character-by-character and append `name[i] = '\0';`.
* ❌ `if (strcmp(a, b))` thinking it means equal $\rightarrow$ `strcmp` returns **`0` when equal**! Always write `if (strcmp(a, b) == 0)`.
* ❌ Building a `char` array in a loop and forgetting `result[k] = '\0';` at the end $\rightarrow$ prints random garbage characters after your text.

---

## Topic 7: Pointers & Addresses (Quick MCQ Review)

* `&x` in an expression gives the **memory address** of `x`.
* `&x` in a parameter/declaration (`int &x`) creates a **reference**.
* **Classic MCQ Trap:** `cout << &a << b;` prints **the address of `a` immediately followed by the value of `b`** (NOT the addresses of both `a` and `b`).

---

## Topic 8: Control Structures & Logic

* **Input Validation Loop:** Use `do-while` or `while`, never a single `if`:
  ```cpp
  int vote;
  do {
      cout << "Enter vote (1-4): ";
      cin >> vote;
  } while (vote < 1 || vote > 4);
  ```
* **Menu Loop (`y/Y`):**
  ```cpp
  char choice;
  do {
      // switch (menuOption) { ... }
      cout << "Continue (y/n)? ";
      cin >> choice;
  } while (choice == 'y' || choice == 'Y');
  ```
* **Search Flag Pattern:** Never print `"Not found"` inside the loop! Set `bool found = false;`, set `found = true;` on match, and check `if (!found)` **after** the loop finishes.
* **Tied Winners:** After finding `maxVotes`, run a second loop `for (int i = 0; i < 4; i++) if (votes[i] == maxVotes)` so every tied candidate is printed.

---

## Topic 9: Operators & Output Tracing

* **Integer Division Trap:** `int votes = 3, total = 10;` $\rightarrow$ `votes * 100 / total` = `30`, but `votes / total * 100` = `0`! Always multiply by `100.0`: `votes * 100.0 / total`.
* **Pre vs. Post Increment:**
  * `++b`: Increment `b` **first**, then use the new value.
  * `a--`: Use `a`'s **old value** in the expression, then decrement `a` afterward.
  * Example: `a = 4, b = 3; b = b * a--;` $\rightarrow$ `b = 3 * 4 = 12`, then `a` becomes `3`.

---

## Topic 10: Output Formatting

* With `<iomanip>`: `cout << fixed << setprecision(2);` (`fixed` is mandatory so `250` prints as `250.00` instead of `250`, and `setprecision(2)` stays active for all subsequent outputs including files).
* Without `<iomanip>`: Use `"\t"` or spaces `"   "` and state `// Assumption: <iomanip> not used` at the top of your exam answer.

---

## Topic 11: Comprehensive Practice Problems (Covering All Topics)

### Practice Problem A: Student Marks & Array Functions (Topics 2, 3, 4, 5, 8, 9)
Write a complete modular C++ program ("make as many functions as possible") using `const int SIZE = 6` that implements these exact required prototypes:
* `void inputMarks(int marks[], int size);` (validates each mark is `0` to `100` using a loop)
* `void copyArray(const int src[], int dest[], int size);`
* `void updateMarks(int marks[], int size, int bonus);` (adds `bonus`, capping at `100`)
* `int findHighest(const int marks[], int size);` (returns the **index** of the highest mark)
* `void reverseArray(int marks[], int size);`
* `int countEven(const int marks[], int size);`
* `void printArray(const int marks[], int size);` (prints comma-separated values with **no trailing comma**)

In `main()`, read 6 marks, save a copy of the original marks, add a 5-mark bonus, display both original and updated arrays, print the highest mark and its 1-based student position, reverse the updated array, and display the count of even marks.

#### Reference Solution A
```cpp
#include <iostream>
using namespace std;

const int SIZE = 6; // Global constant

void inputMarks(int marks[], int size);
void copyArray(const int src[], int dest[], int size);
void updateMarks(int marks[], int size, int bonus);
int findHighest(const int marks[], int size);
void reverseArray(int marks[], int size);
int countEven(const int marks[], int size);
void printArray(const int marks[], int size);

int main() {
    int marks[SIZE];
    int original[SIZE];

    inputMarks(marks, SIZE);
    copyArray(marks, original, SIZE);

    updateMarks(marks, SIZE, 5);

    cout << "Original Marks: ";
    printArray(original, SIZE);

    cout << "Updated Marks:  ";
    printArray(marks, SIZE);

    int highIdx = findHighest(marks, SIZE);
    cout << "Highest Mark: " << marks[highIdx]
         << " at Student #" << (highIdx + 1) << endl;

    reverseArray(marks, SIZE);
    cout << "Reversed Marks: ";
    printArray(marks, SIZE);

    cout << "Even Marks Count: " << countEven(marks, SIZE) << endl;
    return 0;
}

void inputMarks(int marks[], int size) {
    for (int i = 0; i < size; i++) {
        do {
            cout << "Enter mark for student " << (i + 1) << " (0-100): ";
            cin >> marks[i];
        } while (marks[i] < 0 || marks[i] > 100);
    }
}

void copyArray(const int src[], int dest[], int size) {
    for (int i = 0; i < size; i++) {
        dest[i] = src[i];
    }
}

void updateMarks(int marks[], int size, int bonus) {
    for (int i = 0; i < size; i++) {
        marks[i] += bonus;
        if (marks[i] > 100) {
            marks[i] = 100;
        }
    }
}

int findHighest(const int marks[], int size) {
    int maxIdx = 0; // Start at index 0, never assume 0 value!
    for (int i = 1; i < size; i++) {
        if (marks[i] > marks[maxIdx]) {
            maxIdx = i;
        }
    }
    return maxIdx;
}

void reverseArray(int marks[], int size) {
    for (int i = 0; i < size / 2; i++) {
        int temp = marks[i];
        marks[i] = marks[size - 1 - i];
        marks[size - 1 - i] = temp;
    }
}

int countEven(const int marks[], int size) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (marks[i] % 2 == 0) {
            count++;
        }
    }
    return count;
}

void printArray(const int marks[], int size) {
    for (int i = 0; i < size; i++) {
        cout << marks[i];
        if (i < size - 1) {
            cout << ", "; // Prevents trailing comma
        }
    }
    cout << endl;
}
```

---

### Practice Problem B: Alternate Merge of Negatives & Positives (Topics 5, 11 — Spring 2025 Pattern)
Given an array of `N = 8` integers containing mixed positive and negative numbers (e.g., `{-9, 4, -15, 12, -13, 2, 8, -3}`):
1. Separate the numbers into two arrays: `neg[]` and `pos[]`.
2. Sort `neg[]` in **decreasing order of absolute value** (`-15, -13, -9, -3`) and `pos[]` in **increasing order** (`2, 4, 8, 12`).
3. Merge them **alternately** into `result[]` starting with **negative first**, then positive (`-15, 2, -13, 4, -9, 8, -3, 12`), appending any leftover elements if counts differ.

#### Reference Solution B
```cpp
#include <iostream>
using namespace std;

int absVal(int x) {
    return (x < 0) ? -x : x;
}

void alternateMerge(const int arr[], int n, int result[]) {
    int neg[20], pos[20];
    int negCount = 0, posCount = 0;

    // 1. Separate negatives and positives
    for (int i = 0; i < n; i++) {
        if (arr[i] < 0) {
            neg[negCount++] = arr[i];
        } else {
            pos[posCount++] = arr[i];
        }
    }

    // 2a. Sort negatives by decreasing absolute value (-15, -13, -9, -3)
    for (int i = 0; i < negCount - 1; i++) {
        for (int j = 0; j < negCount - i - 1; j++) {
            if (absVal(neg[j]) < absVal(neg[j + 1])) {
                int temp = neg[j];
                neg[j] = neg[j + 1];
                neg[j + 1] = temp;
            }
        }
    }

    // 2b. Sort positives in ascending order (2, 4, 8, 12)
    for (int i = 0; i < posCount - 1; i++) {
        for (int j = 0; j < posCount - i - 1; j++) {
            if (pos[j] > pos[j + 1]) {
                int temp = pos[j];
                pos[j] = pos[j + 1];
                pos[j + 1] = temp;
            }
        }
    }

    // 3. Merge alternately: negative first, then positive
    int i = 0, j = 0, k = 0;
    while (i < negCount && j < posCount) {
        result[k++] = neg[i++];
        result[k++] = pos[j++];
    }
    while (i < negCount) result[k++] = neg[i++];
    while (j < posCount) result[k++] = pos[j++];
}

int main() {
    const int N = 8;
    int arr[N] = {-9, 4, -15, 12, -13, 2, 8, -3};
    int result[N];

    alternateMerge(arr, N, result);

    for (int i = 0; i < N; i++) {
        cout << result[i] << (i < N - 1 ? ", " : "");
    }
    cout << endl;
    return 0;
}
```

---

### Practice Problem C: C-String Partitioning & Custom String Functions (Topics 6, 8)
Without using `<cstring>` or `std::string`:
1. Write `void partitionCase(const char input[], char output[])` that places all **lowercase letters (`'a'`–`'z'`) first**, followed by all **uppercase letters (`'A'`–`'Z'`)**, preserving their relative order, and properly null-terminates `output`.
2. Write `int searchUser(char users[][20], int count, const char target[])` using your own character-by-character comparison loop (no `strcmp`), returning the matching index or `-1` if not found.

#### Reference Solution C
```cpp
#include <iostream>
using namespace std;

void partitionCase(const char input[], char output[]) {
    int k = 0;
    // Pass 1: Copy lowercase characters
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] >= 'a' && input[i] <= 'z') {
            output[k++] = input[i];
        }
    }
    // Pass 2: Copy uppercase characters
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] >= 'A' && input[i] <= 'Z') {
            output[k++] = input[i];
        }
    }
    output[k] = '\0'; // CRITICAL: Always terminate manual C-strings
}

bool areEqual(const char s1[], const char s2[]) {
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i]) return false;
        i++;
    }
    return (s1[i] == '\0' && s2[i] == '\0');
}

int searchUser(char users[][20], int count, const char target[]) {
    for (int i = 0; i < count; i++) {
        if (areEqual(users[i], target)) {
            return i;
        }
    }
    return -1;
}

int main() {
    char raw[] = "HeLLoWorLD";
    char sorted[20];
    partitionCase(raw, sorted);
    cout << "Partitioned: " << sorted << endl; // Prints: eloorHLLWD

    char users[3][20] = {"ali_khan", "sara_99", "usman_m"};
    int idx = searchUser(users, 3, "sara_99");
    if (idx != -1) {
        cout << "User found at index " << idx << endl;
    } else {
        cout << "User not found" << endl;
    }
    return 0;
}
```

---

### Practice Problem D: Exam Output Tracing Drill (Topics 3, 4, 7, 9)
Trace the exact output of the code below on paper before checking the solution table:

```cpp
#include <iostream>
using namespace std;

int x = 10; // Global x

int compute(int &a, int b) {
    int x = 5; // Local x hides global x!
    a = a + x;
    b = b * a--;
    cout << "Inside compute: " << a << " " << b << " " << x << endl;
    return b;
}

int main() {
    int p = 3, q = 2;
    int res = compute(p, q);
    cout << "In main: " << p << " " << q << " " << x << " " << res << endl;
    return 0;
}
```

#### Step-by-Step Trace Solution
1. `main()` starts: `p = 3`, `q = 2`, global `x = 10`.
2. `compute(p, q)` is called:
   * `a` is a **reference** to `p` (`a` and `p` are the exact same variable).
   * `b` is a **value copy** of `q` (`b = 2`, `q` remains `2`).
   * Local `x = 5` shadows global `x = 10`.
3. `a = a + x;` $\rightarrow$ `a = 3 + 5 = 8` (`p` is now `8`).
4. `b = b * a--;` $\rightarrow$ uses old `a` (`8`): `b = 2 * 8 = 16`, then `a` decrements to `7` (`p` is now `7`).
5. First output line: `Inside compute: 7 16 5`
6. Back in `main()`: `p = 7`, `q = 2` (unchanged), global `x = 10` (unchanged), `res = 16`.
7. Second output line: `In main: 7 2 10 16`