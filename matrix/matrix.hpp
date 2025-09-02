#include <iostream>
#include <vector>

template <size_t N, size_t M, typename T = int64_t>
class Matrix {
 public:
  Matrix() : matrix_(N, std::vector<T>(M)) {}

  explicit Matrix(std::vector<std::vector<T>>& given_matrix) {
    matrix_ = std::vector(given_matrix);
  }

  explicit Matrix(const T& elem) : matrix_(N, std::vector<T>(M, elem)) {}

  Matrix<N, M, T>& operator+=(const Matrix<N, M, T>& add_matrix);

  Matrix<N, M, T>& operator-=(const Matrix<N, M, T>& add_matrix);

  bool operator==(const Matrix<N, M, T>& add_matrix);

  const T& operator()(size_t ind, size_t jnd) const {
    return matrix_[ind][jnd];
  }

  T& operator()(size_t ind, size_t jnd) { return matrix_[ind][jnd]; }

  Matrix<M, N, T> Transposed();

  T Trace();

 private:
  std::vector<std::vector<T>> matrix_;
};

template <size_t N, size_t M, typename T>
Matrix<N, M, T>& Matrix<N, M, T>::operator+=(
    const Matrix<N, M, T>& add_matrix) {
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < M; ++j) {
      matrix_[i][j] += add_matrix(i, j);
    }
  }
  return *this;
}

template <size_t N, size_t M, typename T>
Matrix<N, M, T>& Matrix<N, M, T>::operator-=(
    const Matrix<N, M, T>& add_matrix) {
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < M; ++j) {
      matrix_[i][j] -= add_matrix(i, j);
    }
  }
  return *this;
}

template <size_t N, size_t M, typename T>
bool Matrix<N, M, T>::operator==(const Matrix<N, M, T>& add_matrix) {
  bool flag = true;
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < M; ++j) {
      if (matrix_[i][j] != add_matrix[i][j]) {
        flag = false;
        break;
      }
    }
  }
  return flag;
}

template <size_t N, size_t M, typename T>
Matrix<M, N, T> Matrix<N, M, T>::Transposed() {
  Matrix<M, N, T> new_matrix;
  for (size_t i = 0; i < M; ++i) {
    for (size_t j = 0; j < N; ++j) {
      new_matrix(i, j) = matrix_[j][i];
    }
  }
  return new_matrix;
}

template <size_t N, size_t M, typename T>
T Matrix<N, M, T>::Trace() {
  static_assert(N == M);
  T trace = 0;
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < M; ++j) {
      if (i == j) {
        trace += matrix_[i][j];
      }
    }
  }
  return trace;
}

template <size_t N, size_t M, typename T>
Matrix<N, M, T> operator+(const Matrix<N, M, T>& first_matrix,
                          const Matrix<N, M, T>& second_matrix) {
  Matrix<N, M, T> new_matrix = first_matrix;
  new_matrix += second_matrix;
  return new_matrix;
}

template <size_t N, size_t M, typename T>
Matrix<N, M, T> operator-(const Matrix<N, M, T>& first_matrix,
                          const Matrix<N, M, T>& second_matrix) {
  Matrix<N, M, T> new_matrix = first_matrix;
  new_matrix -= second_matrix;
  return new_matrix;
}

template <size_t N, size_t M, size_t B, typename T>
Matrix<N, B, T> operator*(Matrix<N, M, T>& matrix,
                          Matrix<M, B, T>& add_matrix) {
  Matrix<N, B, T> new_matrix;
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < B; ++j) {
      for (size_t k = 0; k < M; ++k) {
        new_matrix(i, j) += matrix(i, k) * add_matrix(k, j);
      }
    }
  }
  return new_matrix;
}

template <size_t N, size_t M, typename T>
Matrix<N, M, T> operator*(Matrix<N, M, T> matrix, const T& elem) {
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < M; ++j) {
      matrix(i, j) *= elem;
    }
  }
  return matrix;
}
