#include "s21_matrix.h"

int s21_create_matrix(int rows, int columns, s21_matrix_t *result) {
  int status = OK;
  if (rows <= 0 || columns <= 0 || result == NULL) status = INCORRECT_MATRIX;

  result->rows = rows;
  result->columns = columns;
  result->matrix = (double **)calloc(rows, sizeof(double *));

  if (result->matrix == NULL) status = INCORRECT_MATRIX;

  for (int i = 0; i < rows; i++) {
    result->matrix[i] = (double *)calloc(columns, sizeof(double));

    if (result->matrix[i] == NULL) {
      for (int j = 0; j < i; j++) {
        free(result->matrix[j]);
      }
      free(result->matrix);
      status = INCORRECT_MATRIX;
    }
  }
  return status;
}

void s21_remove_matrix(s21_matrix_t *A) {
  if (A != NULL && A->matrix != NULL) {
    for (int i = 0; i < A->rows; i++) {
      if (A->matrix[i] != NULL) {
        free(A->matrix[i]);
      }
    }

    free(A->matrix);

    A->matrix = NULL;
    A->rows = 0;
    A->columns = 0;
  }
}

int s21_eq_matrix(s21_matrix_t *A, s21_matrix_t *B) {
  int status = SUCCESS;
  if (A == NULL || B == NULL || A->rows <= 0 || A->columns <= 0 ||
      A->rows != B->rows || A->columns != B->columns)
    status = FAILURE;

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (fabs(A->matrix[i][j] - B->matrix[i][j]) > EPSILON) {
        status = FAILURE;
      }
    }
  }

  return status;
}

int s21_sum_matrix(s21_matrix_t *A, s21_matrix_t *B, s21_matrix_t *result) {
  int status = OK;

  if (A == NULL || B == NULL || result == NULL || A->matrix == NULL ||
      B->matrix == NULL || A->rows <= 0 || A->columns <= 0 || B->rows <= 0 ||
      B->columns <= 0) {
    status = INCORRECT_MATRIX;
  } else if (A->rows != B->rows || A->columns != B->columns) {
    status = CALC_ERROR;
  } else {
    status = s21_create_matrix(A->rows, A->columns, result);

    if (status == OK) {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
        }
      }
    }
  }
  return status;
}

int s21_sub_matrix(s21_matrix_t *A, s21_matrix_t *B, s21_matrix_t *result) {
  int status = OK;

  if (A == NULL || B == NULL || result == NULL || A->matrix == NULL ||
      B->matrix == NULL || A->rows <= 0 || A->columns <= 0 || B->rows <= 0 ||
      B->columns <= 0) {
    status = INCORRECT_MATRIX;
  } else if (A->rows != B->rows || A->columns != B->columns) {
    status = CALC_ERROR;
  } else {
    status = s21_create_matrix(A->rows, A->columns, result);

    if (status == OK) {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
        }
      }
    }
  }
  return status;
}

int s21_mult_number(s21_matrix_t *A, double number, s21_matrix_t *result) {
  int stat = OK;
  if (A == NULL || result == NULL || A->matrix == NULL || A->rows <= 0 ||
      A->columns <= 0) {
    stat = INCORRECT_MATRIX;
  }

  int status = s21_create_matrix(A->rows, A->columns, result);
  if (status != OK) {
    stat = status;
  }

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] * number;
    }
  }

  return stat;
}

int s21_mult_matrix(s21_matrix_t *A, s21_matrix_t *B, s21_matrix_t *result) {
  int stat = OK;
  if (A == NULL || B == NULL || result == NULL || A->matrix == NULL ||
      B->matrix == NULL || A->rows <= 0 || A->columns <= 0 || B->rows <= 0 ||
      B->columns <= 0) {
    stat = INCORRECT_MATRIX;
  }

  if (A->columns != B->rows) {
    stat = CALC_ERROR;
  }

  int status = s21_create_matrix(A->rows, B->columns, result);
  if (status != OK) {
    stat = status;
  }
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < B->columns; j++) {
      result->matrix[i][j] = 0;
      for (int k = 0; k < A->columns; k++) {
        result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
      }
    }
  }
  return stat;
}

