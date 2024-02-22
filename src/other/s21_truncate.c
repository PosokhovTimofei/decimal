#include "../s21_decimal.h"

int s21_truncate(s21_decimal value, s21_decimal *result) {
  s21_set_null(result);
  int sign = s21_get_sign(value);
  *result = value;
  int pow = s21_get_exp(value);
  for (int i = 0; i < pow; i++) s21_drop_last_digit(result);
  s21_set_exp(result, 0);
  if (sign) s21_set_sign(result, 1);

  return 0;
}