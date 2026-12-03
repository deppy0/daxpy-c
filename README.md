# daxpy-c: Comparison of a C and an Assembly kernel performing a DAXPY function
LBYARCH S30G

Members:
* LAGUERTA, Kurt Anjo Azucena

# Performance Comparison & Analysis

## Methodology
* A C kernel `daxpy` function was created consisting of a for-loop performing the DAXPY formula $Z[i]=A*X[i]+Y[i]$.
* An Assembly x86-64 kernel `asmdaxpy` program was also created consisting of scalar SIMD instructions: `movsd`, `mulsd`, and `addsd` performing the same DAXPY formula.
* These kernels are to be tested on $30$ timed runs each in a 64-bit AMD Ryzen 5 5500U 8GB laptop, performing DAXPY on randomized contents of the $X$ and $Y$ vectors of sizes $n=$ $2^{20}$, $2^{24}$, and $2^{26}$.
* The time elapsed on all the runs for each kernel are then averaged to obtain their average times in milliseconds.

---

## Timed Comparisons and Observation

### Debug

| $n$ | C `daxpy` (in ms) | ASM x86-64 `asmdaxpy` (in ms) | Time difference (in ms) | Speed comparison | Errors |
| :---: | :---: | :---: | :---: | :---: | :---: |
| $2^{20}$ | 2.771 | 1.691 | 1.080 | 1.64× (ASM) | 0 |
| $2^{24}$ | 43.844 | 26.739 | 17.105 | 1.64× (ASM) | 0 |
| $2^{26}$ | 189.719 | 118.888 | 70.831 | 1.60× (ASM) | 0 |

* During debug mode, Visual Studio's compiler seems to not be doing additional optimizations on the C's `daxpy` function, and probably also adding additional runtime load while running under Visual Studio, which makes it about $1.6\times$ slower than the externally imported `asmdaxpy` function.

### Release

| $n$ | C `daxpy` (in ms) | ASM x86-64 `asmdaxpy` (in ms) | Time difference (in ms) | Speed comparison | Errors |
| :---: | :---: | :---: | :---: | :---: | :---: |
| $2^{20}$ | 1.644 | 1.788 | 0.144 | 1.09× (C) | 0 |
| $2^{24}$ | 26.743 | 28.770 | 2.027 | 1.08× (C) | 0 |
| $2^{26}$ | 113.872 | 127.349 | 13.477 | 1.12× (C) | 0 |

* C's `daxpy` function has significantly improved its performance after being built however, and managed to modestly passed `asmdaxpy`'s performance by around $1.1\times$. `asmdaxpy` has kept the simple SIMD instructions to perform the DAXPY operation for both the Debug and Release trials, whilst C's `daxpy` seems to have done some additional optimizations during compilation to ensure a faster run on the resulting executable file.

---

## Correctness

* Despite the differences in performance, both DAXPY functions have yield identical resulting $Z$ vectors.

---

## Appendix

### Screenshots (Debug)

Debug - $n=2^{20}$

![Debug 2^20](screenshots/Debug-1.png)

Debug - $n=2^{24}$

![Debug 2^24](screenshots/Debug-2.png)

Debug - $n=2^{26}$

![Debug 2^26](screenshots/Debug-3.png)

#### Screenshots (Release)

Release - $n=2^{20}$

![Release 2^20](screenshots/Release-1.png)

Release - $n=2^{24}$

![Release 2^24](screenshots/Release-2.png)

Release - $n=2^{26}$

![Release 2^26](screenshots/Release-3.png)

### Demo Video

* [Link](https://drive.google.com/file/d/1ae3SQ94Wdr_P2fyy6YsvXBjbSZWWPVb6/view?usp=drive_link)
