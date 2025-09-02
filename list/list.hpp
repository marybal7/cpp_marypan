#include <cstddef>
#include <cstring>
#include <stdexcept>
#include <type_traits>

template <typename T, typename Allocator = std::allocator<T>>
class List {
 private:
  struct BaseNode {
    BaseNode* prev_node;
    BaseNode* next_node;
  };

  struct Node : BaseNode {
    T value;
    Node(){};
    Node(const T& value) : value(value){};
  };

  template <bool IsConst>
  class BaseIterator;

  void copy(const List& other);

  void try_func_destroy(Node* now_node, size_t counter) {
    for (size_t j = 0; j < counter; ++j) {
      now_node = static_cast<Node*>(now_node->next_node);
      node_alloc_traits::destroy(alloc_,
                                 static_cast<Node*>(now_node->prev_node));
    }
  }

  void try_func_dealloc(Node* now_node, size_t counter) {
    for (size_t j = 0; j < counter; ++j) {
      now_node = static_cast<Node*>(now_node->next_node);
      node_alloc_traits::deallocate(alloc_,
                                    static_cast<Node*>(now_node->prev_node), 1);
    }
  }

  void update_if_propogate(const List& other);

  void update_if_less_size(const List& other);

  void update_if_bigger_size(const List& other);

 public:
  using value_type = T;
  using allocator_type = Allocator;
  using iterator = BaseIterator<false>;
  using const_iterator = BaseIterator<true>;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

  iterator begin() const {
    iterator start(static_cast<Node*>(fake_node_.next_node));
    return start;
  }

  iterator end() const {
    iterator ending(static_cast<Node*>(fake_node_.prev_node));
    return ++ending;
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

  List() {
    fake_node_.prev_node = &fake_node_;
    fake_node_.next_node = &fake_node_;
  }

  List(size_t count, const T& value, const Allocator& alloc = Allocator());

  explicit List(size_t count, const Allocator& alloc = Allocator());

  List(const List& other) {
    copy(other);
    alloc_ =
        node_alloc_traits::select_on_container_copy_construction(other.alloc_);
  }

  List(std::initializer_list<T> init, const Allocator& alloc = Allocator());

  ~List() {
    size_t size = size_;
    for (size_t i = 0; i < size; ++i) {
      pop_back();
    }
  }

  List& operator=(const List& other);

  size_t size() const { return size_; }

  bool empty() { return size_ == 0; }

  T& front() { return *begin(); }

  const T& front() const { return *begin(); }

  T& back() { return *end(); }

  const T& back() const { return *end(); }

  void push_back(const T& value);

  void push_front(const T& value);

  void pop_back();

  void pop_front();

  allocator_type get_allocator() const { return alloc_; }

 private:
  using alloc_traits = std::allocator_traits<Allocator>;
  using node_alloc = typename alloc_traits::template rebind_alloc<Node>;
  using node_alloc_traits = typename alloc_traits::template rebind_traits<Node>;

  node_alloc alloc_;

  BaseNode fake_node_;
  size_t size_ = 0;
};

template <typename T, typename Allocator>
template <bool IsConst>
class List<T, Allocator>::BaseIterator {
 public:
  using iterator_category = std::bidirectional_iterator_tag;
  using difference_type = std::ptrdiff_t;
  using cond_type = std::conditional_t<IsConst, const T, T>;
  using value_type = cond_type;
  using pointer = cond_type*;
  using reference = cond_type&;

  BaseIterator() = default;

  BaseIterator(Node* ptr) : ptr_(ptr) {}

  BaseIterator(const BaseIterator&) = default;

  operator BaseIterator<true>() const { return BaseIterator<true>(ptr_); }

  BaseIterator& operator=(const BaseIterator& iter) {
    ptr_ = iter.ptr_;
    return *this;
  };

  reference operator*() const { return ptr_->value; }

  pointer operator->() const { return &(ptr_->value); }

