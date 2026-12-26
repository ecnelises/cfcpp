export module semantic_deduced_return;

export template <class T, class U> constexpr auto add_auto(T a, U b) {
  return a + b;
}

export template <class T, class U> constexpr auto pick_auto(T a, U b) {
  if constexpr (sizeof(T) >= sizeof(U)) {
    return a;
  } else {
    return b;
  }
}

export template <class T> constexpr auto noop_auto(T &x) { x += 1; }

export template <class T> constexpr decltype(auto) fwd_ref(T &x) { return x; }

export template <class T> struct DeducedBox {
  T value;
  constexpr auto doubled() const { return value + value; }
  constexpr decltype(auto) copy_val() const { return value; }
  constexpr decltype(auto) ref() { return (value); }
  constexpr auto scaled(int k) const {
    if constexpr (sizeof(T) >= 4) {
      return value * k;
    } else {
      return static_cast<int>(value) * k;
    }
  }
};
