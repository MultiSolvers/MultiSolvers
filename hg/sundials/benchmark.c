#include "../build-support/core-timing.h"
#include <sundials/sundials_dense.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static void checked(int condition)
{
  if (!condition) { fprintf(stderr, "SUNDIALS operation or accuracy check failed\n"); exit(1); }
}

int main(void)
{
  const sunindextype size = 1000;
  SUNDlsMat matrix = SUNDlsMat_NewDenseMat(size, size);
  sunrealtype *right = calloc(size, sizeof(*right));
  sunrealtype *answer = calloc(size, sizeof(*answer));
  sunrealtype *beta = calloc(size, sizeof(*beta));
  sunrealtype *work = calloc(size, sizeof(*work));
  sunrealtype *scratch = calloc(size, sizeof(*scratch));
  double error = 0.0;
  checked(matrix && right && answer && beta && work && scratch);
  for (sunindextype column = 0; column < size; ++column) {
    for (sunindextype row = 0; row < size; ++row) {
      double value = row == column ? size + 2.0 :
                     ((double)((row + column + row * column) % 101) - 50.0) / 101.0;
      matrix->cols[column][row] = value;
      right[row] += value;
    }
  }
  double core_started = core_begin();
  checked(SUNDlsMat_DenseGEQRF(matrix, beta, work) == 0);
  core_end(core_started, "SUNDlsMat_DenseGEQRF");
  for (sunindextype row = 0; row < size; ++row)
    for (sunindextype column = row; column < size; ++column)
      answer[row] += matrix->cols[column][row];
  checked(SUNDlsMat_DenseORMQR(matrix, beta, answer, work, scratch) == 0);
  for (sunindextype row = 0; row < size; ++row) {
    checked(isfinite(work[row]));
    error = fmax(error, fabs(work[row] - right[row]) / (1.0 + fabs(right[row])));
  }
  printf("SUNDIALS QR n=%lld accuracy=PASS (max_error < 1e-9)\n", (long long)size);
  checked(error < 1e-9);
  SUNDlsMat_DestroyMat(matrix);
  free(right); free(answer); free(beta); free(work); free(scratch);
  return 0;
}
