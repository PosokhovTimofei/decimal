#include "../s21_decimal.h"

int s21_get_bit(s21_decimal dst, int index) {
  int mask = 1u << (index % 32);
  return (dst.bits[index / 32] & mask) != 0;
}

int getBitLast(s21_decimal value) {
  int bitLast = 95;
  for (; (bitLast >= 0) && (!s21_get_bit(value, bitLast));) bitLast -= 1;
  return bitLast;
}

void s21_set_bit(s21_decimal *dst, int index, int bit) {
  int mask = 1u << (index % 32);
  if (bit == 0)
    dst->bits[index / 32] = dst->bits[index / 32] & ~mask;
  else
    dst->bits[index / 32] = dst->bits[index / 32] | mask;
}

int addBit(s21_decimal decimal1, s21_decimal decimal2, s21_decimal *result) {
  int carry = 0;        // Перенос
  int hasOverflow = 0;  // Признак переполнения

  // Проходим по всем битам
  for (int i = 0; i < 96; i += 1) {
    int bitValue1 = s21_get_bit(decimal1, i);  // Бит первого числа
    int bitValue2 = s21_get_bit(decimal2, i);  // Бит второго числа

    // Выполняем сложение для текущего бита
    if (bitValue1 == 0 && bitValue2 == 0) {  // Если оба бита равны 0
      if (carry == 1) {
        s21_set_bit(result, i, 1);  // Устанавливаем бит результата в 1
        carry = 0;  // Сбрасываем перенос
      } else {
        s21_set_bit(result, i, 0);  // Устанавливаем бит результата в 0
      }
    } else if (bitValue1 != bitValue2) {  // Если биты различны
      if (carry == 1) {
        s21_set_bit(result, i, 0);  // Устанавливаем бит результата в 0
      } else {
        s21_set_bit(result, i, 1);  // Устанавливаем бит результата в 1
      }
    } else {  // Если оба бита равны 1
      if (carry == 1) {
        s21_set_bit(result, i, 1);  // Устанавливаем бит результата в 1
      } else {
        s21_set_bit(result, i, 0);  // Устанавливаем бит результата в 0
      }
      carry = 1;  // Устанавливаем перенос
    }

    // Проверяем наличие переполнения
    if (i == 95 && carry == 1 && s21_get_bit(decimal1, 97) == 0 &&
        s21_get_bit(decimal2, 97) == 0) {
      hasOverflow = 1;
    }
  }

  // Возвращаем признак переполнения
  return hasOverflow;
}

int s21_get_exp(s21_decimal dst) {
  int mask = 127 << 16; /* 127 == 11111111 (23 - 16 биты степени) */
  int exp = (mask & dst.bits[3]) >> 16;
  return exp;
}

// Устанавливает степень
void s21_set_exp(s21_decimal *dst, int exp) {
  int sign = 0;
  sign = s21_get_sign(*dst);
  dst->bits[3] = 0;
  exp <<= 16;
  dst->bits[3] = exp | dst->bits[3];
  if (sign) s21_set_sign(dst, exp);
}

s21_decimal *increaseScale(s21_decimal *value, int shift) {
  if (s21_get_exp(*value) + shift < 29) {
    s21_set_exp(value, s21_get_exp(*value) + shift);
    s21_decimal auxValue_1 = *value, auxValue_2 = *value;
    if (addBit(*leftShift(&auxValue_1, 1), *leftShift(&auxValue_2, 3), value))
      s21_set_bit(value, 96, 1);
  }
  return value;
}

s21_decimal *decreaseScale(s21_decimal *value, int shift) {
  for (int y = 0; y < shift; y += 1) {
    unsigned long long overflow = value->bits[2];
    for (int x = 2; x >= 0; x -= 1) {
      value->bits[x] = overflow / 10;
      overflow =
          (overflow % 10) * (S21_MAX_UINT + 1) + value->bits[x ? x - 1 : x];
    }
  }
  s21_set_exp(value, (s21_get_exp(*value) - shift));
  return value;
}

void alignmentScale(s21_decimal *decimal1, s21_decimal *decimal2) {
  int exp1 = s21_get_exp(*decimal1);
  int exp2 = s21_get_exp(*decimal2);

  // Проверяем, имеют ли числа разные показатели степени
  if (exp1 != exp2) {
    // Если показатель степени первого числа меньше показателя степени второго
    // числа, меняем местами числа для удобства обработки
    if (exp1 < exp2) {
      alignmentScale(decimal2, decimal1);
    } else {
      // Устанавливаем начальные значения масштабов для выравнивания
      int scaleLow = exp2;
      int scaleHigh = exp1;

      // Увеличиваем масштаб второго числа, пока его масштаб не станет равным
      // масштабу первого числа или пока не установится бит в 96 позиции второго
      // числа
      while ((scaleHigh - scaleLow) && !s21_get_bit(*decimal2, 96)) {
        increaseScale(decimal2, 1);
        scaleLow += 1;
      }

      // Уменьшаем масштаб первого числа, чтобы сделать его равным масштабу
      // второго числа
      for (; scaleHigh - scaleLow; scaleHigh -= 1) {
        decreaseScale(decimal1, scaleHigh - scaleLow);
        s21_set_exp(decimal1, scaleLow);
      }
    }
  }
}