int s21_transpose(s21_matrix_t *A, s21_matrix_t *result) {
  int status = OK;
  if (A == NULL || result == NULL || A->matrix == NULL || A->rows <= 0 ||
      A->columns <= 0) {
    status = INCORRECT_MATRIX;
  } else {
    status = s21_create_matrix(A->columns, A->rows, result);

    if (status == OK) {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[j][i] = A->matrix[i][j];
        }
      }
    }
  }

  return status;
}

void get_submatrix(s21_matrix_t *A, s21_matrix_t *sub, int skip_row,
                   int skip_col) {
  int m = 0;
  for (int i = 0; i < A->rows; i++) {
    if (i == skip_row) continue;
    int n = 0;
    for (int j = 0; j < A->columns; j++) {
      if (j == skip_col) continue;
      sub->matrix[m][n] = A->matrix[i][j];
      n++;
    }
    m++;
  }
}

int s21_get_element_complement(s21_matrix_t *A, s21_matrix_t *result, int i,
                               int j) {
  s21_matrix_t sub = {0};
  int status = s21_create_matrix(A->rows - 1, A->columns - 1, &sub);

  if (status == OK) {
    double det = 0;
    get_submatrix(A, &sub, i, j);
    s21_determinant(&sub, &det);
    result->matrix[i][j] = det * pow(-1, i + j);
    s21_remove_matrix(&sub);
  }

  return status;
}

int s21_calc_complements(s21_matrix_t *A, s21_matrix_t *result) {
  int status = OK;
  if (A == NULL || result == NULL || A->matrix == NULL || A->rows <= 0 ||
      A->columns <= 0) {
    status = INCORRECT_MATRIX;
  } else if (A->rows != A->columns) {
    status = CALC_ERROR;
  } else {
    status = s21_create_matrix(A->rows, A->columns, result);

    if (status == OK && A->rows == 1) {
      result->matrix[0][0] = 1.0;
    } else if (status == OK) {
      for (int i = 0; i < A->rows && status == OK; i++) {
        for (int j = 0; j < A->columns && status == OK; j++) {
          status = s21_get_element_complement(A, result, i, j);
        }
      }
    }
  }

  return status;
}

int s21_determinant(s21_matrix_t *A, double *result) {
  int stat = OK;
  if (A == NULL || result == NULL || A->matrix == NULL || A->rows <= 0 ||
      A->columns <= 0) {
    stat = INCORRECT_MATRIX;
  }

  if (A->rows != A->columns) {
    stat = CALC_ERROR;
  }

  if (A->rows == 1) {
    *result = A->matrix[0][0];
  } else if (A->rows == 2) {
    *result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
  } else {
    *result = 0;
    int status = OK;

    for (int j = 0; j < A->columns && status == OK; j++) {
      s21_matrix_t sub;
      status = s21_create_matrix(A->rows - 1, A->columns - 1, &sub);

      if (status == OK) {
        double sub_det = 0;
        get_submatrix(A, &sub, 0, j);

        s21_determinant(&sub, &sub_det);

        double sign = ((j % 2) == 0) ? 1.0 : -1.0;
        *result += sign * A->matrix[0][j] * sub_det;

        s21_remove_matrix(&sub);
      }
    }
  }
  return stat;
}

int s21_inverse_matrix(s21_matrix_t *A, s21_matrix_t *result) {
  int status = OK;
  if (A == NULL || result == NULL || A->matrix == NULL || A->rows <= 0 ||
      A->columns <= 0) {
    status = INCORRECT_MATRIX;
  } else if (A->rows != A->columns) {
    status = CALC_ERROR;
  } else {
    double det = 0.0;
    status = s21_determinant(A, &det);

    if (status == OK && fabs(det) < 1e-7) {
      status = CALC_ERROR;
    }
    if (status == OK) {
      if (A->rows == 1) {
        status = s21_create_matrix(1, 1, result);
        if (status == OK) result->matrix[0][0] = 1.0 / det;
      } else {
        s21_matrix_t comp = {0}, trans = {0};
        status = s21_calc_complements(A, &comp);
        if (status == OK) status = s21_transpose(&comp, &trans);
        if (status == OK) status = s21_mult_number(&trans, 1.0 / det, result);

        s21_remove_matrix(&trans);
        s21_remove_matrix(&comp);
      }
    }
  }
  return status;
}
