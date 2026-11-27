# C++ File Handling: Exam Study Guide & Practice Lab

## Part 1: Exam Quick-Reference Cheat Sheet

### 1. Stream Types & Default Modes (`<fstream>`)
| Stream Type | Purpose | Default Mode | Creates File if Missing? |
| :--- | :--- | :--- | :--- |
| `ifstream` | Read only | `ios::in` | No (fails to open) |
| `ofstream` | Write only | `ios::out` (truncates/wipes existing data) | Yes |
| `fstream` | Read & Write | `ios::in \| ios::out` | No (unless `ios::out` is explicitly passed alone) |

* **Appending:** Use `ios::app` (e.g., `ofstream fout("log.txt", ios::app);`) to add to the end without wiping existing content.
* **Text vs. Binary:** Text mode (default) translates `\n` to OS line endings (`\r\n` on Windows) and stops text functions at delimiters. Binary mode (`ios::binary`) reads/writes raw bytes without translation.
* **Constructor vs. `.open()`:**
  * **Constructor:** `ifstream fin("data.txt");` (opens immediately).
  * **`.open()`:** `ifstream fin; fin.open("data.txt");` (useful when reusing one stream variable for multiple files after calling `fin.close()`).

### 2. File Open Verification & Exiting Early
Always verify immediately after opening. All three checks below work identically:
```cpp
ifstream fin("items.txt");
if (!fin.is_open()) { // Also valid: if (!fin) or if (fin.fail())
    cout << "Error: Could not open items.txt" << endl;
    return 1; // Exits main() immediately
}
```

### 3. Reading Methods & The `>>` + `getline()` Trap
* **`fin >> var`**: Skips leading whitespace (spaces, tabs, `\n`), reads until the next whitespace, and **leaves the trailing `\n` in the buffer**.
* **`fin.getline(charArr, size)`**: Reads characters (including spaces) up to `\n`, consumes the `\n`, and appends `\0`.
  * *Trap:* If `fin >> x` runs right before `fin.getline()`, `getline()` reads the leftover `\n` as an empty line. Fix it with `fin.ignore();` (or `fin.ignore(1000, '\n');`) in between.
* **`fin.get(ch)`**: Reads a single character (`char ch`), including spaces and newlines.

### 4. EOF Loops & The Empty Last Line Bug
* **Never use `while (!fin.eof())`:** `eof()` only turns `true` *after* a read attempts to go past the end. If a file has a trailing blank line, the loop runs one extra time and duplicates the last record.
* **Always check the read itself:**
  * `while (fin >> id >> qty >> price)` — stops cleanly the exact moment reading fails.
  * `while (fin.getline(line, 100))` — stops at EOF (use `if (line[0] == '\0') continue;` if there are blank lines).
  * `while (fin.get(ch))` — stops at EOF when reading character-by-character.

### 5. Passing Streams to Functions
Streams **cannot be copied**. Always pass them **by reference (`&`)**:
```cpp
void writeHeader(ofstream &out, const char title[]) {
    out << title << endl;
    out << "----------------------------------------" << endl;
}
```

---

## Part 2: Comprehensive Practice Lab Problem

### Problem Statement: Campus Store Inventory & Audit System
You are tasked with building an inventory audit program for a campus bookstore using C++ (`char[]` arrays, `<fstream>`, no `std::string`, no pointers, no `<iomanip>`). You are given **three input files**:
1. **`products.txt`** — Contains a header line followed by **5 product records** (`ID`, `Price`, `Stock`).
2. **`names.txt`** — A **parallel file** linked by line number (no header line). Line `i` holds the multi-word product name corresponding to the `i`-th product record in `products.txt`.
3. **`notes.txt`** — Contains staff remarks written as plain text sentences.

#### Sample Input Files (Create these in your project folder to test)

**`products.txt`**
```text
ID Price Stock
101 12.50 15
102 45.00 3
103 8.75 0
104 120.00 2
105 5.25 25
```

**`names.txt`**
```text
Scientific Calculator
Wireless Mouse
Engineering Notebook
Mechanical Keyboard
Ballpoint Pen Pack
```

**`notes.txt`**
```text
Check inventory for damaged stock before Monday.
The urgent restock for keyboard units is approved.
```

---

