export module semantic_block_decl;

export template<class T> constexpr int augment(T x) {
  decltype(x) copy(x);
  using Ref = decltype((copy));
  Ref link = copy;
  link += 2;
  return copy;
}
export template<class T> constexpr int convert(T x) {
  using Number = typename T::number;
  Number n{x.value};
  typename T::number delta = 2;
  return n + delta;
}
