export module semantic_template_eq;

export template <class T> struct Box {
  T v;
  bool operator==(const Box &) const = default;
};

export template <class T, class U> struct Pair {
  T first;
  U second;
  friend bool operator==(const Pair &, const Pair &) = default;
};

export template <class T> struct ValueEq {
  T v;
  friend constexpr bool operator==(ValueEq, ValueEq) noexcept = default;
};
