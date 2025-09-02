#include <cstring>
#include <stdexcept>

template <typename T, typename Allocator = std::allocator<T>>
class Deque {
 public:
  template <bool IsConst>
  class BaseIterator;

  using value_type = T;
  using allocator_type = Allocator;
  using iterator = BaseIterator<false>;
  using const_iterator = BaseIterator<true>;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

  iterator begin() const { return start_; }

  iterator end() const { return size_ == 0 ? ending_ : ending_ + 1; }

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

  Deque(Deque&& some_deque);

  Deque(size_t count, const T& value, const Allocator& alloc = Allocator());

  Deque(size_t count, const Allocator& alloc = Allocator());

  Deque(std::initializer_list<T> init, const Allocator& alloc = Allocator());

  ~Deque();

  void clear();

  Deque& operator=(const Deque& other_deque);

  Deque& operator=(Deque&& other_deque);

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

  void push_back(T&& value);

  void push_front(const T& value);

  void push_front(T&& value);

  template <typename... Args>
  void emplace_back(Args&&... args);

  template <typename... Args>
  void emplace_front(Args&&... args);

  void insert(iterator iter, const T& elem);

  void emplace(iterator iter, T&& elem);

  void erase(iterator iter);

  allocator_type get_allocator() const { return alloc_; }

 private:
  using alloc_traits = std::allocator_traits<Allocator>;
  using bucket_alloc = typename alloc_traits::template rebind_alloc<T*>;
  using bucket_alloc_traits = typename alloc_traits::template rebind_traits<T*>;

  Allocator alloc_;
  bucket_alloc bucket_alloc_;

  static const size_t kSizeOfBucket = 7;
  size_t size_ = 0;
  size_t size_of_deque_ = 0;
  T** arr_ = nullptr;
  iterator start_ = iterator(arr_, 0, 0);
  iterator ending_ = iterator(arr_, 0, 0);
};

