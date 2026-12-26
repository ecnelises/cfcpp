export module semantic_requires_expr;

export template <class T>
concept Addable = requires(T a, T b) { a + b; };

export template <class T>
concept HasValueType = requires { typename T::value_type; };

export template <class T>
concept NoexceptInc = requires(T x) { { x + 1 } noexcept; };

export template <class T, class U>
concept SameWidth = requires { requires sizeof(T) == sizeof(U); };

export template <class T>
concept ReturnsIntWidth = requires(T x) { { x.get() } -> SameWidth<int>; };

export struct Holder {
  using value_type = int;
  int v;
  constexpr int get() const noexcept { return v; }
};

export struct WideHolder {
  long long v;
  constexpr long long get() const noexcept { return v; }
};

export template <Addable T> constexpr T sum2(T a, T b) { return a + b; }

export template <HasValueType T> constexpr int type_size() {
  return static_cast<int>(sizeof(T));
}

export template <ReturnsIntWidth T> constexpr int read_val(const T &h) {
  return h.get();
}
