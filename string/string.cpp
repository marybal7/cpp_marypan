#include "string.hpp"

String& String::operator=(const String& other) {
  if (capacity_ < other.capacity_) {
    delete[] string_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    string_ = new char[capacity_ + 1];
  }

  size_ = other.size_;
  for (size_t i = 0; i < size_; ++i) {
    string_[i] = other[i];
  }
  return *this;
}

void String::Clear() {
  size_ = 0;
  capacity_ = 1;
  delete[] string_;
  string_ = nullptr;
}

void String::PushBack(char character) {
  if (size_ < capacity_ - 1) {
    string_[size_] = character;
    string_[size_ + 1] = '\0';
  } else {
    Realloc(capacity_ * 2);
    string_[size_] = character;
    string_[size_ + 1] = '\0';
  }
  size_ += 1;
}

void String::PopBack() {
  if (size_ != 0) {
    string_[size_ - 1] = '\0';
    size_ -= 1;
  }
}

void String::Realloc(size_t new_capacity) {
  capacity_ = new_capacity;
  char* new_array = new char[capacity_ + 1];
  for (int i = 0; i < static_cast<int>(size_); ++i) {
    new_array[i] = string_[i];
  }
  delete[] string_;
  string_ = new char[capacity_ + 1];
  memcpy(string_, new_array, sizeof(char) * size_);
  delete[] new_array;
}

void String::Resize(size_t new_size) {
  if (string_ != nullptr && new_size < capacity_) {
    string_[new_size] = '\0';
  } else {
    Realloc(new_size * 2);
    string_[new_size] = '\0';
  }
  size_ = new_size;
}

void String::Resize(size_t new_size, char character) {
  if (new_size < capacity_) {
    string_[new_size] = '\0';
  } else {
    size_t old_size = size_;
    Realloc(new_size * 2);
    for (size_t i = old_size; i < new_size; ++i) {
      string_[i] = character;
    }
    string_[new_size] = '\0';
  }
  size_ = new_size;
}

void String::Reserve(size_t new_cap) {
  size_t cap = std::max(new_cap, capacity_);
  Realloc(cap);
}

void String::ShrinkToFit() {
  capacity_ = size_;
  Realloc(capacity_);
}

void String::Swap(String& other) {
  std::swap(string_, other.string_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}

char& String::Front() { return string_[0]; }

const char& String::Front() const { return string_[0]; }

char& String::Back() { return string_[size_ - 1]; }

const char& String::Back() const { return string_[size_ - 1]; }

bool String::Empty() const { return size_ == 0; }

const char* String::Data() const { return string_; }

char* String::Data() { return string_; }

String& String::operator+=(const String& first_string) {
  size_t old_size = size_;
  size_t new_size = size_ + first_string.Size();
  Resize(new_size);
  for (size_t i = old_size; i < new_size; ++i) {
    string_[i] = first_string[i - old_size];
  }
  string_[new_size] = '\0';
  return *this;
}

String& String::operator*=(int num) {
  size_t old_size = size_;
  size_t new_size = size_ * num;
  Resize(new_size);
  for (int i = 0; i < static_cast<int>(new_size); i += old_size) {
    for (int j = 0; j < static_cast<int>(old_size); ++j) {
      string_[i + j] = string_[j];
    }
  }
  return *this;
}

std::vector<String> String::Split(const String& delim) {
  const size_t kSizeDelim = delim.Size();
  std::vector<String> splitted_string;
  std::vector<int> indexes;
  for (size_t i = 0; i < size_; ++i) {
    bool flag = true;
    for (size_t j = 0; j < kSizeDelim; ++j) {
      if (string_[i + j] != delim[j]) {
        flag = false;
      }
    }
    if (flag) {
      indexes.push_back(i);
    }
  }
  int start = 0;
  String cur_string;
  for (int i : indexes) {
    for (int j = start; j < i; ++j) {
      cur_string.PushBack(string_[j]);
    }
    start = i + kSizeDelim;
    splitted_string.push_back(cur_string);
    cur_string.Clear();
  }
  for (size_t i = start; i < size_; ++i) {
    cur_string.PushBack(string_[i]);
  }
  splitted_string.push_back(cur_string);
  return splitted_string;
}

String String::Join(const std::vector<String>& strings) {
  if (strings.empty()) {
    return {};
  }
  String new_string;
  for (const String& i : strings) {
    new_string += i;
    for (size_t j = 0; j < size_; ++j) {
      new_string.PushBack(string_[j]);
    }
  }
  for (size_t j = 0; j < size_; ++j) {
    new_string.PopBack();
  }
  return new_string;
}

std::ostream& operator<<(std::ostream& os, const String& other) {
  size_t size = other.Size();
  for (size_t i = 0; i < size; ++i) {
    os << other[i];
  }
  return os;
}

std::istream& operator>>(std::istream& is, String& other) {
  other.Clear();
  auto symbol = '\0';
  while (true) {
    symbol = is.get();
    if (std::isspace(symbol) == 0) {
      break;
    }
  }
  while (std::isspace(symbol) == 0 && symbol != '\377') {
    other.PushBack(symbol);
    symbol = is.get();
  }
  return is;
}

String operator+(const String& first_string, const String& second_string) {
  String new_string = first_string;
  new_string += second_string;
  return new_string;
}

String operator*(const String& str, int num) {
  String new_string;
  new_string = str;
  new_string *= num;
  return new_string;
}

bool operator<(const String& first_string, const String& second_string) {
  size_t first_size = first_string.Size();
  size_t second_size = second_string.Size();
  if (first_size < second_size) {
    return true;
  }
  if (first_size > second_size) {
    return false;
  }
  bool flag;
  flag = true;
  for (size_t i = 0; i < first_size; ++i) {
    if (first_string[i] > second_string[i]) {
      flag = false;
      break;
    }
  }
  return flag;
}

bool operator>(const String& first_string, const String& second_string) {
  return second_string < first_string;
}

bool operator==(const String& first_string, const String& second_string) {
  size_t first_size = first_string.Size();
  size_t second_size = second_string.Size();
  if (first_size == second_size) {
    bool flag = true;
    for (size_t i = 0; i < first_size; ++i) {
      if (first_string[i] != second_string[i]) {
        flag = false;
        break;
      }
    }
    return flag;
  }
  return false;
}

bool operator<=(const String& first_string, const String& second_string) {
  return !(first_string > second_string);
}

bool operator>=(const String& first_string, const String& second_string) {
  return !(first_string < second_string);
}

bool operator!=(const String& first_string, const String& second_string) {
  return !(first_string == second_string);
}
