export module semantic_memberid_type;
export template<class T, class U> constexpr int eval(T &x, U) {
  return x.template get<U>();
}