template <typename T, typename Allocator>
template <bool IsConst>
class Deque<T, Allocator>::BaseIterator {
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
    return index_ * kSizeOfBucket + jndex_ <
           iter.index_ * kSizeOfBucket + iter.jndex_;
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

template <typename T, typename Allocator>
Deque<T, Allocator>::Deque(const Deque<T, Allocator>& some_deque)
    : size_(some_deque.size_),
      size_of_deque_(some_deque.size_of_deque_),
      start_(some_deque.start_),
      ending_(some_deque.ending_) {
  if (some_deque.arr_ == nullptr) {
    return;
  }
  alloc_ =
      alloc_traits::select_on_container_copy_construction(some_deque.alloc_);
  bucket_alloc_ = bucket_alloc_traits::select_on_container_copy_construction(
      some_deque.bucket_alloc_);
  arr_ = bucket_alloc_traits::allocate(bucket_alloc_, size_);
  size_t count = 0;
  try {
    for (; count < size_; ++count) {
      arr_[count] = alloc_traits::allocate(alloc_, kSizeOfBucket);
    }
  } catch (...) {
    for (size_t j = 0; j < count; ++j) {
      alloc_traits::deallocate(alloc_, arr_[j], kSizeOfBucket);
    }
  }
  for (iterator i = start_; i < ending_ + 1; ++i) {
    try {
      alloc_traits::construct(alloc_, arr_[i.get_index()] + i.get_jndex(),
                              some_deque.arr_[i.get_index()][i.get_jndex()]);
    } catch (...) {
      for (iterator iter = start_; iter < i; ++iter) {
        alloc_traits::destroy(alloc_,
                              arr_[iter.get_index()] + iter.get_jndex());
      }
      for (size_t k = 0; k < size_; ++k) {
        alloc_traits::deallocate(alloc_, arr_[k], kSizeOfBucket);
      }
      bucket_alloc_traits::deallocate(bucket_alloc_, arr_, size_);
      size_ = 0;
      size_of_deque_ = 0;
      throw;
    }
  }
}

template <typename T, typename Allocator>
Deque<T, Allocator>::Deque(Deque<T, Allocator>&& some_deque)
    : size_(some_deque.size_),
      size_of_deque_(some_deque.size_of_deque_),
      start_(some_deque.start_),
      ending_(some_deque.ending_) {
  if (some_deque.arr_ == nullptr) {
    return;
  }
  if (alloc_traits::propagate_on_container_move_assignment::value) {
    alloc_ = std::move(some_deque.alloc_);
    bucket_alloc_ = std::move(some_deque.bucket_alloc_);
  }
  arr_ = bucket_alloc_traits::allocate(bucket_alloc_, size_);
  size_t count = 0;
  try {
    for (; count < size_; ++count) {
      arr_[count] = alloc_traits::allocate(alloc_, kSizeOfBucket);
    }
  } catch (...) {
    for (size_t j = 0; j < count; ++j) {
      alloc_traits::deallocate(alloc_, arr_[j], kSizeOfBucket);
    }
  }
  for (iterator i = start_; i < ending_ + 1; ++i) {
    try {
      alloc_traits::construct(
          alloc_, arr_[i.get_index()] + i.get_jndex(),
          std::move(some_deque.arr_[i.get_index()][i.get_jndex()]));
    } catch (...) {
      for (iterator iter = start_; iter < i; ++iter) {
        alloc_traits::destroy(alloc_,
                              arr_[iter.get_index()] + iter.get_jndex());
      }
      for (size_t k = 0; k < size_; ++k) {
        alloc_traits::deallocate(alloc_, arr_[k], kSizeOfBucket);
      }
      bucket_alloc_traits::deallocate(bucket_alloc_, arr_, size_);
      size_ = 0;
      size_of_deque_ = 0;
      throw;
    }
  }
  some_deque.size_of_deque_ = 0;
}

template <typename T, typename Allocator>
Deque<T, Allocator>::Deque(size_t count, const T& value, const Allocator& alloc)
    : alloc_(alloc), bucket_alloc_(alloc) {
  size_ = (count + kSizeOfBucket - 1) / kSizeOfBucket;
  try {
    size_of_deque_ = count;
    arr_ = bucket_alloc_traits::allocate(bucket_alloc_, size_);
    for (size_t i = 0; i < size_ - 1; ++i) {
      try {
        arr_[i] = alloc_traits::allocate(alloc_, kSizeOfBucket);
        for (size_t j = 0; j < kSizeOfBucket; ++j) {
          try {
            alloc_traits::construct(alloc_, arr_[i] + j, value);
          } catch (...) {
            alloc_traits::destroy(alloc_, arr_[i] + j);
            throw;
          }
        }
      } catch (...) {
        alloc_traits::deallocate(alloc_, arr_[i], kSizeOfBucket);
        throw;
      }
    }
    try {
      arr_[size_ - 1] = alloc_traits::allocate(alloc_, kSizeOfBucket);
      for (size_t j = 0; j < count - (size_ - 1) * kSizeOfBucket; ++j) {
        try {
          alloc_traits::construct(alloc_, arr_[size_ - 1] + j, value);
        } catch (...) {
          alloc_traits::destroy(alloc_, arr_[size_ - 1] + j);
          throw;
        }
      }
    } catch (...) {
      alloc_traits::deallocate(alloc_, arr_[size_ - 1], kSizeOfBucket);
    }
    start_ = iterator(arr_, 0, 0);
    if (count % kSizeOfBucket == 0) {
      ending_ = iterator(arr_, size_ - 1, kSizeOfBucket - 1);
    } else {
      ending_ = iterator(arr_, size_ - 1, count % kSizeOfBucket - 1);
    }
  } catch (...) {
    bucket_alloc_traits::deallocate(bucket_alloc_, arr_, size_);
    size_ = 0;
    size_of_deque_ = 0;
    throw;
  }
}

template <typename T, typename Allocator>
Deque<T, Allocator>::Deque(size_t count, const Allocator& alloc)
    : alloc_(alloc), bucket_alloc_(alloc) {
  size_ = (count + kSizeOfBucket - 1) / kSizeOfBucket;
  try {
    size_of_deque_ = count;
    arr_ = bucket_alloc_traits::allocate(bucket_alloc_, size_);
    for (size_t i = 0; i < size_ - 1; ++i) {
      try {
        arr_[i] = alloc_traits::allocate(alloc_, kSizeOfBucket);
        for (size_t j = 0; j < kSizeOfBucket; ++j) {
          try {
            alloc_traits::construct(alloc_, arr_[i] + j);
          } catch (...) {
            for (size_t ind = 0; ind < j; ++ind) {
              alloc_traits::destroy(alloc_, arr_[i] + ind);
            }
            throw;
          }
        }
      } catch (...) {
        alloc_traits::deallocate(alloc_, arr_[i], kSizeOfBucket);
        throw;
      }
    }
    try {
      arr_[size_ - 1] = alloc_traits::allocate(alloc_, kSizeOfBucket);
      for (size_t j = 0; j < count - (size_ - 1) * kSizeOfBucket; ++j) {
        try {
          alloc_traits::construct(alloc_, arr_[size_ - 1] + j);
        } catch (...) {
          alloc_traits::destroy(alloc_, arr_[size_ - 1] + j);
          throw;
        }
      }
    } catch (...) {
      alloc_traits::deallocate(alloc_, arr_[size_ - 1], kSizeOfBucket);
    }
    start_ = iterator(arr_, 0, 0);
    if (count % kSizeOfBucket == 0) {
      ending_ = iterator(arr_, size_ - 1, kSizeOfBucket - 1);
    } else {
      ending_ = iterator(arr_, size_ - 1, count % kSizeOfBucket - 1);
    }
  } catch (...) {
    bucket_alloc_traits::deallocate(bucket_alloc_, arr_, size_);
    // delete[] arr_;
    size_ = 0;
    size_of_deque_ = 0;
    throw;
  }
}

template <typename T, typename Allocator>
Deque<T, Allocator>::Deque(std::initializer_list<T> init,
                           const Allocator& alloc)
    : alloc_(alloc), bucket_alloc_(alloc_), size_of_deque_(init.size()) {
  size_ = (size_of_deque_ + kSizeOfBucket - 1) / kSizeOfBucket;
  arr_ = bucket_alloc_traits::allocate(bucket_alloc_, size_);
  start_ = iterator(arr_, 0, 0);
  if (size_of_deque_ % kSizeOfBucket == 0) {
    ending_ = iterator(arr_, size_ - 1, kSizeOfBucket - 1);
  } else {
    ending_ = iterator(arr_, size_ - 1, size_of_deque_ % kSizeOfBucket - 1);
  }
  size_t count = 0;
  try {
    for (; count < size_; ++count) {
      arr_[count] = alloc_traits::allocate(alloc_, kSizeOfBucket);
    }
  } catch (...) {
    for (size_t j = 0; j < count; ++j) {
      alloc_traits::deallocate(alloc_, arr_[j], kSizeOfBucket);
    }
  }
  iterator iiter = start_;
  for (auto iter = init.begin(); iter != init.end(); ++iter) {
    try {
      alloc_traits::construct(
          alloc_, arr_[iiter.get_index()] + iiter.get_jndex(), *iter);
      ++iiter;
    } catch (...) {
      for (iterator it = start_; it < iiter; ++it) {
        alloc_traits::destroy(alloc_, arr_[it.get_index()] + it.get_jndex());
      }
      for (size_t k = 0; k < size_; ++k) {
        alloc_traits::deallocate(alloc_, arr_[k], kSizeOfBucket);
      }
      bucket_alloc_traits::deallocate(bucket_alloc_, arr_, size_);
      size_ = 0;
      size_of_deque_ = 0;
      throw;
    }
  }
}

template <typename T, typename Allocator>
Deque<T, Allocator>::~Deque() {
  clear();
  bucket_alloc_traits::deallocate(bucket_alloc_, arr_, size_);
}

template <typename T, typename Allocator>
void Deque<T, Allocator>::clear() {
  for (size_t i = 0; i < size_; ++i) {
    if (arr_[i] == nullptr) {
      continue;
    }
    if (i == start_.get_index() && i == ending_.get_index()) {
      for (size_t j = start_.get_jndex(); j <= ending_.get_jndex(); ++j) {
        alloc_traits::destroy(alloc_, arr_[i] + j);
      }
      alloc_traits::deallocate(alloc_, arr_[i], kSizeOfBucket);
      continue;
    }
    if (i == start_.get_index()) {
      for (size_t j = start_.get_jndex(); j < kSizeOfBucket; ++j) {
        alloc_traits::destroy(alloc_, arr_[i] + j);
      }
      alloc_traits::deallocate(alloc_, arr_[i], kSizeOfBucket);
      continue;
    }
    if (i == ending_.get_index()) {
      for (size_t j = 0; j <= ending_.get_jndex(); ++j) {
        alloc_traits::destroy(alloc_, arr_[i] + j);
      }
      alloc_traits::deallocate(alloc_, arr_[i], kSizeOfBucket);
      continue;
    }
    for (size_t j = 0; j < kSizeOfBucket; ++j) {
      alloc_traits::destroy(alloc_, arr_[i] + j);
    }
    alloc_traits::deallocate(alloc_, arr_[i], kSizeOfBucket);
  }
}

template <typename T, typename Allocator>
Deque<T, Allocator>& Deque<T, Allocator>::operator=(
    const Deque<T, Allocator>& other_deque) {
  if (alloc_traits::propagate_on_container_copy_assignment::value) {
    alloc_ = other_deque.alloc_;
    bucket_alloc_ = other_deque.alloc_;
  }
  Deque copy(other_deque);
  swap(copy);
  return *this;
}

template <typename T, typename Allocator>
Deque<T, Allocator>& Deque<T, Allocator>::operator=(
    Deque<T, Allocator>&& other_deque) {
  if (alloc_ == other_deque.alloc_) {
    clear();
    swap(other_deque);
    return *this;
  }
  if (alloc_traits::propagate_on_container_move_assignment::value) {
    alloc_ = other_deque.alloc_;
    bucket_alloc_ = other_deque.alloc_;
    clear();
    swap(other_deque);
    return *this;
  }
  clear();
  alloc_ = other_deque.alloc_;
  bucket_alloc_ = other_deque.alloc_;
  bucket_alloc_traits::deallocate(bucket_alloc_, arr_, size_);
  size_ = other_deque.size_;
  size_of_deque_ = other_deque.size_of_deque_;
  arr_ = bucket_alloc_traits::allocate(bucket_alloc_, size_);
  size_t count = 0;
  try {
    for (; count < size_; ++count) {
      arr_[count] = alloc_traits::allocate(alloc_, kSizeOfBucket);
    }
  } catch (...) {
    for (size_t j = 0; j < count; ++j) {
      alloc_traits::deallocate(alloc_, arr_[j], kSizeOfBucket);
    }
  }
  start_ = other_deque.start_;
  ending_ = other_deque.ending_;
  for (iterator i = start_; i < ending_ + 1; ++i) {
    try {
      alloc_traits::construct(
          alloc_, arr_[i.get_index()] + i.get_jndex(),
          std::move(other_deque.arr_[i.get_index()][i.get_jndex()]));
    } catch (...) {
      for (iterator iter = start_; iter < i; ++iter) {
        alloc_traits::destroy(alloc_,
                              arr_[iter.get_index()] + iter.get_jndex());
      }
      for (size_t k = 0; k < size_; ++k) {
        alloc_traits::deallocate(alloc_, arr_[k], kSizeOfBucket);
      }
      bucket_alloc_traits::deallocate(bucket_alloc_, arr_, size_);
      size_ = 0;
      size_of_deque_ = 0;
      throw;
    }
  }
  return *this;
}

template <typename T, typename Allocator>
void Deque<T, Allocator>::swap(Deque<T, Allocator>& other_deque) {
  std::swap(arr_, other_deque.arr_);
  std::swap(size_of_deque_, other_deque.size_of_deque_);
  std::swap(size_, other_deque.size_);
  std::swap(start_, other_deque.start_);
  std::swap(ending_, other_deque.ending_);
  if (alloc_traits::propagate_on_container_swap::value) {
    std::swap(alloc_, other_deque.alloc_);
  }
  if (bucket_alloc_traits::propagate_on_container_swap::value) {
    std::swap(bucket_alloc_, other_deque.bucket_alloc_);
  }
}

template <typename T, typename Allocator>
T& Deque<T, Allocator>::operator[](size_t ind) {
  size_t new_ind =
      ind + start_.get_index() * kSizeOfBucket + start_.get_jndex();
  size_t index = new_ind / kSizeOfBucket;
  size_t jndex = new_ind % kSizeOfBucket;
  return arr_[index][jndex];
}

template <typename T, typename Allocator>
const T& Deque<T, Allocator>::operator[](size_t ind) const {
  size_t new_ind =
      ind + start_.get_index() * kSizeOfBucket + start_.get_jndex();
  size_t index = new_ind / kSizeOfBucket;
  size_t jndex = new_ind % kSizeOfBucket;
  return arr_[index][jndex];
}

template <typename T, typename Allocator>
T& Deque<T, Allocator>::at(size_t ind) {
  if (ind > size_of_deque_ - 1) {
    throw std::out_of_range("pupupu");
  }
  return (*this)[ind];
}

template <typename T, typename Allocator>
const T& Deque<T, Allocator>::at(size_t ind) const {
  if (ind > size_of_deque_ - 1) {
    throw std::out_of_range("pupupu");
  }
  return (*this)[ind];
}

template <typename T, typename Allocator>
void Deque<T, Allocator>::realloc() {
  const size_t kNumOfExpan = 3;
  T** new_arr =
      bucket_alloc_traits::allocate(bucket_alloc_, size_ * kNumOfExpan);
  for (size_t i = 0; i < size_ * kNumOfExpan; ++i) {
    new_arr[i] = nullptr;
  }
  for (size_t i = start_.get_index() + size_; i <= ending_.get_index() + size_;
       ++i) {
    new_arr[i] = arr_[i - size_];
  }
  bucket_alloc_traits::deallocate(bucket_alloc_, arr_, size_);
  arr_ = new_arr;
  start_ = iterator(arr_, start_.get_index() + size_, start_.get_jndex());
  ending_ = iterator(arr_, ending_.get_index() + size_, ending_.get_jndex());
  size_ = size_ * kNumOfExpan;
}

template <typename T, typename Allocator>
void Deque<T, Allocator>::push_back(const T& value) {
  emplace_back(value);
}

template <typename T, typename Allocator>
void Deque<T, Allocator>::push_back(T&& value) {
  emplace_back(std::move(value));
}

template <typename T, typename Allocator>
void Deque<T, Allocator>::push_front(const T& value) {
  emplace_front(value);
}

template <typename T, typename Allocator>
void Deque<T, Allocator>::push_front(T&& value) {
  emplace_front(std::move(value));
}

template <typename T, typename Allocator>
template <typename... Args>
void Deque<T, Allocator>::emplace_front(Args&&... args) {
  if (start_.get_index() * kSizeOfBucket + start_.get_jndex() == 0) {
    realloc();
  }
  try {
    if (size_ == 0) {
      size_ += 1;
      arr_ = bucket_alloc_traits::allocate(bucket_alloc_, size_);
      start_ = iterator(arr_, 0, 0);
      ending_ = iterator(arr_, 0, 0);
      ending_ -= 1;
      arr_[0] = nullptr;
    }
    size_of_deque_ += 1;
    start_ -= 1;
    if (arr_[start_.get_index()] == nullptr) {
      arr_[start_.get_index()] = alloc_traits::allocate(alloc_, kSizeOfBucket);
    }
    alloc_traits::construct(alloc_,
                            arr_[start_.get_index()] + start_.get_jndex(),
                            std::forward<Args>(args)...);

  } catch (...) {
    if (start_.get_jndex() == kSizeOfBucket - 1) {
      alloc_traits::destroy(alloc_,
                            arr_[start_.get_index()] + start_.get_jndex());
      alloc_traits::deallocate(alloc_, arr_[start_.get_index()], kSizeOfBucket);
      start_ += 1;
      size_of_deque_ -= 1;
      throw;
    }
    alloc_traits::destroy(alloc_,
                          arr_[start_.get_index()] + start_.get_jndex());
    start_ += 1;
    size_of_deque_ -= 1;
    throw;
  }
}

template <typename T, typename Allocator>
template <typename... Args>
void Deque<T, Allocator>::emplace_back(Args&&... args) {
  if (ending_.get_index() * kSizeOfBucket + ending_.get_jndex() >=
      size_ * kSizeOfBucket - 1) {
    realloc();
  }
  try {
    if (size_ == 0) {
      size_ += 1;
      arr_ = bucket_alloc_traits::allocate(bucket_alloc_, size_);
      start_ = iterator(arr_, 0, 0);
      ending_ = iterator(arr_, 0, 0);
      ending_ -= 1;
      arr_[0] = nullptr;
    }
    size_of_deque_ += 1;
    ending_ += 1;
    if (arr_[ending_.get_index()] == nullptr) {
      arr_[ending_.get_index()] = alloc_traits::allocate(alloc_, kSizeOfBucket);
    }
    alloc_traits::construct(alloc_,
                            arr_[ending_.get_index()] + ending_.get_jndex(),
                            std::forward<Args>(args)...);
  } catch (...) {
    if (ending_.get_jndex() == 0) {
      alloc_traits::destroy(alloc_,
                            arr_[ending_.get_index()] + ending_.get_jndex());
      alloc_traits::deallocate(alloc_, arr_[ending_.get_index()],
                               kSizeOfBucket);
      ending_ -= 1;
      size_of_deque_ -= 1;
      throw;
    }
    alloc_traits::destroy(alloc_,
                          arr_[ending_.get_index()] + ending_.get_jndex());
    ending_ -= 1;
    size_of_deque_ -= 1;
    throw;
  }
}

template <typename T, typename Allocator>
void Deque<T, Allocator>::insert(Deque::iterator iter, const T& elem) {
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
    prev2 = std::move(arr_[ind][jnd]);
    arr_[ind][jnd] = std::move(prev);
    prev = std::move(prev2);
  }
  prev2 = arr_[iterator(ending_ - 1).get_index()]
              [iterator(ending_ - 1).get_jndex()];
  arr_[iterator(ending_ - 1).get_index()][iterator(ending_ - 1).get_jndex()] =
      prev;
  push_back(prev2);
}

template <typename T, typename Allocator>
void Deque<T, Allocator>::emplace(Deque::iterator iter, T&& elem) {
  if (iter >= ending_) {
    emplace_back(elem);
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
    prev2 = std::move(arr_[ind][jnd]);
    arr_[ind][jnd] = std::move(prev);
    prev = std::move(prev2);
  }
  prev2 = arr_[iterator(ending_ - 1).get_index()]
              [iterator(ending_ - 1).get_jndex()];
  arr_[iterator(ending_ - 1).get_index()][iterator(ending_ - 1).get_jndex()] =
      prev;
  emplace_back(prev2);
}

template <typename T, typename Allocator>
void Deque<T, Allocator>::erase(Deque::iterator iter) {
  size_t ind = iter.get_index();
  size_t jnd = iter.get_jndex();
  alloc_traits::destroy(alloc_, arr_[ind] + jnd);
  for (iterator i = iter + 1; i < ending_; ++i) {
    arr_[iterator(i - 1).get_index()][iterator(i - 1).get_jndex()] =
        std::move(arr_[i.get_index()][i.get_jndex()]);
  }
  ending_ -= 1;
  size_of_deque_ -= 1;
}