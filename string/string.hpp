#include <cstddef>
#include <cstring>
#include <iostream>
#include <vector>

class String {
 public:
  String() = default;

  String(const size_t kSize, char character) { Resize(kSize, character); }

  String(const char* string) {
    int len = static_cast<int>(strlen(string));
    Resize(len);
    for (size_t i = 0; i < size_; ++i) {
      string_[i] = string[i];
    }
    string_[size_] = '\0';
  }

  String(const String& string) : size_{string.size_}, capacity_{string.size_} {
    if (string.string_ == nullptr) {
      string_ = nullptr;
    } else {
      string_ = new char[capacity_ + 1];
      memcpy(string_, string.string_, sizeof(char) * size_);
    }
  }

  String& operator=(const String& other);

  ~String() { delete[] string_; }

  void Clear();

  void PushBack(char character);

  void PopBack();

  void Realloc(size_t new_capacity);

  void Resize(size_t new_size);

  void Resize(size_t new_size, char character);

  void Reserve(size_t new_cap);

  void ShrinkToFit();

  void Swap(String& other);

  char& operator[](int index) { return string_[index]; }

  const char& operator[](int index) const { return string_[index]; }

  char& Front();

  const char& Front() const;

  char& Back();

  const char& Back() const;

  bool Empty() const;

  size_t Size() const { return size_; }

  size_t Capacity() const { return capacity_; };

  const char* Data() const;

  char* Data();

  String& operator+=(const String& first_string);

  String& operator*=(int num);

  std::vector<String> Split(const String& delim = " ");

  String Join(const std::vector<String>& strings);

 private:
  size_t capacity_ = 1;
  size_t size_ = 0;
  char* string_ = nullptr;
};

std::ostream& operator<<(std::ostream& os, const String& other);

std::istream& operator>>(std::istream& is, String& other);

String operator+(const String& first_string, const String& second_string);

String operator*(const String& str, int num);

bool operator<(const String& first_string, const String& second_string);

bool operator>(const String& first_string, const String& second_string);

bool operator==(const String& first_string, const String& second_string);

bool operator<=(const String& first_string, const String& second_string);

bool operator>=(const String& first_string, const String& second_string);

bool operator!=(const String& first_string, const String& second_string);
