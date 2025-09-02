#include <cstddef>
#include <vector>

class RingBuffer {
 public:
  explicit RingBuffer(const size_t kCapacity) : kCapacity(kCapacity) {
    ring_buffer_.reserve(kCapacity);
  }

  size_t Size() const { return cur_size_; }

  bool Empty() const { return (cur_size_ == 0); }

  bool TryPush(int element) {
    if (cur_size_ == kCapacity) {
      return false;
    }
    ring_buffer_.push_back(element);
    end_ += 1;
    cur_size_ += 1;
    return true;
  }

  bool TryPop(int* element) {
    if (cur_size_ == 0) {
      return false;
    }
    *element = ring_buffer_[begin_];
    ring_buffer_[begin_ % kCapacity] = 0;
    begin_ += 1;
    cur_size_ -= 1;
    return true;
  }

 private:
  const int kCapacity;
  std::vector<int> ring_buffer_;
  int begin_ = 0;
  int end_ = 0;
  int cur_size_ = 0;
};
