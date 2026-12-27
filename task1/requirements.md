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