  BaseIterator& operator++() {
    ptr_ = static_cast<Node*>(ptr_->next_node);
    return *this;
  }

  BaseIterator operator++(int) {
    BaseIterator tmp = *this;
    ++(*this);
    return tmp;
  }

  BaseIterator& operator--() {
    ptr_ = static_cast<Node*>(ptr_->prev_node);
    return *this;
  }

  BaseIterator operator--(int) {
    BaseIterator tmp = *this;
    --(*this);
    return tmp;
  }

  bool operator==(const BaseIterator& iter) { return iter.ptr_ == ptr_; }

  bool operator!=(const BaseIterator& iter) { return iter.ptr_ != ptr_; }

 private:
  Node* ptr_ = nullptr;
};

template <typename T, typename Allocator>
void List<T, Allocator>::copy(const List<T, Allocator>& other) {
  size_ = other.size_;
  Node* prev_node = static_cast<Node*>(&fake_node_);
  size_t counter = 0;
  try {
    for (; counter < size_; ++counter) {
      Node* node = node_alloc_traits::allocate(alloc_, 1);
      node->next_node = &fake_node_;
      node->prev_node = prev_node;
      prev_node->next_node = node;
      fake_node_.prev_node = node;
      prev_node = node;
    }
    prev_node->next_node = &fake_node_;
    fake_node_.prev_node = prev_node;
  } catch (...) {
    Node* now_node = static_cast<Node*>(fake_node_.next_node);
    try_func_dealloc(now_node, counter);
    size_ = 0;
    throw;
  }
  counter = 0;
  try {
    Node* node = static_cast<Node*>(&fake_node_);
    Node* node_other = static_cast<Node*>(other.fake_node_.next_node);
    for (; counter < size_; ++counter) {
      node_alloc_traits::construct(alloc_, static_cast<Node*>(node->next_node),
                                   node_other->value);
      node = static_cast<Node*>(node->next_node);
      node_other = static_cast<Node*>(node_other->next_node);
    }
  } catch (...) {
    Node* node = static_cast<Node*>(fake_node_.next_node);
    try_func_destroy(node, counter);
    node = static_cast<Node*>(fake_node_.next_node);
    try_func_dealloc(node, size_);
    size_ = 0;
    throw;
  }
}

template <typename T, typename Allocator>
void List<T, Allocator>::update_if_propogate(const List<T, Allocator>& other) {
  if (alloc_ != other.alloc_) {
    Node* node = static_cast<Node*>(fake_node_.next_node);
    for (size_t i = 0; i < size_; ++i) {
      node_alloc_traits::destroy(alloc_, node);
      node = static_cast<Node*>(node->next_node);
    }
    node = static_cast<Node*>(fake_node_.next_node);
    for (size_t i = 0; i < size_; ++i) {
      node = static_cast<Node*>(node->next_node);
      node_alloc_traits::deallocate(alloc_, static_cast<Node*>(node->prev_node),
                                    1);
    }
    alloc_ = other.alloc_;
  }
  copy(other);
}

template <typename T, typename Allocator>
void List<T, Allocator>::update_if_less_size(const List<T, Allocator>& other) {
  Node* node_other = static_cast<Node*>(other.fake_node_.next_node);
  size_t counter = 0;
  try {
    Node* node = static_cast<Node*>(&fake_node_);
    for (; counter < size_; ++counter) {
      node_alloc_traits::construct(alloc_, static_cast<Node*>(node->next_node),
                                   node_other->value);
      node = static_cast<Node*>(node->next_node);
      node_other = static_cast<Node*>(node_other->next_node);
    }
  } catch (...) {
    Node* node = static_cast<Node*>(fake_node_.next_node);
    try_func_destroy(node, counter);
    node = static_cast<Node*>(fake_node_.next_node);
    try_func_dealloc(node, size_);
    size_ = 0;
    throw;
  }
  for (counter = size_; counter < other.size_; ++counter) {
    push_back(node_other->value);
    node_other = static_cast<Node*>(node_other->next_node);
  }
  size_ = other.size_;
}

template <typename T, typename Allocator>
void List<T, Allocator>::update_if_bigger_size(
    const List<T, Allocator>& other) {
  Node* node_other = static_cast<Node*>(other.fake_node_.next_node);
  size_t counter = 0;
  try {
    Node* node = static_cast<Node*>(&fake_node_);
    for (; counter < other.size_; ++counter) {
      node_alloc_traits::destroy(alloc_, static_cast<Node*>(node->next_node));
      node_alloc_traits::construct(alloc_, static_cast<Node*>(node->next_node),
                                   node_other->value);
      node = static_cast<Node*>(node->next_node);
      node_other = static_cast<Node*>(node_other->next_node);
    }
  } catch (...) {
    Node* node = static_cast<Node*>(fake_node_.next_node);
    try_func_destroy(node, counter);
    node = static_cast<Node*>(fake_node_.next_node);
    try_func_dealloc(node, size_);
    size_ = 0;
    throw;
  }
  size_t size = size_;
  for (counter = other.size_; counter < size; ++counter) {
    pop_back();
  }
  size_ = other.size_;
}

template <typename T, typename Allocator>
List<T, Allocator>::List(size_t count, const T& value, const Allocator& alloc)
    : alloc_(alloc), size_(count) {
  Node* prev_node = static_cast<Node*>(&fake_node_);
  size_t counter = 0;
  try {
    for (; counter < size_; ++counter) {
      Node* node = node_alloc_traits::allocate(alloc_, 1);
      node->next_node = &fake_node_;
      node->prev_node = prev_node;
      prev_node->next_node = node;
      fake_node_.prev_node = node;
      prev_node = node;
    }
    prev_node->next_node = &fake_node_;
    fake_node_.prev_node = prev_node;
  } catch (...) {
    Node* now_node = static_cast<Node*>(fake_node_.next_node);
    try_func_dealloc(now_node, counter);
    size_ = 0;
    throw;
  }
  counter = 0;
  try {
    Node* node = static_cast<Node*>(&fake_node_);
    for (; counter < size_; ++counter) {
      node_alloc_traits::construct(alloc_, static_cast<Node*>(node->next_node),
                                   value);
      node = static_cast<Node*>(node->next_node);
    }
  } catch (...) {
    Node* node = static_cast<Node*>(fake_node_.next_node);
    try_func_destroy(node, counter);
    node = static_cast<Node*>(fake_node_.next_node);
    try_func_dealloc(node, size_);
    size_ = 0;
    throw;
  }
}

template <typename T, typename Allocator>
List<T, Allocator>::List(size_t count, const Allocator& alloc)
    : size_(count), alloc_(alloc) {
  Node* prev_node = static_cast<Node*>(&fake_node_);
  size_t counter = 0;
  try {
    for (; counter < size_; ++counter) {
      Node* node = node_alloc_traits::allocate(alloc_, 1);
      node->next_node = &fake_node_;
      node->prev_node = prev_node;
      prev_node->next_node = node;
      fake_node_.prev_node = node;
      prev_node = node;
    }
    prev_node->next_node = &fake_node_;
    fake_node_.prev_node = prev_node;
  } catch (...) {
    Node* now_node = static_cast<Node*>(fake_node_.next_node);
    try_func_dealloc(now_node, counter);
    size_ = 0;
    throw;
  }
  counter = 0;
  try {
    Node* node = static_cast<Node*>(&fake_node_);
    for (; counter < size_; ++counter) {
      node_alloc_traits::construct(alloc_, static_cast<Node*>(node->next_node));
      node = static_cast<Node*>(node->next_node);
    }
  } catch (...) {
    Node* node = static_cast<Node*>(fake_node_.next_node);
    try_func_destroy(node, counter);
    node = static_cast<Node*>(fake_node_.next_node);
    try_func_dealloc(node, size_);
    size_ = 0;
    throw;
  }
}

template <typename T, typename Allocator>
List<T, Allocator>::List(std::initializer_list<T> init, const Allocator& alloc)
    : alloc_(alloc), size_(init.size()) {
  Node* prev_node = static_cast<Node*>(&fake_node_);
  size_t counter = 0;
  try {
    for (; counter < size_; ++counter) {
      Node* node = node_alloc_traits::allocate(alloc_, 1);
      node->next_node = &fake_node_;
      node->prev_node = prev_node;
      prev_node->next_node = node;
      fake_node_.prev_node = node;
      prev_node = node;
    }
    prev_node->next_node = &fake_node_;
    fake_node_.prev_node = prev_node;
  } catch (...) {
    Node* now_node = static_cast<Node*>(fake_node_.next_node);
    try_func_dealloc(now_node, counter);
    size_ = 0;
    throw;
  }
  size_t count = 0;
  try {
    Node* node = static_cast<Node*>(&fake_node_);
    for (auto iter = init.begin(); iter != init.end(); ++iter) {
      node_alloc_traits::construct(alloc_, static_cast<Node*>(node->next_node),
                                   *iter);
      node = static_cast<Node*>(node->next_node);
      ++count;
    }
  } catch (...) {
    Node* node = static_cast<Node*>(fake_node_.next_node);
    try_func_destroy(node, count);
    node = static_cast<Node*>(fake_node_.next_node);
    try_func_dealloc(node, size_);
    size_ = 0;
    throw;
  }
}

template <typename T, typename Allocator>
List<T, Allocator>& List<T, Allocator>::operator=(
    const List<T, Allocator>& other) {
  if (node_alloc_traits::propagate_on_container_copy_assignment::value) {
    update_if_propogate(other);
  } else {
    if (size_ < other.size_) {
      update_if_less_size(other);
    } else {
      update_if_bigger_size(other);
    }
  }
  return *this;
}

template <typename T, typename Allocator>
void List<T, Allocator>::push_back(const T& value) {
  Node* prev_node = static_cast<Node*>(fake_node_.prev_node);
  Node* node = node_alloc_traits::allocate(alloc_, 1);
  node->next_node = &fake_node_;
  node->prev_node = prev_node;
  prev_node->next_node = node;
  fake_node_.prev_node = node;
  try {
    node_alloc_traits::construct(alloc_, node, value);
  } catch (...) {
    node_alloc_traits::destroy(alloc_, node);
    throw;
  }
  size_ += 1;
}

template <typename T, typename Allocator>
void List<T, Allocator>::push_front(const T& value) {
  Node* next_node = static_cast<Node*>(fake_node_.next_node);
  Node* node = node_alloc_traits::allocate(alloc_, 1);
  node->prev_node = &fake_node_;
  node->next_node = next_node;
  next_node->prev_node = node;
  fake_node_.next_node = node;
  try {
    node_alloc_traits::construct(alloc_, node, value);
  } catch (...) {
    node_alloc_traits::destroy(alloc_, node);
    throw;
  }
  size_ += 1;
}

template <typename T, typename Allocator>
void List<T, Allocator>::pop_back() {
  Node* last_node = static_cast<Node*>(fake_node_.prev_node);
  fake_node_.prev_node = last_node->prev_node;
  last_node->prev_node->next_node = &fake_node_;
  node_alloc_traits::destroy(alloc_, last_node);
  node_alloc_traits::deallocate(alloc_, last_node, 1);
  size_ -= 1;
}

template <typename T, typename Allocator>
void List<T, Allocator>::pop_front() {
  Node* first_node = static_cast<Node*>(fake_node_.next_node);
  fake_node_.next_node = first_node->next_node;
  first_node->next_node->prev_node = &fake_node_;
  node_alloc_traits::destroy(alloc_, first_node);
  node_alloc_traits::deallocate(alloc_, first_node, 1);
  size_ -= 1;
}