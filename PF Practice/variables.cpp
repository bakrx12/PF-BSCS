#include <iostream>   // preprocessor directive (library for std, console input/output)
#include <string>     // needed for std::string and getline()
#include <limits>     // needed for numeric_limits (used with cin.ignore)
#include <math.h>     // needed for math related functions (such as power)
using namespace std;  // brings std library definitions (cout, cin, etc) into scope

/*  Normal Variable:
    Storage location used to hold data

    VARIABLE HAS:
        0. keyword/qualifier (optional)
            const               LOCKS value after 'declare and initialize'
            long / short        Increases (long) or shrinks (short) memory size if allowed
            unsigned            Stores only non-negative numbers (doubles positive range)
            static              Keeps local variable alive for the whole program

        1. datatype/valuetype   size (typical)      what it can store:
            int                 (4 bytes)           Integer number
            float               (4 bytes)           Decimal number (~6-7 digits precision)
            double              (8 bytes)           Decimal number (~15 digits precision)
            char                (1 byte)            Single character enclosed with ''
            bool                (1 byte)            Either true (1) or false (0)
            string              (24/32 bytes)       Text enclosed with "" (#include <string>)

        2. name / identifier
            - mustn't start with digit (int 1age, int 0price)
              but can contain or end with digit (int age1)
            - mustn't contain/start with special characters (int %age, int age-1)
              except underscore can be used anywhere (int _age)
            - mustn't have spaces in between (int ali age) -> use camelCase (int aliAge)
            - mustn't be a C++ keyword or duplicate name in the same scope
        3. value (depends on datatype) - changeable if not const

    HOW TO USE VARIABLES:
        1. Declare                  int age;            assign datatype and name only
        2. Initialize               age = 10;           and then assign value later in program
        3. Declare + Initialize     int age = 10;       assign datatype, name, value in one line

    HOW VARIABLES WORK:
        input:       cin >> a;      <-- store user input into variable
        output:      cout << b;     <-- print value stored in variable
        modify:      a = b;         <-- copy value of b into a
                     a = a * 2;     <-- update a (writing just a * 2 does NOT save it!)

    OPERATORS & CASTING BASICS (BIG QUIZ TRAPS):
        - Integer division:  5 / 2  == 2   (drops the decimal!)
                             5 / 2.0 == 2.5 (at least one float/double keeps decimal)
        - Type casting:      (double)a / b   or   static_cast<double>(a) / b
        - Modulus (%):       5 % 2  == 1   (remainder; ONLY works on integers)
        - Pre vs Post ++:    ++x increments first, and then use updated value
                             x++ uses value FIRST, then increments (update later)

    EXAMPLES:
    keyword/qualifier, datatype, name, value, size

    int age = 10;                  4 bytes
    char signature = 'a';          1 byte
    const float price = 10.5f;     4 bytes
*/

/*  CONSOLE INPUT & OUTPUT (cin / cout):

    cout (console output):
        - Uses insertion operator <<  (data flows OUT to the screen)
        - Chain multiple values: cout << "Age: " << age << endl;
        - endl vs '\n': both start a new line, but endl also flushes the output buffer
          ('\n' is faster in loops).

    cin (console input):
        - Uses extraction operator >> (data flows IN from keyboard to variable)
        - Stops reading at whitespace (space, tab, newline '\n').
        - Leaves the trailing '\n' (Enter key) sitting in the input buffer!

    getline(cin, str):
        - Reads an ENTIRE line including spaces (stops at '\n' and discards it).
        - TRAP: If you use `cin >> age;` BEFORE `getline(cin, name);`,
          getline immediately reads the leftover '\n' and stores an EMPTY string!
        - FIX: Call cin.ignore() after `cin >>` before calling getline().

    cin.ignore():
        - Discards characters from the input buffer.
        - cin.ignore();                              // discards 1 character (e.g. '\n')
        - cin.ignore(1000, '\n');                    // discards up to 1000 chars or until '\n'
        - cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discards EVERYTHING left on line

    cin.clear():
        - When user enters WRONG datatype (e.g. types "abc" for an `int`),
          cin enters a FAIL state and stops accepting ALL future inputs!
        - cin.clear() resets the error flags so cin works again.
        - IMPORTANT: cin.clear() does NOT remove the bad text ("abc") from the buffer!
          You MUST follow it with cin.ignore(...) to throw away the bad input:

          int x;
          while (!(cin >> x)) {
              cin.clear();  // 1. reset fail state
              cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 2. clear bad input
              cout << "Invalid! Enter an integer: ";
          }
*/

