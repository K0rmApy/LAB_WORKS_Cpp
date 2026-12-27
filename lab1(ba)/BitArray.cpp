#include "BitArray.h"
#include <algorithm>
#include <climits>
#include <stdexcept>

namespace {
typedef std::uint64_t Word;
const int kWordBits = 64;

std::size_t words_for(int bits)
{
  return (static_cast<std::size_t>(bits) + kWordBits - 1) / kWordBits;
}

bool get_bit(const Word* data, int i)
{
  return (data[i / kWordBits] >> (i % kWordBits)) & 1u;
}

void set_bit(Word* data, int i, bool val)
{
  const Word mask = Word(1) << (i % kWordBits);
  if (val)
    data[i / kWordBits] |= mask;
  else
    data[i / kWordBits] &= ~mask;
}

void trim(Word* data, int size)
{
  const int tail = size % kWordBits;
  if (tail != 0)
    data[words_for(size) - 1] &= (Word(1) << tail) - 1;
}

void grow(Word*& data, std::size_t& capacity, int size, std::size_t new_capacity)
{
  Word* fresh = new Word[new_capacity]();
  const std::size_t used = words_for(size);
  for (std::size_t i = 0; i < used; ++i)
    fresh[i] = data[i];
  delete[] data;
  data = fresh;
  capacity = new_capacity;
}

}

BitArray::BitArray() : data_(nullptr), size_(0), capacity_(0)
{
}

BitArray::~BitArray()
{
  delete[] data_;
}

BitArray::BitArray(int num_bits, unsigned long value)
    : data_(nullptr), size_(0), capacity_(0)
{
  if (num_bits < 0)
    throw std::invalid_argument("BitArray: negative number of bits");
  const std::size_t words = words_for(num_bits);
  if (words > 0) {
    data_ = new Word[words]();
    capacity_ = words;
    size_ = num_bits;
    data_[0] = static_cast<Word>(value);
    trim(data_, size_);
  }
}

BitArray::BitArray(const BitArray& b)
    : data_(nullptr), size_(0), capacity_(0)
{
  const std::size_t words = words_for(b.size_);
  if (words > 0) {
    data_ = new Word[words];
    capacity_ = words;
    size_ = b.size_;
    std::copy(b.data_, b.data_ + words, data_);
  }
}

void BitArray::swap(BitArray& b)
{
  std::swap(data_, b.data_);
  std::swap(size_, b.size_);
  std::swap(capacity_, b.capacity_);
}

BitArray& BitArray::operator=(const BitArray& b)
{
  if (this != &b) {
    BitArray tmp(b);
    swap(tmp);
  }
  return *this;
}

void BitArray::resize(int num_bits, bool value)
{
  if (num_bits < 0)
    throw std::invalid_argument("BitArray: negative number of bits");
  if (num_bits == size_)
    return;

  const std::size_t needed = words_for(num_bits);
  if (needed > capacity_)
    grow(data_, capacity_, size_, needed);

  if (num_bits < size_) {
    size_ = num_bits;
    for (std::size_t i = words_for(size_); i < capacity_; ++i)
      data_[i] = 0;
    trim(data_, size_);
  } else {
    const int old_size = size_;
    size_ = num_bits;
    if (value) {
      for (int i = old_size; i < num_bits; ++i)
        set_bit(data_, i, true);
    }
  }
}

void BitArray::clear()
{
  delete[] data_;
  data_ = nullptr;
  size_ = 0;
  capacity_ = 0;
}

void BitArray::push_back(bool bit)
{
  if (size_ == INT_MAX)
    throw std::length_error("BitArray: maximum size reached");
  const std::size_t needed = words_for(size_ + 1);
  if (needed > capacity_)
    grow(data_, capacity_, size_, std::max<std::size_t>(needed, capacity_ * 2));
  ++size_;
  set_bit(data_, size_ - 1, bit);
}

BitArray& BitArray::operator&=(const BitArray& b)
{
  if (size_ != b.size_)
    throw std::invalid_argument("BitArray: operands have different sizes");
  const std::size_t words = words_for(size_);
  for (std::size_t i = 0; i < words; ++i)
    data_[i] &= b.data_[i];
  return *this;
}

BitArray& BitArray::operator|=(const BitArray& b)
{
  if (size_ != b.size_)
    throw std::invalid_argument("BitArray: operands have different sizes");
  const std::size_t words = words_for(size_);
  for (std::size_t i = 0; i < words; ++i)
    data_[i] |= b.data_[i];
  return *this;
}

BitArray& BitArray::operator^=(const BitArray& b)
{
  if (size_ != b.size_)
    throw std::invalid_argument("BitArray: operands have different sizes");
  const std::size_t words = words_for(size_);
  for (std::size_t i = 0; i < words; ++i)
    data_[i] ^= b.data_[i];
  return *this;
}