#### Program Requirements

1. **File Opening & Validation (Exit on Missing Input):**
   * Open `products.txt` using a constructor and `names.txt` using `.open()`.
   * If **either** file fails to open (`!fin` / `!is_open()`), print an error message to the console and terminate the program immediately (`return 1;`).
2. **Skip Header & Enforce Exact Record Count (5 Records):**
   * Skip the first heading line in `products.txt` using `getline()`.
   * Read **at most 5 records** from `products.txt` (reading `id >> price >> stock` in one go) and their corresponding product names from `names.txt` (using `getline()`).
   * **Minimum Record Check:** If `products.txt` contains **fewer than 5 valid records** (for example, only 3 or 4 rows), print `"Error: Insufficient product records (expected 5)."` to the console and exit immediately.
3. **Multi-File Output & Helper Function (Pass by Reference):**
   * Write a helper function `void printBanner(ofstream &fout, const char heading[])` that writes a heading line followed by a separator line (`---------------------------------------------`) to any `ofstream` passed by reference.
   * Create **three output files** in a single run:
     * **`inventory_report.txt`** (default write mode): Write the header banner using `printBanner`, then list all 5 products with their ID, Name, Price, Stock, and Total Value (`price * stock`).
     * **`low_stock.txt`** (default write mode): Write the header banner, then list only items where `stock < 5`. If **no items** have stock below 5, write the fallback message: `"All items have sufficient stock."`
     * **`audit_log.txt`** (open in **append mode** `ios::app`): Write `"Audit completed successfully."` at the bottom so previous run logs are preserved.
4. **Mirror Report to Console:**
   * Print the exact same full inventory report (heading, `-----` separator, and all 5 product lines) to the console (`cout`) as written to `inventory_report.txt`.
5. **Interactive Product ID Search (`search_result.txt`):**
   * Ask the user to enter a `targetID` to search for.
   * Write the matching product's details to **`search_result.txt`**. If the ID does not match any of the 5 products, write `"Product ID <targetID> not found"` to `search_result.txt`.
6. **Word-by-Word Filtering & Character Counting (`notes.txt`):**
   * Close `products.txt` and `names.txt`.
   * Open `notes.txt` (exit with an error if missing).
   * First, read `notes.txt` **word-by-word** (`fin >> word`) using a safe EOF loop (`while (fin >> word)` — avoiding the empty last line bug) and print every word that is **longer than 6 characters** (`strlen(word) > 6`) to the console.
   * Re-open `notes.txt` (after `.close()`) and read it **character-by-character** using `fin.get(ch)` to count and display the total number of spaces (`' '`) in the file.

---

## Part 3: Complete Reference Solution