/*  Special Types of Variables

    Compound & User-Defined Types (Data Structures & Memory):
    - Contiguous / Grouped Data: Arrays, Structs, Objects (Classes)
    - Memory Addresses & Aliases: Pointers (*), References (&)
    - Named Integer Constants: Enums 



    ARRAYS:
    A special fixed size collection of data that contains
    homogeneous datatype values in contiguous memory locations

    NOTE: Arrays BEHAVES like a pointer in expressions and functions

    - Fixed size once declared (cannot grow/shrink at runtime).
    - 0-based indexing: for size N, valid indexes are 0 to N - 1.
    - Out-of-bounds access (e.g. arr[5] on size 5) = garbage/crash
    - arr[i] same as *(arr + i) | Array Subscript Notation, Pointer/Offset Notation 
    - Array name alone decays to the address of its first element: arr == &arr[0]

    WAYS TO DECLARE & INITIALIZE ARRAYS:
        int arr[5] = {10, 20, 30, 40, 50};  // full initialization
        int arr2[] = {10, 20, 30};          // size auto-calculated as 3
        int arr3[5] = {10, 20};             // partial: {10, 20, 0, 0, 0} (rest become 0)
        int arr4[5] = {0};                  // ALL elements initialized to 0
        int arr5[5];                        // uninitialized: contains GARBAGE values!

    FINDING ARRAY LENGTH (only works in the SAME scope where array was declared):
        int len = sizeof(arr) / sizeof(arr[0]);  // 20 / 4 = 5

    LOOPING THROUGH AN ARRAY:
        for (int i = 0; i < 5; i++) {
            cout << arr[i] << " ";
        }

    2D ARRAYS (table of rows & columns):
        int grid[2][3] = { {1, 2, 3}, {4, 5, 6} }; // 2 rows, 3 cols
        cout << grid[1][2];  // prints 6 (row 1, col 2)

    ARRAY DECAY & POINTER COMPARISON:
        int arr[5] = {10, 20, 30, 40, 50};
        cout << arr[4];      // prints 50

        int* p = arr;        // arr decays to &arr[0] (array-to-pointer decay rule)

        cout << sizeof(arr); // Prints 20 (true array size: 5 * 4)
        cout << sizeof(p);   // Prints 8  (pointer size on 64-bit)

        cout << *(arr + 2);  // Prints 30 (arr decayed to pointer here)
        cout << arr[2];      // Prints 30 (exact same thing)
        // Note: you CANNOT reassign arr (arr = p; is an error), but you CAN do p++!

    POINTER:
    A variable that stores the MEMORY ADDRESS (storage location) of another variable.
    It doesn't hold the data itself, it just holds the address of the variable it points to.

    POINTER VARIABLE HAS:
        0. keyword / qualifier (optional)
        1. datatype / value type (size is 8 BYTES for ALL pointer types on 64-bit systems,
           4 bytes on 32-bit systems)
        2. name / identifier
        3. address (depends on datatype) - changeable if not const

        RULES:
        - A variable's datatype and const qualifier carry over to its pointer
          (e.g., const int x = 5; requires const int* p = &x;).
        - Always initialize unused pointers to nullptr (avoids wild/garbage pointers).
        - const int* p  -> pointer to constant data (can change p, CANNOT change *p)
        - int* const p  -> constant pointer (can change *p, CANNOT change p)
        - Pointer arithmetic scales by sizeof(type):
          if p is int*, p + 1 moves forward by 4 bytes (not 1 byte!).

    HOW TO USE POINTER VARIABLES:
        1. Declare                  int age;  int *p;
        2. Initialize               p = &age;
        3. Declare + Initialize     int *p = &age;

    HOW POINTER VARIABLES WORK:
        datatype* pointerName = &otherVariable;

        &  <-- address-of operator (reference)      cout << &age;  // prints address
        *  <-- dereference operator (indirection)   cout << *p;    // prints value at address

        reference   = stored address in pointer     cout << p;
        dereference = value at stored address       cout << *p;    // dereference = indirection

    COMMON QUIZ TRAPS:
        - int *p, q;    --> p is a pointer, q is a NORMAL int! Use: int *p, *q;
        - *p = 20;      --> changes the ORIGINAL variable it points to
        - Dereferencing nullptr or an uninitialized pointer crashes the program
*/

int main()
{
    /* PROBLEM 1:
        a. Initialize 2 normal int variables, and point to them using two pointers
        b. Print addresses of both variables using reference (&) and pointers
        c. Print values of both variables using variables and pointers (dereference)
        d. Modify 'a' via its pointer, then print addition using variables and pointers
    */

    int a = 5, b = 10;
    int *c = &a, *d = &b;

    // Addresses
    cout << "Address of a (&a / c): " << &a << " / " << c << endl;
    cout << "Address of b (&b / d): " << &b << " / " << d << endl;

    // Values
    cout << "Value of a (a / *c):   " << a << " / " << *c << endl;
    cout << "Value of b (b / *d):   " << b << " / " << *d << endl;

    // Addition
    cout << "Sum using variables:   " << a + b << endl;
    cout << "Sum using pointers:    " << *c + *d << endl;

    // Bonus: Modifying a variable indirectly through a pointer
    *c = 25; // dereference pointer c (which holds a's address) and assign 25 to a

        //reference = variable's address
        //dereference = accessing the variable at stored address
        
    cout << "New value of a after *c = 25: " << a << endl;

    // Bonus: Safe null pointer initialization
    int *safePtr = nullptr;

    return 0;
}
