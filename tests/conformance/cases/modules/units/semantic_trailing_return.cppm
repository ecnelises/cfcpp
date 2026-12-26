export module semantic_trailing_return;

export template <class T>
constexpr auto id(T x) noexcept(sizeof(T) <= 4) -> T {
  return x;
}

export template <class T>
constexpr auto add_if(T a, T b) -> T
  requires(sizeof(T) >= 4)
{
  return a + b;
}

export template <class T> struct Holder {
  T value;
  constexpr auto get() const -> T { return value; }
  constexpr auto ref() const & noexcept -> const T & { return value; }
  constexpr auto clone() const -> Holder { return Holder{value}; }
  static constexpr auto make(T v) -> Holder { return Holder{v}; }
};
