#include <gtest/gtest.h>

#include <climits>
#include <stdexcept>

#include "BitArray.h"

TEST(BitArray, CreateCopyCompare)
{
  BitArray empty;
  BitArray a(8, 12);
  BitArray b(a);
  EXPECT_TRUE(empty.empty());
  EXPECT_TRUE(BitArray(empty) == BitArray(0));
  EXPECT_EQ(a.to_string(), "00001100");
  EXPECT_TRUE(a == b);
  EXPECT_TRUE(a != empty);
  b.set(0);
  EXPECT_TRUE(a != b);

  a.swap(b);
  EXPECT_TRUE(a[0]);
  b = a;
  BitArray& same = b;
  b = same;
  EXPECT_TRUE(a == b);
  EXPECT_THROW(BitArray(-1), std::invalid_argument);
}

TEST(BitArray, ChangeSize)
{
  BitArray a;
  for (int i = 0; i < 100; ++i)
    a.push_back(true);
  a.resize(100);
  a.resize(130, true);
  EXPECT_EQ(a.count(), 130);
  a.resize(2);
  a.resize(5);
  EXPECT_EQ(a.to_string(), "00011");
  EXPECT_EQ(a.size(), 5);
  EXPECT_THROW(a.resize(-1), std::invalid_argument);

  a.resize(INT_MAX);
  EXPECT_THROW(a.push_back(true), std::length_error);
  a.clear();
  EXPECT_TRUE(a.empty());
}

TEST(BitArray, SetReset)
{
  BitArray a(70);
  EXPECT_TRUE(a.none());
  a.set(69);
  EXPECT_TRUE(a.any());
  a.reset(69);
  EXPECT_FALSE(a.any());
  EXPECT_EQ(a.set().count(), 70);
  EXPECT_TRUE(a.reset().none());
  EXPECT_THROW(a.set(70), std::out_of_range);
  EXPECT_THROW(a.reset(-1), std::out_of_range);
  EXPECT_THROW(a[70], std::out_of_range);
}

TEST(BitArray, BitwiseOperators)
{
  BitArray a(4, 12);
  BitArray b(4, 10);
  EXPECT_EQ((a & b).to_string(), "1000");
  EXPECT_EQ((a | b).to_string(), "1110");
  EXPECT_EQ((a ^ b).to_string(), "0110");
  EXPECT_EQ((~a).to_string(), "0011");

  BitArray c(5);
  EXPECT_THROW(a &= c, std::invalid_argument);
  EXPECT_THROW(a |= c, std::invalid_argument);
  EXPECT_THROW(a ^= c, std::invalid_argument);
}

TEST(BitArray, Shifts)
{
  BitArray a(200, 1);
  EXPECT_TRUE((a << 0) == a);
  EXPECT_TRUE((a >> 0) == a);
  EXPECT_TRUE((a << 200).none());
  EXPECT_TRUE((a >> 200).none());
  a <<= 130;
  EXPECT_TRUE(a[130]);
  a >>= 67;
  EXPECT_TRUE(a[63]);
  EXPECT_EQ(a.count(), 1);
  EXPECT_THROW(a <<= -1, std::invalid_argument);
  EXPECT_THROW(a >>= -1, std::invalid_argument);
}