int isNull(s21_decimal value) {
  return !value.bits[0] && !value.bits[1] && !value.bits[2];
}

int s21_get_sign(s21_decimal dst) { return (dst.bits[3] & 1u << 31) != 0; }

s21_decimal *s21_set_sign(s21_decimal *value, int bit) {
  value->bits[3] =
      (bit) ? (value->bits[3] | (1u << 31)) : (value->bits[3] & ~(1u << 31));
  return value;
}

int getFloatExp(float *value) {
  return ((*((int *)value) & ~(1u << 31)) >> 23) - 127;
}

s21_decimal *leftShift(s21_decimal *value, int shift) {
  if (!(getBitLast(*value) + shift > 95)) {
    for (int y = 0; y < shift; y += 1) {
      int bitTransfer_1 = s21_get_bit(*value, 31);
      int bitTransfer_2 = s21_get_bit(*value, 63);
      for (int x = 0; x < 3; x += 1) value->bits[x] <<= 1;
      if (bitTransfer_1) s21_set_bit(value, 32, 1);
      if (bitTransfer_2) s21_set_bit(value, 64, 1);
    }
  }
  return value;
}

s21_decimal *convert(s21_decimal *value) {
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal add = {{1, 0, 0, 0}};
  for (int x = 0; x < 3; x += 1) value->bits[x] = ~value->bits[x];
  addBit(*value, add, &result);
  for (int x = 0; x < 3; x += 1) value->bits[x] = result.bits[x];
  s21_set_bit(value, 97, 1);
  return value;
}

s21_decimal *s21_reset(s21_decimal *value) {
  for (int x = 0; x < 4; x += 1) value->bits[x] = 0;
  return value;
}

s21_decimal *s21_copy(s21_decimal *dest, s21_decimal src) {
  for (int x = 0; x < 4; x += 1) dest->bits[x] = src.bits[x];
  return dest;
}

void s21_set_null(s21_decimal *src) {
  for (int i = 0; i < 4; i++) {
    src->bits[i] = 0;
  }
}

unsigned int s21_as_uint(int x) { return *((unsigned int *)&x); }

int s21_as_int(unsigned int x) { return *((int *)&x); }

int s21_drop_last_digit(s21_decimal *src) {
  unsigned long long last, div;

  last = s21_as_uint(src->bits[2]);
  div = last % 10;
  src->bits[2] = s21_as_int((unsigned int)(last / 10));

  last = s21_as_uint(src->bits[1]) + div * S21_2IN32;
  div = last % 10;
  src->bits[1] = s21_as_int((unsigned int)(last / 10));

  last = s21_as_uint(src->bits[0]) + div * S21_2IN32;
  div = last % 10;
  src->bits[0] = s21_as_int((unsigned int)(last / 10));
  return (int)div;
}

int is_zero(s21_decimal a, s21_decimal b) {
  int res = 0;

  if (a.bits[0] == 0 && a.bits[1] == 0 && a.bits[2] == 0 && b.bits[0] == 0 &&
      b.bits[1] == 0 && b.bits[2] == 0)
    res = 1;

  return res;
}

void to_big(s21_decimal from, big_decimal *to) {
  for (int i = 0; i < 3; i++) {
    to->bits[i] = from.bits[i];
  }
  to->bits[3] = 0;
  to->bits[4] = 0;
  to->bits[5] = 0;
  to->scale = s21_get_exp(from);
}

int basic_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result,
              int sign) {
  int check = 0;
  big_decimal tmp_1, tmp_2;
  to_big(value_1, &tmp_1);
  to_big(value_2, &tmp_2);
  check = s21_normalize_big(&tmp_1, &tmp_2);
  big_decimal res = {{0}, 0};
  res.scale = tmp_1.scale;
  int add_bit = 0;

  unsigned long long first = 11;
  for (int i = 0; i < 192; i++) {
    int a = get_bit(tmp_1.bits[i / 32], i % 32);
    int b = get_bit(tmp_2.bits[i / 32], i % 32);
    set_bit(&(res.bits[i / 32]), i % 32, a ^ b ^ add_bit);
    add_bit = (a && b) || (b && add_bit) || (a && add_bit);
  }
  if (get_bit(res.bits[5], 31)) check = 1;
  if ((res.bits[5] || res.bits[4] || res.bits[3]) && res.scale == 0) {
    check = 1;
  } else if (res.bits[5] || res.bits[4] || res.bits[3]) {
    while ((res.bits[5] || res.bits[4] || res.bits[3]) && res.scale > 0) {
      check = drop_big_digit(&res, &first);
      res.scale -= 1;
    }
  }
  if ((res.bits[5] || res.bits[4] || res.bits[3])) check = 1;
  if (check) {
    check = sign ? 2 : 1;
    s21_set_null(result);
  } else {
    to_small(result, res);
    s21_set_sign(result, sign);
  }
  return check;
}

