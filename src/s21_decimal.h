#ifndef SRC_S21_DECIMAL_H_
#define SRC_S21_DECIMAL_H

#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define S21_MAX_EXP 97
#define S21_MIN_EXP -97
#define S21_MAX_UINT 4294967295

typedef struct {
  int bits[4];
} s21_decimal;

typedef struct {
  int bits[6];
  int scale;
} big_decimal;

#define S21_2IN32 4294967296

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_float_to_decimal(float src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);
void s21_zero_decimal(s21_decimal *dst);

int s21_is_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_greater(s21_decimal value_1, s21_decimal value_2);
int s21_is_less(s21_decimal value_1, s21_decimal value_2);
int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2);

s21_decimal *s21_copy(s21_decimal *dest, s21_decimal src);
int s21_floor(s21_decimal value, s21_decimal *result);
int s21_negate(s21_decimal value, s21_decimal *result);
s21_decimal *s21_reset(s21_decimal *value);
int s21_round(s21_decimal value, s21_decimal *result);
int s21_truncate(s21_decimal value, s21_decimal *result);

int s21_get_bit(s21_decimal dst, int index);
int getBitLast(s21_decimal value);
void s21_set_bit(s21_decimal *dst, int index, int bit);
int addBit(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_get_exp(s21_decimal dst);
void s21_set_exp(s21_decimal *dst, int exp);

s21_decimal *increaseScale(s21_decimal *value, int shift);
s21_decimal *decreaseScale(s21_decimal *value, int shift);
void alignmentScale(s21_decimal *value_1, s21_decimal *value_2);

int s21_get_sign(s21_decimal dst);
s21_decimal *s21_set_sign(s21_decimal *value, int bit);

s21_decimal *convert(s21_decimal *value);
int isNull(s21_decimal value);
int getFloatExp(float *value);
s21_decimal *leftShift(s21_decimal *value, int shift);
s21_decimal *convert(s21_decimal *value);

int basic_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result,
              int sign);
void s21_set_null(s21_decimal *src);
unsigned int s21_as_uint(int x);
int s21_as_int(unsigned int x);
int s21_drop_last_digit(s21_decimal *src);
int is_zero(s21_decimal a, s21_decimal b);
void to_big(s21_decimal from, big_decimal *to);
int basic_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result,
              int sign);
int s21_normalize_big(big_decimal *x1, big_decimal *x2);
int drop_big_digit(big_decimal *src, unsigned long long *first);
int last_one(big_decimal src, int small, int big);
int bank_rounding(big_decimal *src, unsigned long long div,
                  unsigned long long first);
int add_one(big_decimal *src);
void to_small(s21_decimal *result, big_decimal res);
int s21_mul10_big(big_decimal *src);
int add_for_mul(big_decimal res_value, big_decimal value_1, big_decimal *res);
void right_shift(s21_decimal *value);
void left_shift_big(big_decimal *value);
int get_bit(int src, int pos);
void set_bit(int *dst, int pos, int value);
int is_null(s21_decimal src);
#endif
