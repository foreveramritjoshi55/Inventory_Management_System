# ManuTrack

ManuTrack is a C++17 console inventory report app. It accepts between 1 and 1,000 products, validates product IDs, names, categories, quantities, and prices, then prints each product's stock value and the total inventory value.

## Build

With a C++17 compiler installed, run this from the project directory:

```sh
clang++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o manutrack
```

Or use `g++` in place of `clang++` if that is your compiler.

## Run

```sh
./manutrack
```

Enter the number of products, then provide each product's unique positive ID, name, category, stock quantity, and non-negative unit price. The app prints a report and exits. Inventory is held for that run only; it is not saved between runs.

If input ends before all product details are entered, ManuTrack exits without producing a partial inventory report.

## Demonstration

See the [verified sample run](DEMO.md) for a product-entry example and its inventory report.

## Engineering notes

- Products are represented by a `Product` structure and stored in a fixed-capacity `std::array`.
- Input helpers reject invalid numbers, blank text, duplicate IDs, and non-finite or negative prices.
- Duplicate ID detection scans previously entered products, giving O(n²) comparisons in the worst case across n product entries. Producing the report is O(n), treating text length as bounded.
- Storage reserves room for 1,000 products regardless of how many are entered. Product names and categories use additional string storage.

## Current limitations

Inventory is not saved between runs. Prices use floating-point arithmetic, and extreme quantity/price combinations are not checked for overflow in calculated stock values. This is a learning project rather than an accounting system.
