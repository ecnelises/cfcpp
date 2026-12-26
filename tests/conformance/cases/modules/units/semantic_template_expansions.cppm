export module semantic_template_expansions;

export template <class T> struct Box { T value; };
export template <class T, class U> struct Pair { T first; U second; };
export template <int N> struct Tag {};
export template <class T> using Alias = Box<T>;

export template <class... Ts> constexpr int sum(Ts... xs) {
  return (0 + ... + xs);
}
export template <class... Ts> constexpr int unpack(const Alias<Ts> &...xs) {
  return sum(xs.value...);
}
export template <class... Ts> constexpr int nested(const Box<Box<Ts>> &...xs) {
  return (0 + ... + xs.value.value);
}
export template <class... Ts> constexpr int repeated(Pair<Ts, Ts>... xs) {
  return sum((xs.first + xs.second)...);
}
export template <class... A, class... B>
constexpr int fields(Pair<A, B>... xs) {
  return (0 + ... + (xs.first + xs.second));
}
export template <class... Ts, class U>
constexpr int ending(const Box<Ts> &...xs, U end) {
  return sum(xs.value..., end);
}
export template <template <class> class C, class... Ts>
constexpr int typed(C<Ts>... xs) {
  return sum((xs.value + sizeof(Ts))...);
}
export template <int... Ns> constexpr int tags(Tag<Ns>... ts) {
  return sum(Ns...) + sizeof...(ts);
}
export template <class... A, class... B>
constexpr int dot(A... xs, int offset, B... ys) {
  return offset + (0 + ... + (xs * ys));
}
export template <class... A, class... B>
constexpr int products(A... xs, int offset, B... ys) {
  return sum(offset, (xs * ys)...);
}
export template <class... Ts> constexpr int combined(Ts... xs) {
  return sum((sum(xs...) + xs)...);
}
export template <class... Ts> constexpr int counted(Ts... xs) {
  return (0 + ... + (xs + sizeof...(xs)));
}
export template <class... Ts> constexpr int right(Ts... xs) {
  return (xs + ... + sum(xs...));
}
export template <class... Ts> constexpr int comma(Ts... xs) {
  (xs, ...);
  return 42;
}
export template <class U> struct Frame {
  template <class... Ts> constexpr int read(Box<Ts>... xs) const {
    return sum(sizeof(U), xs.value...);
  }
};
#if __cpp_pack_indexing >= 202311L
export template <class... Ts> constexpr int indexed_sum(Ts... xs) {
  return sum((xs + xs...[0])...);
}
#endif
