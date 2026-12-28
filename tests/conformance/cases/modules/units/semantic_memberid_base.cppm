export module semantic_memberid_base;
export template<class T> constexpr int eval(T &x) {
  return x.template get<int>();
}
