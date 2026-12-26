export module semantic_conditional_specs;

export template <class T> struct Guard {
  T value;
  explicit(sizeof(T) > 4) constexpr Guard(T v) noexcept(sizeof(T) <= 4)
      : value(v) {}
  explicit(sizeof(T) > 4) constexpr operator T() const
      noexcept(sizeof(T) <= 4) {
    return value;
  }
  constexpr T get() const noexcept(sizeof(T) <= 4) { return value; }
};

export template <class T> constexpr T pass(T x) noexcept(sizeof(T) <= 4) {
  return x;
}
