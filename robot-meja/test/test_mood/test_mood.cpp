#include <unity.h>
#include "mood.h"

void setUp() {}
void tearDown() {}

void test_stopwatch() {
  TEST_ASSERT_EQUAL(NORMAL, moodAt(4999, 0, 0));
  TEST_ASSERT_EQUAL(SAYU, moodAt(5000, 0, 0));
  TEST_ASSERT_EQUAL(TIDUR, moodAt(10000, 0, 0));
  TEST_ASSERT_EQUAL(NORMAL, moodAt(20000, 19000, 0));  // baru disentuh: melek
}

void test_marah_menang() {
  TEST_ASSERT_EQUAL(MARAH, moodAt(1000, 0, 2000));
  TEST_ASSERT_EQUAL(NORMAL, moodAt(2000, 0, 2000));
  TEST_ASSERT_EQUAL(MARAH, moodAt(0xFFFFFF00u, 0xFFFFFF00u, 0x100u));  // lewat overflow millis()
}

void test_guncang() {
  TEST_ASSERT_FALSE(diguncang(0, 0, 1));      // diam di meja
  TEST_ASSERT_FALSE(diguncang(0.7f, 0, 0.7f));  // dimiringin
  TEST_ASSERT_TRUE(diguncang(1.5f, 0.5f, 1));  // dihentak
  TEST_ASSERT_TRUE(diguncang(0, 0, 0.1f));     // jatuh bebas
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_stopwatch);
  RUN_TEST(test_marah_menang);
  RUN_TEST(test_guncang);
  return UNITY_END();
}
