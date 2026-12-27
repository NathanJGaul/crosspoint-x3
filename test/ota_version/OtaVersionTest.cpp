#include <OtaVersion.h>
#include <gtest/gtest.h>

TEST(OtaVersion, NumericCorePrecedence) {
  EXPECT_TRUE(ota_version::isNewerThan("2.1.1", "2.1.0"));
  EXPECT_TRUE(ota_version::isNewerThan("2.2.0", "2.1.0"));
  EXPECT_TRUE(ota_version::isNewerThan("3.0.0", "2.1.0"));
  EXPECT_TRUE(ota_version::isNewerThan("2.10.0", "2.9.9"));

  EXPECT_FALSE(ota_version::isNewerThan("2.1.0", "2.1.0"));
  EXPECT_FALSE(ota_version::isNewerThan("2.1.0", "2.1.1"));
  EXPECT_FALSE(ota_version::isNewerThan("2.1.9", "2.2.0"));
  EXPECT_FALSE(ota_version::isNewerThan("2.9.9", "3.0.0"));
}

TEST(OtaVersion, PrereleasePrecedence) {
  EXPECT_TRUE(ota_version::isNewerThan("2.1.0", "2.1.0-dev"));
  EXPECT_TRUE(ota_version::isNewerThan("2.1.0", "2.1.0-dev-develop-abc1234"));
  EXPECT_TRUE(ota_version::isNewerThan("2.1.0", "2.1.0-rc+abc1234"));
  EXPECT_TRUE(ota_version::isNewerThan("2.1.0", "2.1.0-rc+"));
  EXPECT_TRUE(ota_version::isNewerThan("2.1.0+build1", "2.1.0-beta"));

  EXPECT_FALSE(ota_version::isNewerThan("2.1.0-rc+abc1234", "2.1.0"));
  EXPECT_FALSE(ota_version::isNewerThan("2.1.0-dev", "2.1.0"));
  EXPECT_FALSE(ota_version::isNewerThan("2.1.0-rc+abc1234", "2.1.0-dev"));
}

TEST(OtaVersion, BuildMetadataDoesNotAffectPrecedence) {
  EXPECT_FALSE(ota_version::isNewerThan("2.1.0", "2.1.0+slim"));
  EXPECT_FALSE(ota_version::isNewerThan("2.1.0+slim", "2.1.0"));
  EXPECT_FALSE(ota_version::isNewerThan("2.1.0", "2.1.0+slim-c3"));
  EXPECT_TRUE(ota_version::isNewerThan("2.1.1", "2.1.0+slim"));
  EXPECT_FALSE(ota_version::isNewerThan("2.1.0", "2.1.1+slim"));
}

// Fork releases are versioned <upstream>+x3.<n>; the counter orders them on an equal core.
TEST(OtaVersion, ForkCounterOrdersReleasesOnEqualCore) {
  EXPECT_TRUE(ota_version::isNewerThan("2.1.0+x3.2", "2.1.0+x3.1"));
  EXPECT_TRUE(ota_version::isNewerThan("2.1.0+x3.10", "2.1.0+x3.9"));
  EXPECT_TRUE(ota_version::isNewerThan("2.1.0+x3.1", "2.1.0"));

  EXPECT_FALSE(ota_version::isNewerThan("2.1.0+x3.1", "2.1.0+x3.1"));
  EXPECT_FALSE(ota_version::isNewerThan("2.1.0+x3.1", "2.1.0+x3.2"));
  EXPECT_FALSE(ota_version::isNewerThan("2.1.0", "2.1.0+x3.1"));
}

TEST(OtaVersion, ForkCounterNeverOutranksCoreOrStability) {
  EXPECT_TRUE(ota_version::isNewerThan("2.2.0+x3.1", "2.1.0+x3.7"));
  EXPECT_FALSE(ota_version::isNewerThan("2.1.0+x3.9", "2.2.0+x3.1"));
  EXPECT_TRUE(ota_version::isNewerThan("2.1.0+x3.1", "2.1.0-dev-develop-abc1234"));
  EXPECT_FALSE(ota_version::isNewerThan("2.1.0-rc+abc1234", "2.1.0+x3.1"));
  EXPECT_FALSE(ota_version::isNewerThan("2.1.0+x3.0", "2.1.0"));
  EXPECT_FALSE(ota_version::isNewerThan("2.1.0+x3.", "2.1.0"));
}
