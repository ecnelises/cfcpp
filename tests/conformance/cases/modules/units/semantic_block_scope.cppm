export module semantic_block_scope;

export template<class T> constexpr int select(T x) {
  if constexpr (sizeof(T) > 4) {
    using A = typename T::number;
    A n{x.value};
    return n + 2;
  } else {
    using A = T;
    A n = x;
    return n + 2;
  }
}
export template<class T> constexpr int require_number(T x) {
  using Check = typename T::number;
  return x.value + 2;
}
