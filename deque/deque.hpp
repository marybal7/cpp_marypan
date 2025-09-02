#include <cstring>
#include <stdexcept>

template <typename T>
class Deque {
 public:
  template <bool IsConst>
  class BaseIterator;

  using iterator = BaseIterator<false>;
  using const_iterator = BaseIterator<true>;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

  iterator begin() const { return start_; }

  iterator end() const {
    if (size_ == 0) {
      return ending_;
    }
    return ending_ + 1;
  }

  const_iterator cbegin() const { return const_iterator(begin()); }

  const_iterator cend() const { return const_iterator(end()); }

  reverse_iterator rbegin() { return reverse_iterator(end()); }

  reverse_iterator rend() { return reverse_iterator(begin()); }

  const_reverse_iterator crbegin() const {
    return const_reverse_iterator(end());
  }

  const_reverse_iterator crend() const {
    return const_reverse_iterator(begin());
  }

  Deque() = default;

  Deque(const Deque& some_deque);

  Deque(size_t count, const T& value = T());

  ~Deque();

  Deque& operator=(const Deque& other_deque) {
    Deque copy(other_deque);
    swap(copy);
    return *this;
  }

  void swap(Deque& other_deque);

  size_t size() const { return size_of_deque_; }

  bool empty() { return size_of_deque_ == 0; }

  T& operator[](size_t ind);

  const T& operator[](size_t ind) const;

  T& at(size_t ind);

  const T& at(size_t ind) const;

  void realloc();

  void pop_back() {
    (arr_[iterator(ending_).get_index()] + iterator(ending_).get_jndex())->~T();
    ending_ -= 1;
    size_of_deque_ -= 1;
  }

  void pop_front() {
    (arr_[start_.get_index()] + start_.get_jndex())->~T();
    start_ += 1;
    size_of_deque_ -= 1;
  }

  void push_back(const T& value);

  void push_front(const T& value);

  void insert(iterator iter, const T& elem);

  void erase(iterator iter);

 private:
  static const size_t kSizeOfBucket = 5;
  size_t size_ = 0;
  size_t size_of_deque_ = 0;
  T** arr_ = nullptr;
  iterator start_ = iterator(arr_, 0, 0);
  iterator ending_ = iterator(arr_, 0, 0);
};

template <typename T>
template <bool IsConst>
class Deque<T>::BaseIterator {
 public:
  using iterator_category = std::random_access_iterator_tag;
  using difference_type = std::ptrdiff_t;
  using cond_type = std::conditional_t<IsConst, const T, T>;
  using value_type = cond_type;
  using pointer = cond_type*;
  using reference = cond_type&;

  BaseIterator(T** begin, size_t index, size_t jndex) {
    index_ = index;
    jndex_ = jndex;
    begin_of_deque_ = begin;
  }

  BaseIterator() = default;

  BaseIterator(const BaseIterator&) = default;

  operator BaseIterator<true>() const {
    return BaseIterator<true>(begin_of_deque_, index_, jndex_);
  }

  BaseIterator& operator=(const BaseIterator& iter) = default;

  reference operator*() const { return *(begin_of_deque_[index_] + jndex_); }

  pointer operator->() const { return begin_of_deque_[index_] + jndex_; }

  BaseIterator& operator+=(int count) {
    size_t num = index_ * kSizeOfBucket + jndex_ + count;
    index_ = num / kSizeOfBucket;
    jndex_ = num % kSizeOfBucket;
    return *this;
  }

  BaseIterator& operator-=(int count) {
    (*this) += (-count);
    return *this;
  }

  BaseIterator operator+(int n) const {
    auto copy = *this;
    copy += n;
    return copy;
  }

  BaseIterator operator-(int n) const {
    BaseIterator copy = *this;
    copy -= n;
    return copy;
  }

  BaseIterator& operator++() {
    (*this) += 1;
    return *this;
  }

  BaseIterator operator++(int) {
    BaseIterator tmp = *this;
    ++(*this);
    return tmp;
  }

  BaseIterator& operator--() {
    (*this) -= 1;
    return *this;
  }

  BaseIterator operator--(int) {
    BaseIterator tmp = *this;
    --(*this);
    return tmp;
  }

  size_t get_index() const { return index_; }

  size_t get_jndex() const { return jndex_; }

  bool operator==(const BaseIterator& iter) const {
    return (index_ == iter.index_ && jndex_ == iter.jndex_);
  }

  bool operator!=(const BaseIterator& iter) const { return !(*this == iter); }

  bool operator<(const BaseIterator& iter) const {
    return static_cast<bool>(index_ * kSizeOfBucket + jndex_ <
                             iter.index_ * kSizeOfBucket + iter.jndex_);
  }

  bool operator>(const BaseIterator& iter) const { return iter < *this; }

  bool operator<=(const BaseIterator& iter) const { return !(*this > iter); }

  bool operator>=(const BaseIterator& iter) const { return !(*this < iter); }

  difference_type operator-(const BaseIterator& iter) {
    size_t first_num = index_ * kSizeOfBucket + jndex_;
    size_t second_num = iter.index_ * kSizeOfBucket + iter.jndex_;
    return first_num - second_num;
  }

