# Municipal Water Billing — Assignment 1, CO1

GitHub repository: https://github.com/rohitnew1115-prog/CSA02-Assignment1-CO1

Course CSA02, C Programming. 

## Build and run

The recorded compiler is Zig 0.17.1, using its Clang-based C driver. The department's requested GCC command is `gcc -Wall -Wextra -std=c11 task4/main.c -o water`. The executed equivalent was `zig cc -std=c11 -Wall -Wextra -O0 task4/main.c -o task4/program.exe`. Run the executable and enter previous reading, current reading, connection, period and rollover flag. Codes are 0 domestic / 1 commercial, 0 off-peak / 1 peak, and 0 no rollover / 1 one rollover. Build other tasks with the same flags and their respective main.c paths. Output files record observed runs.

## Task 1 — Requirements and data

| Field | Role | Representation |
|---|---|---|
| Previous, current | Input | unsigned integer, 0–99999 |
| Connection, period | Input | enum codes 0–1 |
| Rollover | Input | integer 0 or 1 |
| Units | Intermediate | unsigned integer |
| Service fee, rates | Configuration | signed 64-bit integer paise |
| Usage charge, bill | Output and intermediate | signed 64-bit integer paise |

Readings are whole cubic units. This example assumes a five-digit register and at most one rollover. A decreasing reading requires an explicit rollover flag. A rollover flag with a nondecreasing reading is rejected as ambiguous. The first 10 units cost 100 paise each, the next 10 cost 150 each, and further units cost 200 each. Commercial usage costs twice the domestic usage rate. Peak usage adds 20%. The fixed fee is 5000 paise and is charged even for zero consumption. These are illustrative tariff assumptions.

Validation rules require both readings to be below the modulus, valid connection and period codes, a binary rollover flag, a decreasing reading only with rollover, and no ambiguous rollover. A bill must be at least the fixed fee and its usage must match the slab calculation. Invalid text and extra fields are rejected.

For fixed-width decimal strings, verify length and each digit, then accumulate the value while checking range. Five ASCII digits take five bytes without a terminator, versus sizeof(unsigned) bytes for an integer. A string comparison takes up to five character comparisons and agrees with numeric order only for equal-width zero-padded digits. Integer comparison uses a constant number of operations.

## Task 2 — Types and accuracy

The task2 program prints actual sizes and limits using sizeof, limits.h and float.h. The observed output is in task2/output.txt. Ten additions of 0.1 show binary floating-point rounding. Integer paise keep the chosen rates exact. A signed 64-bit total provides room for accumulation, although district totals still need overflow checks. Double rupees and int64_t paise commonly both occupy eight bytes. Each addition is constant time, with platform-dependent instruction costs. Floating-point error can accumulate over many bills.

For rollover, calculate (modulus - previous) + current when current is lower and rollover is confirmed. Check the range first. Unsigned operands undergo integer promotions where applicable, and unsigned subtraction can wrap. The branch prevents a negative mathematical difference from being treated as consumption.

## Task 3 — Configuration

task3/config.h contains the register modulus, slab thresholds, typed rate array, fee and enumerated categories. Macros provide preprocessing constants and allow the fee to be overridden with -D. Typed constants give the rates a checked type. Enumerators name discrete categories. DEBUG enables diagnostic output without changing the calculation. The task3 output files demonstrate changing the fee with one compiler definition.

Central definitions reduce inconsistent updates. Both approaches have constant-time arithmetic, but repeated literals require searching every calculation when rates change. For frequent updates, a validated external tariff table would be preferable.

## Task 4 — Build and validation

The program reads a line, parses five nonnegative integers, validates the record, calculates units and the progressive usage charge, then prints the bill in paise. It rejects missing or extra fields. The compiler command above enables warnings. The recorded build completed without warnings. Preprocessing expands directives, compilation translates C, assembly produces object code, and linking combines the objects and runtime.

| Input | Expected result |
|---|---|
| 100 110 0 0 0 | 10 units, 6000 paise |
| 100 100 0 0 0 | 0 units, 5000 paise |
| 0 20 0 0 0 | 20 units, 7500 paise |
| 0 21 0 0 0 | 21 units, 7700 paise |
| 10 5 0 0 0 | rejected, decreasing reading |
| 99998 3 0 0 1 | 5 units, 5500 paise |

See task4/tests.txt for observed command results. Named intermediates and a compact expression have the same asymptotic cost. Named slab quantities make errors easier to locate and may use temporary storage that the compiler can optimize away.

The prototype is suitable for a small controlled trial. District release requires persistent storage and duplicate detection for incoming readings. It also needs checked aggregate arithmetic and versioned tariffs to prevent overflow and ensure reproducible bills.

## Task 5 — Extension and testing

The Reading structure includes a tariff period. An interval extension can add start and end timestamps and a tariff version, split intervals at period boundaries, and call the same slab function for each applicable portion. Define whether slabs reset per month or interval before deployment. The current implementation applies one period per reading.

The task5 test program checks zero, values below, at and above both thresholds, rollover, decreasing and out-of-range readings, invalid category and period, commercial peak, and ambiguous rollover. Each case checks the expected bill or rejection. A 100,000-record loop exercises repeated calculation. See task5/output.txt for results and rejection reasons.

Modify the design for district use while retaining the validated calculation. Store tariff periods in a table with effective dates. Named constants are easy to inspect for a small fixed set, while tables support additional periods without expanding branching logic. A linear lookup takes O(k) for k periods. Sorted intervals can support O(log k) lookup. Validate table overlaps and version changes before use.

## Reflection

The central design decision was to represent money in integer paise and keep the tariff definitions separate from the calculation. This makes the rounding policy explicit and reduces the chance of changing only one rate. The floating-point experiment exposed a small discrepancy after repeated additions of 0.1. Although the displayed amount may look correct after formatting, the stored result can differ from the mathematical value. The billing calculation avoids that issue by using whole paise and integer rates. Another important boundary is a decreasing meter reading. Without a confirmed rollover flag, the calculation rejects it because the decrease could also represent a data error. The tests cover both valid rollover and an unconfirmed decrease. A future version should record meter timestamps and tariff versions alongside each bill. Those fields would help detect duplicate readings and reproduce historical bills after rates change. Larger batches should also use checked accumulation and persistent rejection logs so that unusual records can be reviewed without interrupting the entire processing run.


## Repository link

https://github.com/rohitnew1115-prog/CSA02-Assignment1-CO1
