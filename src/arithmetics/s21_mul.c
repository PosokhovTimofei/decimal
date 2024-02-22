#include "../s21_decimal.h"

int s21_mul(s21_decimal multiplicand, s21_decimal multiplier,
            s21_decimal *product) {
  product->bits[0] = product->bits[1] = product->bits[2] = product->bits[3] = 0;
  int result = 0;
  int sign_result = 5;

  if (s21_get_sign(multiplicand) != s21_get_sign(multiplier)) {
    sign_result = 1;
  } else {
    sign_result = 0;
  }

  s21_set_sign(&multiplicand, 0);
  s21_set_sign(&multiplier, 0);

  int last_bit_index = getBitLast(multiplicand);

  for (int i = 0; i <= last_bit_index; i++) {
    s21_decimal tmp_product = {{0, 0, 0, 0}};
    int bit_multiplicand = s21_get_bit(multiplicand, i);

    if (bit_multiplicand) {
      tmp_product = multiplier;
      leftShift(&tmp_product, i);
      result = addBit(*product, tmp_product, product);
    }
  }

  if (result) {
    while (s21_get_exp(multiplicand) > 0 || s21_get_exp(multiplier) > 0) {
      s21_decimal *smaller_value, *larger_value;

      if (getBitLast(multiplicand) > getBitLast(multiplier) &&
          s21_get_exp(multiplicand) > 0) {
        smaller_value = &multiplicand;
        larger_value = &multiplier;
      } else if (getBitLast(multiplier) > getBitLast(multiplicand) &&
                 s21_get_exp(multiplier) > 0) {
        smaller_value = &multiplier;
        larger_value = &multiplicand;
      } else {
        break;
      }

      int scale = s21_get_exp(*smaller_value);
      decreaseScale(smaller_value, 1);
      s21_set_exp(smaller_value, --scale);
      return s21_mul(*smaller_value, *larger_value, product);
    }
  }

  int scale = s21_get_exp(multiplicand) + s21_get_exp(multiplier);
  s21_set_exp(product, scale);
  s21_set_sign(product, sign_result);
  if (result && sign_result) result = 2;
  return result;
}
