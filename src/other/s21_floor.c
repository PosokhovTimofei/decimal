#include "../s21_decimal.h"

int s21_floor(s21_decimal value, s21_decimal *result) {
  s21_set_null(result);
  *result = value;
  const s21_decimal one = {{1}};
  int sign = s21_get_sign(value);
  s21_set_sign(result, sign);
  s21_truncate(*result, result);
  if (s21_get_sign(value) && s21_get_exp(value)) {
    s21_sub(*result, one, result);
  }

  return 0;
}