```cpp
#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

// Helper function demonstrating passing ofstream by reference
void printBanner(ofstream &fout, const char heading[]) {
    fout << heading << endl;
    fout << "---------------------------------------------" << endl;
}

int main() {
    const int MAX_ITEMS = 5;

    // Parallel arrays to store the 5 records
    int ids[MAX_ITEMS];
    double prices[MAX_ITEMS];
    int stocks[MAX_ITEMS];
    char names[MAX_ITEMS][50];

    // 1. Opening with constructor vs .open()
    ifstream finProd("products.txt");
    ifstream finNames;
    finNames.open("names.txt");

    // Check if files opened successfully
    if (!finProd.is_open() || !finNames) {
        cout << "Error: One or more input files (products.txt / names.txt) could not be opened." << endl;
        return 1;
    }

    // 2. Skip heading line in products.txt
    char headerLine[100];
    finProd.getline(headerLine, 100);

    // Read limited number of records (5 items) & read whole record in one go
    int count = 0;
    while (count < MAX_ITEMS && (finProd >> ids[count] >> prices[count] >> stocks[count])) {
        if (!finNames.getline(names[count], 50)) {
            break; // Stop if names.txt runs out of lines early
        }
        count++;
    }

    // Close input files once done reading
    finProd.close();
    finNames.close();

    // Handle file with fewer records than expected
    if (count < MAX_ITEMS) {
        cout << "Error: Fewer than " << MAX_ITEMS << " records found in input files. Exiting." << endl;
        return 1;
    }

    // 3 & 4. Writing to multiple output files AND mirroring report to console
    ofstream foutReport("inventory_report.txt"); // default mode: ios::out
    ofstream foutLow("low_stock.txt");           // default mode: ios::out
    ofstream foutLog("audit_log.txt", ios::app); // append mode: ios::app

    if (foutReport.fail() || foutLow.fail() || foutLog.fail()) {
        cout << "Error: Could not create output files." << endl;
        return 1;
    }

    // Write headers using pass-by-reference function
    printBanner(foutReport, "CAMPUS STORE FULL INVENTORY REPORT");
    printBanner(foutLow, "LOW STOCK ALERT REPORT (STOCK < 5)");

    // Mirror header to console
    cout << "CAMPUS STORE FULL INVENTORY REPORT" << endl;
    cout << "---------------------------------------------" << endl;

    int lowStockCount = 0;

    for (int i = 0; i < MAX_ITEMS; i++) {
        double totalValue = prices[i] * stocks[i];

        // Write to inventory_report.txt
        foutReport << ids[i] << " | " << names[i]
                   << " | Price: " << prices[i]
                   << " | Stock: " << stocks[i]
                   << " | Value: " << totalValue << endl;

        // Mirror exact same line to console
        cout << ids[i] << " | " << names[i]
             << " | Price: " << prices[i]
             << " | Stock: " << stocks[i]
             << " | Value: " << totalValue << endl;

        // Filter low stock items into low_stock.txt
        if (stocks[i] < 5) {
            foutLow << ids[i] << " - " << names[i]
                    << " (Remaining: " << stocks[i] << ")" << endl;
            lowStockCount++;
        }
    }

    // Fallback message when nothing matches
    if (lowStockCount == 0) {
        foutLow << "All items have sufficient stock." << endl;
    }

    // Append run log
    foutLog << "Audit run completed for " << count << " items." << endl;

    foutReport.close();
    foutLow.close();
    foutLog.close();

    // 5. Search by ID and write result or fallback message to search_result.txt
    int targetID;
    cout << "\nEnter Product ID to search: ";
    cin >> targetID;

    ofstream foutSearch("search_result.txt");
    bool found = false;

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (ids[i] == targetID) {
            foutSearch << "Match Found -> ID: " << ids[i]
                       << ", Name: " << names[i]
                       << ", Price: " << prices[i]
                       << ", Stock: " << stocks[i] << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        foutSearch << "Product ID " << targetID << " not found" << endl;
    }
    foutSearch.close();

    // 6. Word-by-word filtering & character-by-character reading (notes.txt)
    ifstream finNotes("notes.txt");
    if (!finNotes.is_open()) {
        cout << "Error: notes.txt not found." << endl;
        return 1;
    }

    cout << "\nWords longer than 6 characters in notes.txt:" << endl;
    char word[50];
    // Safe EOF loop: avoids the empty last line bug of while(!fin.eof())
    while (finNotes >> word) {
        if (strlen(word) > 6) {
            cout << "- " << word << endl;
        }
    }
    finNotes.close();

    // Re-open to demonstrate fin.get(ch)
    finNotes.open("notes.txt");
    char ch;
    int spaceCount = 0;
    while (finNotes.get(ch)) {
        if (ch == ' ') {
            spaceCount++;
        }
    }
    finNotes.close();

    cout << "\nTotal spaces in notes.txt: " << spaceCount << endl;

    return 0;
}
```

---

## Part 4: Common Exam Pitfalls Checklist
* **Forgetting `&` on stream parameters:** `void read(ifstream fin)` causes a compiler error (`use of deleted function`). Always write `void read(ifstream &fin)`.
* **Using `while (!fin.eof())`:** Always replace it with `while (fin >> var)` or `while (fin.getline(arr, size))`.
* **Mixing `>>` and `getline()` on the *same* file:** Notice how in `products.txt` above, `getline()` ran *first* (to skip the header) and `>>` ran *after*—that works without `ignore()`. If you ever read a number with `>>` and then read a line with `getline()` from the **same** stream, always put `fin.ignore();` between them.
* **Not checking `count < N` after a bounded loop:** A loop like `while (count < 5 && fin >> x)` will silently stop at 3 if the file only has 3 records. Always check `if (count < 5)` right after the loop to catch short files.