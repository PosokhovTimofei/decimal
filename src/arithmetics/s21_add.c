#include "../s21_decimal.h"

// Функция для сложения двух чисел типа s21_decimal
// Возвращает 0 в случае успешного выполнения операции сложения
// Иначе возвращает код ошибки
int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  int operation_result = 0;  // Результат выполнения операции сложения
  int sign_1 = s21_get_sign(value_1);  // Знак первого числа
  int sign_2 = s21_get_sign(value_2);  // Знак второго числа

  // Обнуляем результат перед выполнением операции сложения
  for (int i = 0; i < 4; i += 1) {
    result->bits[i] = 0;
  }

  // Проверяем знаки чисел
  if (sign_1 == sign_2) {
    // Выравниваем масштабы чисел
    alignmentScale(&value_1, &value_2);

    // Выполняем операцию сложения битов
    if (addBit(value_1, value_2, result)) {
      // Проверяем специальные случаи
      if ((!s21_get_exp(value_1) || !s21_get_exp(value_2)) && !sign_1) {
        // Если масштабы равны нулю и оба числа положительные
        operation_result = 1;
      } else if ((!s21_get_exp(value_1) || !s21_get_exp(value_2)) && sign_1) {
        // Если масштабы равны нулю и одно из чисел отрицательное
        operation_result = 2;
      } else if (s21_get_exp(value_1) > 0 && s21_get_exp(value_2) > 0) {
        // Уменьшаем масштабы чисел на единицу и рекурсивно вызываем функцию
        // сложения
        s21_decimal scaled_value_1 = *decreaseScale(&value_1, 1);
        s21_decimal scaled_value_2 = *decreaseScale(&value_2, 1);
        operation_result = s21_add(scaled_value_1, scaled_value_2, result);
      }
    } else {
      // Устанавливаем знак и масштаб результата
      s21_set_exp(s21_set_sign(result, sign_1), s21_get_exp(value_1));
    }
  }

  return operation_result;
}
