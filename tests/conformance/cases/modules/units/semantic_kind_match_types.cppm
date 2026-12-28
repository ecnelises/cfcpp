export module semantic_kind_match_types;
export template<class... U, class T> int eval(T &x) {
  return x.template run<U...>();
}
