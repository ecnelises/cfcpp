export module semantic_ttp;

export template <class T> struct Box {
  T value;
};

export template <template <class> class C, class T> using Wrap = C<T>;

export template <template <class> class C, class T> struct Rebind {
  C<T> inner;
  constexpr auto get() const { return inner.value; }
};

export template <template <class> class C, class T>
constexpr auto unwrap(const C<T> &b) {
  return b.value;
}
