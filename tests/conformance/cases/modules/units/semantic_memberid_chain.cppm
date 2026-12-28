export module semantic_memberid_chain;
export template<class T> constexpr int eval(T &x) {
  return x.template inner<int>().template get<int>();
}
