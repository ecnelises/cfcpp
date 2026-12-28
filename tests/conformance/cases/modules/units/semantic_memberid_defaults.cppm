export module semantic_memberid_defaults;
export template<class T> constexpr int eval(T &x) {
  return x.template run<int>();
}
