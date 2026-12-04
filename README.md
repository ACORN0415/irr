# irr

[한국어](README.ko.md)

## Performance work in this fork

Based on the CRAN Git mirror of irr 0.85. The native loop keeps the original accumulation order and coincidence weights. In R, call `irr::kripp.alpha(x, method = "ordinal")` as usual.

**Benchmark.** 20 raters, 2,000 objects, five levels and 5% missing ratings. Warm elapsed time was measured three times on a
Ryzen 5 5600 host. Median time went from 1.164 s to 0.004833 s
with 1 worker(s) in the measured configuration.

```sh
git clone --branch kripp-alpha-native https://github.com/ACORN0415/irr.git
cd irr
R CMD INSTALL .
```

<!-- fork-validation: start -->
## Original vs. modified validation

Same inputs in separate R processes on a Ryzen 5 5600 with R 4.1.2. Synthetic inputs use seed 20261203. Timings are medians of three elapsed calls after one warm-up, in milliseconds. CPU worker counts are shown in the column headings. Extremely short timings are sensitive to call overhead.

Times cover the whole alpha calculation, including preparation of the coincidence matrix.

| Input | Original 1 | Modified 1 | Result |
| --- | ---: | ---: | --- |
| diagnoses, categorical clinician ratings | 3.368 | 0.612 | Identical |
| 12 raters x 1200 subjects, five scores, 5% NA | 234.54 | 2.237 | Identical |
| 24 raters x 3000 subjects, integer scores, 12% NA | 2,390.62 | 8.292 | Identical |

Results matched in all 3 cases. Equality checks cover return values, attributes and warning messages. Numeric comparisons allow a relative tolerance of 1e-12 when values are not identical.
<!-- fork-validation: end -->

## Expanded optimization

Unit-weight coincidence contributions reuse per-category counts. The ordinal disagreement stage now runs in quadratic time in the number of categories. On the 180-category ordinal case, the first modification took 76.6 ms and the expanded path took 1.41 ms with identical results.

[Project benchmarks](https://github.com/ACORN0415/r-package-performance#expanded-validation)
