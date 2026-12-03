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
    for (R_xlen_t subject = 0; subject < nsubjects; ++subject) {
        if (subject % 256 == 0)
            R_CheckUserInterrupt();
        const int *column = index + subject * nraters;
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

static const R_CallMethodDef methods[] = {
    {"irr_coincidence", (DL_FUNC) &coincidence, 4},
    {NULL, NULL, 0}
};

void R_init_irr(DllInfo *dll)
{
    R_registerRoutines(dll, NULL, methods, NULL, NULL);
    R_useDynamicSymbols(dll, FALSE);
}
