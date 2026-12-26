export module semantic_template_lambdas;

export template <int N> struct Calculations {
  static constexpr auto fixed = [](int n) noexcept -> int { return N + n; };
  static constexpr auto generic = [](const auto &n) { return n + N; };
  static constexpr auto explicit_head = []<class T>(T value) -> T {
    return T(N) + value;
  };
  static constexpr auto captured = [base = N](int n) { return base + n; };
#if __cplusplus >= 202302L
  static constexpr auto direct = [](int x) static noexcept { return x + N; };
#endif
  static constexpr int sum = fixed(2);
  int first = [] { return N; }();
  int second = [n = first] { return n + 1; }();
  int third = [this] { return this->second + 1; }();

  constexpr int add(int n) const {
    return [this, n] { return first + n; }();
  }
  constexpr int snapshot(int n) const {
    return [*this, n] { return this->first + n; }();
  }
  constexpr int offset(int n) const {
    return [=, this] { return first + n; }();
  }
};

export template <int N>
inline constexpr auto plus = [](auto n) { return n + N; };

export template <int N> constexpr auto make_offset(int value) {
  return [value](auto extra) { return value + N + extra; };
}

export template <int N> constexpr int indirect(int input) {
  auto work = [&input](int delta) { input += delta; };
  work(N);
  return input;
}

export template <int N> constexpr int nested(int input) {
  return [](int x) { return [x] { return x + N; }(); }(input);
}

export template <int N> constexpr int count_up() {
  auto next = [n = N]() mutable { return ++n; };
  next();
  return next();
}
