#ifndef S21_MATRIX_H
#define S21_MATRIX_H

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 1
#define FAILURE 0

#define OK 0
#define INCORRECT_MATRIX 1
#define CALC_ERROR 2

#define EPSILON 1e-07

typedef struct matrix_struct {
  double **matrix;
  int rows;
  int columns;
} s21_matrix;

typedef s21_matrix s21_matrix_t;

int s21_create_matrix(int rows, int columns, s21_matrix_t *result);
void s21_remove_matrix(s21_matrix_t *A);
int s21_eq_matrix(s21_matrix_t *A, s21_matrix_t *B);
int s21_sum_matrix(s21_matrix_t *A, s21_matrix_t *B, s21_matrix_t *result);
int s21_sub_matrix(s21_matrix_t *A, s21_matrix_t *B, s21_matrix_t *result);
int s21_mult_number(s21_matrix_t *A, double number, s21_matrix_t *result);
int s21_mult_matrix(s21_matrix_t *A, s21_matrix_t *B, s21_matrix_t *result);
int s21_transpose(s21_matrix_t *A, s21_matrix_t *result);
int s21_calc_complements(s21_matrix_t *A, s21_matrix_t *result);
int s21_determinant(s21_matrix_t *A, double *result);
int s21_inverse_matrix(s21_matrix_t *A, s21_matrix_t *result);

#endif