BitArray& BitArray::operator<<=(int n)
{
  if (n < 0)
    throw std::invalid_argument("BitArray: negative shift");
  if (n == 0)
    return *this;
  if (n >= size_)
    return reset();

  const std::size_t words = words_for(size_);
  const std::size_t ws = static_cast<std::size_t>(n) / kWordBits;
  const int bs = n % kWordBits;
  for (std::size_t i = words; i-- > 0;) {
    Word v = 0;
    if (i >= ws) {
      v = data_[i - ws] << bs;
      if (bs != 0 && i > ws)
        v |= data_[i - ws - 1] >> (kWordBits - bs);
    }
    data_[i] = v;
  }
  trim(data_, size_);
  return *this;
}

BitArray& BitArray::operator>>=(int n)
{
  if (n < 0)
    throw std::invalid_argument("BitArray: negative shift");
  if (n == 0)
    return *this;
  if (n >= size_)
    return reset();

  const std::size_t words = words_for(size_);
  const std::size_t ws = static_cast<std::size_t>(n) / kWordBits;
  const int bs = n % kWordBits;
  for (std::size_t i = 0; i < words; ++i) {
    Word v = 0;
    const std::size_t src = i + ws;
    if (src < words) {
      v = data_[src] >> bs;
      if (bs != 0 && src + 1 < words)
        v |= data_[src + 1] << (kWordBits - bs);
    }
    data_[i] = v;
  }
  return *this;
}

BitArray BitArray::operator<<(int n) const
{
  BitArray result(*this);
  result <<= n;
  return result;
}

BitArray BitArray::operator>>(int n) const
{
  BitArray result(*this);
  result >>= n;
  return result;
}

BitArray& BitArray::set(int n, bool val)
{
  if (n < 0 || n >= size_)
    throw std::out_of_range("BitArray: bit index out of range");
  set_bit(data_, n, val);
  return *this;
}

BitArray& BitArray::set()
{
  const std::size_t words = words_for(size_);
  for (std::size_t i = 0; i < words; ++i)
    data_[i] = ~Word(0);
  trim(data_, size_);
  return *this;
}

BitArray& BitArray::reset(int n)
{
  if (n < 0 || n >= size_)
    throw std::out_of_range("BitArray: bit index out of range");
  set_bit(data_, n, false);
  return *this;
}

BitArray& BitArray::reset()
{
  const std::size_t words = words_for(size_);
  for (std::size_t i = 0; i < words; ++i)
    data_[i] = 0;
  return *this;
}

bool BitArray::any() const
{
  const std::size_t words = words_for(size_);
  for (std::size_t i = 0; i < words; ++i) {
    if (data_[i] != 0)
      return true;
  }
  return false;
}

bool BitArray::none() const
{
  return !any();
}

BitArray BitArray::operator~() const
{
  BitArray result(*this);
  const std::size_t words = words_for(size_);
  for (std::size_t i = 0; i < words; ++i)
    result.data_[i] = ~result.data_[i];
  trim(result.data_, result.size_);
  return result;
}

int BitArray::count() const
{
  int total = 0;
  const std::size_t words = words_for(size_);
  for (std::size_t i = 0; i < words; ++i) {
    Word w = data_[i];
    while (w != 0) {
      w &= w - 1;
      ++total;
    }
  }
  return total;
}

bool BitArray::operator[](int i) const
{
  if (i < 0 || i >= size_)
    throw std::out_of_range("BitArray: bit index out of range");
  return get_bit(data_, i);
}

int BitArray::size() const
{
  return size_;
}

bool BitArray::empty() const
{
  return size_ == 0;
}

std::string BitArray::to_string() const
{
  std::string s(static_cast<std::size_t>(size_), '0');
  for (int i = 0; i < size_; ++i) {
    if (get_bit(data_, i))
      s[static_cast<std::size_t>(size_ - 1 - i)] = '1';
  }
  return s;
}

bool operator==(const BitArray& a, const BitArray& b)
{
  if (a.size() != b.size())
    return false;
  for (int i = 0; i < a.size(); ++i) {
    if (a[i] != b[i])
      return false;
  }
  return true;
}

bool operator!=(const BitArray& a, const BitArray& b)
{
  return !(a == b);
}

BitArray operator&(const BitArray& b1, const BitArray& b2)
{
  BitArray result(b1);
  result &= b2;
  return result;
}

BitArray operator|(const BitArray& b1, const BitArray& b2)
{
  BitArray result(b1);
  result |= b2;
  return result;
}

BitArray operator^(const BitArray& b1, const BitArray& b2)
{
  BitArray result(b1);
  result ^= b2;
  return result;
}
