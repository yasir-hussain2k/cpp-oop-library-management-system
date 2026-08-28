#include "persistence/CsvSerializer.hpp"
#include "gtest/gtest.h"

using lms::persistence::CsvSerializer;

TEST(CsvSerializerTest, RoundTripSimple) {
  std::vector<std::string> fields = {"a", "b", "c"};
  const std::string encoded = CsvSerializer::encodeRecord(fields);
  const auto decoded = CsvSerializer::decodeRecord(
      encoded.substr(0, encoded.size() - 1));
  EXPECT_EQ(decoded, fields);
}

TEST(CsvSerializerTest, EscapesSpecials) {
  const std::string tricky = "He said \"hi\", then left\n";
  const std::string encoded = CsvSerializer::encodeField(tricky);
  EXPECT_EQ(CsvSerializer::decodeField(encoded), tricky);
}

TEST(CsvSerializerTest, SplitsMultiLineRecords) {
  const std::string text =
      std::string("a,b,\"c\nd\"\n") + "x,y,z\n";
  auto records = CsvSerializer::splitRecords(text);
  EXPECT_EQ(records.size(), 2u);
  auto first = CsvSerializer::decodeRecord(records[0]);
  EXPECT_EQ(first.size(), 3u);
  EXPECT_EQ(first[2], "c\nd");
}