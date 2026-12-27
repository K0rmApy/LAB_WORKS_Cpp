#ifndef BITARRAY_H
#define BITARRAY_H

#include <cstddef>
#include <cstdint>
#include <string>

class BitArray
{
public:
  /// Creates an empty array without allocating memory.
  BitArray();

  /// Releases the memory.
  ~BitArray();

  /// Creates num_bits bits; the lowest ones are taken from value, the rest are 0.
  /// Throws std::invalid_argument if num_bits < 0.
  explicit BitArray(int num_bits, unsigned long value = 0);

  /// Creates a deep copy of b.
  BitArray(const BitArray& b);

  /// Exchanges the contents of two arrays.
  void swap(BitArray& b);

  /// Replaces the contents with a copy of b.
  BitArray& operator=(const BitArray& b);

  /// Changes the size; new bits are set to value.
  /// Throws std::invalid_argument if num_bits < 0.
  void resize(int num_bits, bool value = false);

  /// Removes all bits and releases the memory.
  void clear();

  /// Appends a bit, reallocating memory if needed.
  /// Throws std::length_error if size() is already INT_MAX.
  void push_back(bool bit);

  /// Bitwise AND, OR, XOR in place.
  /// Throw std::invalid_argument if the sizes differ.
  BitArray& operator&=(const BitArray& b);
  BitArray& operator|=(const BitArray& b);
  BitArray& operator^=(const BitArray& b);

  /// Shifts towards higher (<<) or lower (>>) indices, filling with zeros.
  /// The size does not change. Throw std::invalid_argument if n < 0.
  BitArray& operator<<=(int n);
  BitArray& operator>>=(int n);
  BitArray operator<<(int n) const;
  BitArray operator>>(int n) const;

  /// Sets bit n to val. Throws std::out_of_range for a bad index.
  BitArray& set(int n, bool val = true);

  /// Sets all bits to 1.
  BitArray& set();

  /// Sets bit n to 0. Throws std::out_of_range for a bad index.
  BitArray& reset(int n);

  /// Sets all bits to 0.
  BitArray& reset();

  /// Returns true if at least one bit is 1.
  bool any() const;

  /// Returns true if all bits are 0.
  bool none() const;

  /// Returns an inverted copy.
  BitArray operator~() const;

  /// Returns the number of bits equal to 1.
  int count() const;

  /// Returns bit i. Throws std::out_of_range for a bad index.
  bool operator[](int i) const;

  /// Returns the number of bits.
  int size() const;

  /// Returns true if size() == 0.
  bool empty() const;

  /// Returns a string of '0' and '1', the highest index first.
  std::string to_string() const;

private:
  std::uint64_t* data_;
  int size_;
  std::size_t capacity_;
};

/// Returns true if the sizes and all bits are equal.
bool operator==(const BitArray& a, const BitArray& b);

/// Returns true if the arrays differ.
bool operator!=(const BitArray& a, const BitArray& b);

/// Bitwise AND, OR, XOR returning a new array.
/// Throw std::invalid_argument if the sizes differ.
BitArray operator&(const BitArray& b1, const BitArray& b2);
BitArray operator|(const BitArray& b1, const BitArray& b2);
BitArray operator^(const BitArray& b1, const BitArray& b2);

#endif
