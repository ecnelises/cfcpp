export module semantic_argument_pack;

export template<class F, class... T> constexpr int from_each(F fn, T... xs) {
  return fn({xs}...);
}
