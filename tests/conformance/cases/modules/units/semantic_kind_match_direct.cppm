export module semantic_kind_match_direct;
export template<int... N, class T> int eval(T &x) {
  return x.template run<N...>();
}