int s21_normalize_big(big_decimal *x1, big_decimal *x2) {
  int check = 0;
  big_decimal *x_fix;
  int diff;
  if (x1->scale <= x2->scale) {
    x_fix = x1;
    diff = x2->scale - x1->scale;
  } else {
    x_fix = x2;
    diff = x1->scale - x2->scale;
  }
  while (diff--) {
    check = s21_mul10_big(x_fix);
    if (check) break;
    x_fix->scale += 1;
  }
  return check;
}

int drop_big_digit(big_decimal *src, unsigned long long *first) {
  int check = 0;
  int big = 0;
  int small = 0;
  if (src->bits[5] || src->bits[4] || src->bits[3]) big = 1;
  unsigned long long last, div;

  last = s21_as_uint(src->bits[5]);
  div = last % 10;
  src->bits[5] = s21_as_int((unsigned int)(last / 10));
  for (int i = 0; i < 6; i++) {
  }
  for (int i = 4; i >= 0; i--) {
    last = s21_as_uint(src->bits[i]) + div * S21_2IN32;
    div = last % 10;
    src->bits[i] = s21_as_int((unsigned int)(last / 10));
  }
  if (!src->bits[5] && !src->bits[4] && !src->bits[3]) small = 1;
  if (!last_one(*src, small, big) && *first == 11) {
    *first = div;
  } else if (last_one(*src, small, big)) {
    check = bank_rounding(src, div, *first);
  }
  return check;
}

int last_one(big_decimal src, int small, int big) {
  int check = 0;
  if (big && small && src.scale < 29) {
    check = 1;
  } else if (src.scale - 1 == 28 && !big) {
    check = 1;
  }
  return check;
}

int bank_rounding(big_decimal *src, unsigned long long div,
                  unsigned long long first) {
  int check = 0;
  if (div > 5) {
    check = add_one(src);
  } else if (div == 5 && (first == 0 || first == 11)) {
    if (src->bits[0] % 2) check = add_one(src);
  } else if (div == 5) {
    check = add_one(src);
  }
  return check;
}

int add_one(big_decimal *src) {
  int check = 0;
  if (src->bits[0] == -1) {
    src->bits[0] += 1;
    if (src->bits[1] == -1) {
      src->bits[1] += 1;
      if (src->bits[2] == -1) {
        check = 1;
      } else {
        src->bits[2] += 1;
      }
    } else {
      src->bits[1] += 1;
    }
  } else {
    src->bits[0] += 1;
  }
  return check;
}

void to_small(s21_decimal *result, big_decimal res) {
  for (int i = 0; i < 3; i++) {
    result->bits[i] = res.bits[i];
  }
  s21_set_exp(result, res.scale);
}

int s21_mul10_big(big_decimal *src) {
  big_decimal res = {{0}, 0};
  s21_decimal value_2 = {{10, 0, 0, 0}};
  int check = 0;
  big_decimal tmp_1 = *src;
  while (!is_null(value_2) && !check) {
    if (get_bit(value_2.bits[0], 0)) check = add_for_mul(res, tmp_1, &res);
    left_shift_big(&tmp_1);
    if (get_bit(res.bits[5], 31)) check = 1;
    right_shift(&value_2);
  }
  res.scale = src->scale;
  *src = res;
  return check;
}

int add_for_mul(big_decimal res_value, big_decimal value_1, big_decimal *res) {
  int check = 0;
  int add_bit = 0;
  for (int i = 0; i < 192; i++) {
    int a = get_bit(value_1.bits[i / 32], i % 32);
    int b = get_bit(res_value.bits[i / 32], i % 32);
    set_bit(&(res->bits[i / 32]), i % 32, a ^ b ^ add_bit);
    add_bit = (a && b) || (b && add_bit) || (a && add_bit);
  }
  if (add_bit) check = 1;
  return check;
}

void right_shift(s21_decimal *value) {
  int old = 0;
  for (int i = 2; i >= 0; i--) {
    int new_bit = get_bit(value->bits[i], 0);
    value->bits[i] = value->bits[i] >> 1;
    set_bit(&(value->bits[i]), 31, old);
    old = new_bit;
  }
}

void left_shift_big(big_decimal *value) {
  int old = 0;
  for (int i = 0; i < 6; i++) {
    int new_bit = get_bit(value->bits[i], 31);
    value->bits[i] = value->bits[i] << 1;
    set_bit(&(value->bits[i]), 0, old);
    old = new_bit;
  }
}

int get_bit(int src, int pos) {
  if (src & (1 << pos)) {
    return 1;
  } else {
    return 0;
  }
}

void set_bit(int *dst, int pos, int value) {
  if (value) {
    *dst |= (1 << pos);
  } else {
    *dst &= ~(1 << pos);
  }
}

int is_null(s21_decimal src) {
  int res = 1;
  for (int i = 0; i < 3; i++) {
    if (src.bits[i] != 0) {
      res = 0;
      break;
    }
  }
  return res;
}