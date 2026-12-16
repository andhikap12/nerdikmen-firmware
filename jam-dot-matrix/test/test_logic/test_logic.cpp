#include <string.h>
#include <unity.h>
#include "jam.h"

void setUp() {}
void tearDown() {}

void test_kecerahan() {
  TEST_ASSERT_EQUAL(15, kecerahan(0));     // terang benderang
  TEST_ASSERT_EQUAL(0, kecerahan(4095));   // gelap gulita
  TEST_ASSERT_EQUAL(8, kecerahan(1800));
  TEST_ASSERT_EQUAL(15, kecerahan(-5));    // di luar rentang tetap aman
  TEST_ASSERT_EQUAL(0, kecerahan(9999));
}

void test_format() {
  char b[6];
  formatJam(b, 7, 5, 0);
  TEST_ASSERT_EQUAL_STRING("07:05", b);
  formatJam(b, 23, 59, 1);
  TEST_ASSERT_EQUAL_STRING("23 59", b);
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_kecerahan);
  RUN_TEST(test_format);
  return UNITY_END();
}
