export module semantic_delete_decay;

export template <class T> struct Guarded {
  T value;
  constexpr Guarded(T v) : value(v) {}
  Guarded(const Guarded &) = delete("no copy");
  Guarded &operator=(const Guarded &) = delete("no assign");
  constexpr T get() const { return value; }
  void forbidden() const = delete("not allowed");
};

export template <class T> constexpr auto clone_val(const T &x) {
  return auto(x);
}

export template <class T> constexpr auto clone_brace(const T &x) {
  return auto{x};
}

export template <class T> void forbid_call(T) = delete("blocked call");
