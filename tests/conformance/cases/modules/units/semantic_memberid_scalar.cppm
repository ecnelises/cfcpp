export module semantic_memberid_scalar;
export template<class T> constexpr int eval(T &x) {
  return x.template get<int>();
}
