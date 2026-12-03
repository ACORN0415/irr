# irr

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