 private:
  T** begin_of_deque_ = nullptr;
  size_t index_ = 0;
  size_t jndex_ = 0;
};

template <typename T>
Deque<T>::Deque(const Deque<T>& some_deque)
    : size_(some_deque.size_),
      size_of_deque_(some_deque.size_of_deque_),
      start_(some_deque.start_),
      ending_(some_deque.ending_) {
  if (some_deque.arr_ == nullptr) {
    return;
  }
  arr_ = new T*[size_];
  size_t count = 0;
  try {
    for (; count < size_; ++count) {
      arr_[count] =
          reinterpret_cast<T*>(new std::byte[kSizeOfBucket * sizeof(T)]);
    }
  } catch (...) {
    for (size_t j = 0; j < count; ++j) {
      delete[] reinterpret_cast<std::byte*>(arr_[j]);
    }
  }
  for (iterator i = start_; i < ending_ + 1; ++i) {
    try {
      new (arr_[i.get_index()] + i.get_jndex())
          T(some_deque[i.get_index() * some_deque.size_ + i.get_jndex()]);
    } catch (...) {
      for (iterator iter = start_; iter < i; ++iter) {
        (arr_[iter.get_index()] + iter.get_jndex())->~T();
      }
      for (size_t k = 0; k < size_; ++k) {
        delete[] reinterpret_cast<std::byte*>(arr_[k]);
      }
      delete[] arr_;
      size_ = 0;
      size_of_deque_ = 0;
      throw;
    }
  }
}

template <typename T>
Deque<T>::Deque(size_t count, const T& value) {
  size_ = (count + kSizeOfBucket - 1) / kSizeOfBucket;
  try {
    size_of_deque_ = count;
    arr_ = new T*[size_];
    for (size_t i = 0; i < size_ - 1; ++i) {
      try {
        arr_[i] =
            reinterpret_cast<T*>(new std::byte[kSizeOfBucket * sizeof(T)]);
        for (size_t j = 0; j < kSizeOfBucket; ++j) {
          try {
            new (arr_[i] + j) T(value);
          } catch (...) {
            (arr_[i] + j)->~T();
            throw;
          }
        }
      } catch (...) {
        delete[] reinterpret_cast<std::byte*>(arr_[i]);
        throw;
      }
    }
    try {
      arr_[size_ - 1] =
          reinterpret_cast<T*>(new std::byte[kSizeOfBucket * sizeof(T)]);
      for (size_t j = 0; j < count - (size_ - 1) * kSizeOfBucket; ++j) {
        try {
          new (arr_[size_ - 1] + j) T(value);
        } catch (...) {
          (arr_[size_ - 1] + j)->~T();
          throw;
        }
      }
    } catch (...) {
      delete[] reinterpret_cast<std::byte*>(arr_[size_ - 1]);
    }
    start_ = iterator(arr_, 0, 0);
    if (count % kSizeOfBucket == 0) {
      ending_ = iterator(arr_, size_ - 1, kSizeOfBucket - 1);
    } else {
      ending_ = iterator(arr_, size_ - 1, count % kSizeOfBucket - 1);
    }
  } catch (...) {
    delete[] arr_;
    size_ = 0;
    size_of_deque_ = 0;
    throw;
  }
}

template <typename T>
Deque<T>::~Deque() {
  for (size_t i = 0; i < size_; ++i) {
    if (arr_[i] != nullptr) {
      if (i == start_.get_index()) {
        for (size_t j = start_.get_jndex(); j < kSizeOfBucket; ++j) {
          (arr_[i] + j)->~T();
        }
        delete[] reinterpret_cast<std::byte*>(arr_[i]);
        continue;
      }
      if (i == ending_.get_index()) {
        for (size_t j = 0; j < ending_.get_jndex(); ++j) {
          (arr_[i] + j)->~T();
        }
        delete[] reinterpret_cast<std::byte*>(arr_[i]);
        continue;
      }
      for (size_t j = 0; j < kSizeOfBucket; ++j) {
        (arr_[i] + j)->~T();
      }
      delete[] reinterpret_cast<std::byte*>(arr_[i]);
    }
  }
  delete[] arr_;
}

template <typename T>
void Deque<T>::swap(Deque<T>& other_deque) {
  std::swap(arr_, other_deque.arr_);
  std::swap(size_of_deque_, other_deque.size_of_deque_);
  std::swap(size_, other_deque.size_);
  std::swap(start_, other_deque.start_);
  std::swap(ending_, other_deque.ending_);
}

template <typename T>
T& Deque<T>::operator[](size_t ind) {
  size_t new_ind =
      ind + start_.get_index() * kSizeOfBucket + start_.get_jndex();
  size_t index = new_ind / kSizeOfBucket;
  size_t jndex = new_ind % kSizeOfBucket;
  return arr_[index][jndex];
}

template <typename T>
const T& Deque<T>::operator[](size_t ind) const {
  size_t new_ind =
      ind + start_.get_index() * kSizeOfBucket + start_.get_jndex();
  size_t index = new_ind / kSizeOfBucket;
  size_t jndex = new_ind % kSizeOfBucket;
  return arr_[index][jndex];
}

