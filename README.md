# Average_and_Median_filters
C implementation of Average and Median filter.
Applies averaging and median filters to a grayscale BMP image to remove "pepper" noise.

## Files

| File | Description |
|------|-------------|
| `main_pepper.c` | Main program — loads `Pepper.bmp`, applies both filters, saves results |
| `main_simple.c` | Simple demonstration with hardcoded test data |
| `average.c` / `average.h` | Averaging filter implementation |
| `median.c` / `median.h` | Median filter implementation |
| `Makefile` | Build system |

## Build

```bash
make
```

## Run

```bash
./main_pepper               # both filters
./main_pepper average       # averaging filter only
./main_pepper avg           # shorthand for averaging
./main_pepper median        # median filter only
./main_pepper med           # shorthand for median
```

Or using Make targets:

```bash
make run_both               # both filters (default)
make run_average            # averaging filter only
make run_median             # median filter only
```

## Output

- `pepper_average.bmp` — result of the averaging filter
- `pepper_median.bmp` — result of the median filter

## Clean

```bash
make clean       # remove build artifacts
make clean_all   # remove build artifacts + output BMPs
```
