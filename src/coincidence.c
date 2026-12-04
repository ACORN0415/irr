#include <string.h>
#include <R.h>
#include <Rinternals.h>
#include <R_ext/Rdynload.h>

static SEXP coincidence(SEXP indices, SEXP raters, SEXP levels, SEXP weights)
{
    const int nraters = asInteger(raters);
    const int nlevels = asInteger(levels);
    const R_xlen_t nsubjects = XLENGTH(weights);
    SEXP output = PROTECT(allocMatrix(REALSXP, nlevels, nlevels));
    double *matrix = REAL(output);
    for (R_xlen_t i = 0; i < XLENGTH(output); ++i)
        matrix[i] = 0;
    const int *index = INTEGER(indices);
    const double *divisor = REAL(weights);
    const int unit_counts_are_exact =
        (long double) nraters * (nraters - 1) * nsubjects <= 9007199254740992.0L;
    int *counts = (int *) R_alloc(nlevels, sizeof(int));
    int *seen = (int *) R_alloc(nlevels < nraters ? nlevels : nraters, sizeof(int));
    memset(counts, 0, (size_t) nlevels * sizeof(int));
    for (R_xlen_t subject = 0; subject < nsubjects; ++subject) {
        if (subject % 256 == 0)
            R_CheckUserInterrupt();
        const int *column = index + subject * nraters;
        if (unit_counts_are_exact && divisor[subject] == 1) {
            /* Unit weights are integer additions. Aggregate repeated categories
               without changing the order of fractional-weight updates. */
            int categories = 0;
            for (int i = 0; i < nraters; ++i) {
                if (column[i] == NA_INTEGER)
                    continue;
                const int code = column[i] - 1;
                if (counts[code]++ == 0)
                    seen[categories++] = code;
            }
            for (int i = 0; i < categories; ++i) {
                const int left = seen[i];
                const R_xlen_t left_col = (R_xlen_t) left * nlevels;
                matrix[left_col + left] += (double) counts[left] * (counts[left] - 1);
                for (int j = i + 1; j < categories; ++j) {
                    const int right = seen[j];
                    const R_xlen_t right_col = (R_xlen_t) right * nlevels;
                    matrix[left_col + right] += (double) counts[left] * counts[right];
                    matrix[right_col + left] = matrix[left_col + right];
                }
                counts[left] = 0;
            }
            continue;
        }
        for (int first = 0; first < nraters - 1; ++first) {
            if (column[first] == NA_INTEGER)
                continue;
            int left = column[first] - 1;
            for (int second = first + 1; second < nraters; ++second) {
                if (column[second] == NA_INTEGER)
                    continue;
                int right = column[second] - 1;
                R_xlen_t offset = left + (R_xlen_t) right * nlevels;
                matrix[offset] += (1 + (left == right)) / divisor[subject];
                if (left != right)
                    matrix[right + (R_xlen_t) left * nlevels] = matrix[offset];
            }
        }
    }
    UNPROTECT(1);
    return output;
}

static SEXP disagreement(SEXP totals, SEXP values, SEXP method)
{
    const int kind = asInteger(method);
    const R_xlen_t levels = XLENGTH(totals);
    const R_xlen_t pairs = levels * (levels - 1) / 2;
    const double *count = REAL(totals);
    const double *value = REAL(values);
    SEXP result = PROTECT(allocVector(VECSXP, 2));
    SEXP expected = PROTECT(allocVector(REALSXP, pairs));
    SEXP squared = PROTECT(allocVector(REALSXP, pairs));
    double *product = REAL(expected);
    double *distance = REAL(squared);

    for (R_xlen_t left = 0; left < levels - 1; ++left) {
        if (left % 32 == 0)
            R_CheckUserInterrupt();
        double partial = count[left] / 2;
        for (R_xlen_t right = left + 1; right < levels; ++right) {
            const R_xlen_t offset = right * (right - 1) / 2 + left;
            product[offset] = count[left] * count[right];
            if (kind == 1) {
                distance[offset] = 1;
            } else if (kind == 2) {
                const double gap = partial + count[right] / 2;
                distance[offset] = gap * gap;
                partial += count[right];
            } else {
                const double diff = value[left] - value[right];
                const double sum = value[left] + value[right];
                distance[offset] = kind == 3 ? diff * diff : (diff * diff) / (sum * sum);
            }
        }
    }

    SET_VECTOR_ELT(result, 0, expected);
    SET_VECTOR_ELT(result, 1, squared);
    UNPROTECT(3);
    return result;
}

static const R_CallMethodDef methods[] = {
    {"irr_coincidence", (DL_FUNC) &coincidence, 4},
    {"irr_disagreement", (DL_FUNC) &disagreement, 3},
    {NULL, NULL, 0}
};

void R_init_irr(DllInfo *dll)
{
    R_registerRoutines(dll, NULL, methods, NULL, NULL);
    R_useDynamicSymbols(dll, FALSE);
}