template <typename T>
T& Deque<T>::at(size_t ind) {
  if (ind > size_of_deque_ - 1) {
    throw std::out_of_range("pupupu");
  }
  return (*this)[ind];
}

template <typename T>
const T& Deque<T>::at(size_t ind) const {
  if (ind > size_of_deque_ - 1) {
    throw std::out_of_range("pupupu");
  }
  return (*this)[ind];
}

template <typename T>
void Deque<T>::realloc() {
  const size_t kNumOfExpan = 3;
  T** new_arr = new T*[size_ * kNumOfExpan];
  for (size_t i = 0; i < size_ * kNumOfExpan; ++i) {
    new_arr[i] = nullptr;
  }
  for (size_t i = start_.get_index() + size_; i <= ending_.get_index() + size_;
       ++i) {
    new_arr[i] = arr_[i - size_];
  }
  delete[] arr_;
  arr_ = new_arr;
  start_ = iterator(arr_, start_.get_index() + size_, start_.get_jndex());
  ending_ = iterator(arr_, ending_.get_index() + size_, ending_.get_jndex());
  size_ = size_ * kNumOfExpan;
}

template <typename T>
void Deque<T>::push_back(const T& value) {
  if (ending_.get_index() * kSizeOfBucket + ending_.get_jndex() >=
      size_ * kSizeOfBucket - 1) {
    realloc();
  }
  try {
    if (size_ == 0) {
      size_ += 1;
      arr_ = new T*[size_];
      ending_ -= 1;
      arr_[0] = nullptr;
    }
    size_of_deque_ += 1;
    ending_ += 1;
    if (arr_[ending_.get_index()] == nullptr) {
      arr_[ending_.get_index()] =
          reinterpret_cast<T*>(new std::byte[kSizeOfBucket * sizeof(T)]);
    }
    new (arr_[ending_.get_index()] + ending_.get_jndex()) T(value);
  } catch (...) {
    if (ending_.get_jndex() == 0) {
      (arr_[ending_.get_index()] + ending_.get_jndex())->~T();
      delete[] reinterpret_cast<std::byte*>(arr_[ending_.get_index()]);
      ending_ -= 1;
      size_of_deque_ -= 1;
      throw;
    }
    (arr_[ending_.get_index()] + ending_.get_jndex())->~T();
    ending_ -= 1;
    size_of_deque_ -= 1;
    throw;
  }
}

template <typename T>
void Deque<T>::push_front(const T& value) {
  if (start_.get_index() * kSizeOfBucket + start_.get_jndex() == 0) {
    realloc();
  }
  try {
    if (size_ == 0) {
      size_ += 1;
      arr_ = new T*[size_];
      ending_ -= 1;
      arr_[0] = nullptr;
    }
    size_of_deque_ += 1;
    start_ -= 1;
    if (arr_[start_.get_index()] == nullptr) {
      arr_[start_.get_index()] =
          reinterpret_cast<T*>(new std::byte[kSizeOfBucket * sizeof(T)]);
    }
    new (arr_[start_.get_index()] + start_.get_jndex()) T(value);

  } catch (...) {
    if (start_.get_jndex() == kSizeOfBucket - 1) {
      (arr_[start_.get_index()] + start_.get_jndex())->~T();
      delete[] reinterpret_cast<std::byte*>(arr_[start_.get_index()]);
      start_ += 1;
      size_of_deque_ -= 1;
      throw;
    }
    (arr_[start_.get_index()] + start_.get_jndex())->~T();
    start_ += 1;
    size_of_deque_ -= 1;
    throw;
  }
}

template <typename T>
void Deque<T>::insert(Deque::iterator iter, const T& elem) {
  if (iter >= ending_) {
    push_back(elem);
    return;
  }
  size_t ind = iter.get_index();
  size_t jnd = iter.get_jndex();
  T prev = arr_[ind][jnd];
  T prev2 = arr_[ind][jnd];
  arr_[ind][jnd] = elem;
  for (iterator i = iter + 1; i < ending_ - 1; ++i) {
    ind = i.get_index();
    jnd = i.get_jndex();
    prev2 = arr_[ind][jnd];
    arr_[ind][jnd] = prev;
    prev = prev2;
  }
  prev2 = arr_[iterator(ending_ - 1).get_index()]
              [iterator(ending_ - 1).get_jndex()];
  arr_[iterator(ending_ - 1).get_index()][iterator(ending_ - 1).get_jndex()] =
      prev;
  push_back(prev2);
}

template <typename T>
void Deque<T>::erase(Deque::iterator iter) {
  size_t ind = iter.get_index();
  size_t jnd = iter.get_jndex();
  (arr_[ind] + jnd)->~T();
  for (iterator i = iter + 1; i < ending_; ++i) {
    arr_[iterator(i - 1).get_index()][iterator(i - 1).get_jndex()] =
        arr_[i.get_index()][i.get_jndex()];
  }
  ending_ -= 1;
  size_of_deque_ -= 1;
}