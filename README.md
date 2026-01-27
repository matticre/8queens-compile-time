# Eight Queens Problem: Compile-Time Implementation

This project presents a solution to the [Eight Queens Problem](https://en.wikipedia.org/wiki/Eight_queens_puzzle). Unlike traditional implementations, this version calculates the entire solution at **compile time**.

## Overview

The logic for this implementation was inspired by a [talk](https://www.youtube.com/watch?v=aAY4RX2gtD0) I attended at a C++ conference in **Pavia on October 25th**. While the Eight Queens problem is a classic algorithmic challenge, solving it during compilation adds a layer of complexity that makes the project significantly more interesting.

I recreated this solution to deepen my understanding of **compile-time programming**. Shifting logic from runtime to compile-time often results in faster execution and allows for stricter code validation.

## Key Outcomes & Technical Features

Through this project, I achieved the following:

* **Mastering C++ Concepts:** I implemented a custom `concept` named `Solution` to enforce strict type requirements.
    ```cpp
    template <typename T>
    concept Solution = std::ranges::random_access_range<T> && 
                       std::same_as<std::ranges::range_value_t<T>, Queen>;
    ```
    This ensures that any type `T` used as a solution meets two criteria:
    * It must be a container allowing **random access** (e.g., `std::array`).
    * The elements within the container must be of the type **`Queen`**.

* **Backtracking Algorithms:** I practiced adapting the recursive backtracking algorithm to work within the constraints of constant expressions.

* **Refining `constexpr` Knowledge:** I improved my ability to use `constexpr` for complex logic, ensuring the compiler handles the heavy lifting before the program even runs.