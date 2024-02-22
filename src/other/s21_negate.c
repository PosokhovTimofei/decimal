#include "../s21_decimal.h"

int s21_negate(s21_decimal value, s21_decimal* result) {
  s21_copy(s21_reset(result), s21_get_sign(value) ? *s21_set_sign(&value, 0)
                                                  : *s21_set_sign(&value, 1));
  return 0;
}
