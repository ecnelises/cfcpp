export module semantic_argument_constructor;

export template<class T> constexpr T construct(int n) { return T({n}); }
export template<class T> constexpr int local(int n) {
  T obj({n}, {2});
  return obj.n;
}
export template<class T> constexpr T pair_value(int n) { return T({n}, {2}); }
