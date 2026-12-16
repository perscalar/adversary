#include <unity.h>
#include "modules/storage/ui_preferences.h"

using namespace adversary::storage;

void setUp() {}
void tearDown() {}

void test_percentages_survive_reload() {
    JsonDocument doc;
    for (int percent = 0; percent <= 100; ++percent) {
        doc["value"] = percent;
        TEST_ASSERT_EQUAL_UINT8(percent, readAlertsVolume(doc["value"]));
        TEST_ASSERT_EQUAL_UINT8(percent < 10 ? 100 : percent, readBrightness(doc["value"]));
    }
}

void test_invalid_values_use_defaults_before_narrowing() {
    JsonDocument doc;
    for (int value : {-1, 101, 255, 256, 300}) {
        doc["value"] = value;
        TEST_ASSERT_EQUAL_UINT8(100, readBrightness(doc["value"]));
        TEST_ASSERT_EQUAL_UINT8(70, readAlertsVolume(doc["value"]));
    }
}

void test_missing_and_malformed_values_use_defaults() {
    JsonDocument doc;
    TEST_ASSERT_FALSE(deserializeJson(doc, R"({"text":"30","flag":true,"fraction":45.7})"));
    for (const char* key : {"missing", "text", "flag", "fraction"}) {
        TEST_ASSERT_EQUAL_UINT8(100, readBrightness(doc[key]));
        TEST_ASSERT_EQUAL_UINT8(70, readAlertsVolume(doc[key]));
    }
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_percentages_survive_reload);
    RUN_TEST(test_invalid_values_use_defaults_before_narrowing);
    RUN_TEST(test_missing_and_malformed_values_use_defaults);
    return UNITY_END();
}
