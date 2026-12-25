# ManuTrack sample run

This example was checked against the current program.

## Input

Enter one product with 20 units at $0.50 each:

```text
1
101
Steel bolts
Hardware
20
0.50
```

## Output excerpt

```text
===== INVENTORY REPORT =====
ID        Product      Category    Quantity      Unit Price       Stock Value
-----------------------------------------------------------------------------
101       Steel bolts  Hardware          20 $          0.50 $           10.00
-----------------------------------------------------------------------------
Products recorded: 1 / 1000
Total inventory value: $10.00
```

The report calculates stock value as quantity multiplied by unit price: `20 * 0.50 = 10.00`.

The report is displayed for the current run; it is not saved to disk.
