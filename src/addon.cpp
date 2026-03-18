#include <napi.h>
#include <cmath>
#include <stdexcept>
#include <vector>

using Matrix = std::vector<double>;

static Matrix getMatrixData(Napi::Object obj, int& rows, int& cols) {
  rows = obj.Get("rows").As<Napi::Number>().Int32Value();
  cols = obj.Get("cols").As<Napi::Number>().Int32Value();
  auto data = obj.Get("data").As<Napi::Float64Array>();
  if (static_cast<int>(data.ElementLength()) != rows * cols) {
    throw std::runtime_error("data length must equal rows * cols");
  }
  return Matrix(data.Data(), data.Data() + data.ElementLength());
}

static Napi::Object toMatrix(Napi::Env env, int rows, int cols, const Matrix& data) {
  auto buf = Napi::Float64Array::New(env, data.size());
  std::copy(data.begin(), data.end(), buf.Data());
  auto obj = Napi::Object::New(env);
  obj.Set("rows", rows);
  obj.Set("cols", cols);
  obj.Set("data", buf);
  return obj;
}

/** Transpose an (m x n) matrix to (n x m). */
Napi::Value Transpose(const Napi::CallbackInfo& info) {
  Napi::Env env = info.Env();
  int m, n;
  auto a = getMatrixData(info[0].As<Napi::Object>(), m, n);

  Matrix result(m * n);
  for (int i = 0; i < m; i++) {
    for (int j = 0; j < n; j++) {
      result[j * m + i] = a[i * n + j];
    }
  }
  return toMatrix(env, n, m, result);
}

/** Multiply (m x k) by (k x n) producing (m x n). */
Napi::Value Matmul(const Napi::CallbackInfo& info) {
  Napi::Env env = info.Env();
  int m, k1, k2, n;
  auto a = getMatrixData(info[0].As<Napi::Object>(), m, k1);
  auto b = getMatrixData(info[1].As<Napi::Object>(), k2, n);

  if (k1 != k2) {
    Napi::TypeError::New(env, "matmul: inner dimensions must match").ThrowAsJavaScriptException();
    return env.Null();
  }

  Matrix result(m * n, 0.0);
  for (int i = 0; i < m; i++) {
    for (int j = 0; j < n; j++) {
      for (int p = 0; p < k1; p++) {
        result[i * n + j] += a[i * k1 + p] * b[p * n + j];
      }
    }
  }
  return toMatrix(env, m, n, result);
}

/**
 * Solve AX = B for X using Gaussian elimination with partial pivoting.
 * https://en.wikipedia.org/wiki/Gaussian_elimination
 */
Napi::Value Solve(const Napi::CallbackInfo& info) {
  Napi::Env env = info.Env();
  int an, am, bm, bn;
  auto a = getMatrixData(info[0].As<Napi::Object>(), an, am);
  auto b = getMatrixData(info[1].As<Napi::Object>(), bm, bn);

  if (an != am) {
    Napi::TypeError::New(env, "solve: A must be square").ThrowAsJavaScriptException();
    return env.Null();
  }
  if (an != bm) {
    Napi::TypeError::New(env, "solve: A rows must equal B rows").ThrowAsJavaScriptException();
    return env.Null();
  }

  int n = an;

  // Build augmented matrix [A|B]
  int aug_cols = n + bn;
  Matrix aug(n * aug_cols);
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      aug[i * aug_cols + j] = a[i * n + j];
    }
    for (int j = 0; j < bn; j++) {
      aug[i * aug_cols + n + j] = b[i * bn + j];
    }
  }

  // Forward elimination with partial pivoting
  // https://en.wikipedia.org/wiki/Pivot_element#Partial,_rook,_and_complete_pivoting
  for (int col = 0; col < n; col++) {
    int pivot = col;
    for (int row = col + 1; row < n; row++) {
      if (std::abs(aug[row * aug_cols + col]) > std::abs(aug[pivot * aug_cols + col])) {
        pivot = row;
      }
    }
    if (pivot != col) {
      for (int j = 0; j < aug_cols; j++) {
        std::swap(aug[col * aug_cols + j], aug[pivot * aug_cols + j]);
      }
    }

    double diag = aug[col * aug_cols + col];
    if (std::abs(diag) < 1e-12) {
      Napi::Error::New(env, "solve: matrix is singular").ThrowAsJavaScriptException();
      return env.Null();
    }

    for (int j = col; j < aug_cols; j++) {
      aug[col * aug_cols + j] /= diag;
    }

    for (int row = col + 1; row < n; row++) {
      double factor = aug[row * aug_cols + col];
      for (int j = col; j < aug_cols; j++) {
        aug[row * aug_cols + j] -= factor * aug[col * aug_cols + j];
      }
    }
  }

  // Back substitution
  for (int col = n - 1; col >= 0; col--) {
    for (int row = 0; row < col; row++) {
      double factor = aug[row * aug_cols + col];
      for (int j = col; j < aug_cols; j++) {
        aug[row * aug_cols + j] -= factor * aug[col * aug_cols + j];
      }
    }
  }

  // Extract X from augmented matrix
  Matrix x(n * bn);
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < bn; j++) {
      x[i * bn + j] = aug[i * aug_cols + n + j];
    }
  }
  return toMatrix(env, n, bn, x);
}

Napi::Object Init(Napi::Env env, Napi::Object exports) {
  exports.Set("transpose", Napi::Function::New(env, Transpose));
  exports.Set("matmul", Napi::Function::New(env, Matmul));
  exports.Set("solve", Napi::Function::New(env, Solve));
  return exports;
}

NODE_API_MODULE(linalg, Init)
