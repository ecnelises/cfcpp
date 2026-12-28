export module semantic_memberid_alias;
export template<class T> constexpr int eval(T &x) {
  return x.template get<typename T::value_type>();
}
