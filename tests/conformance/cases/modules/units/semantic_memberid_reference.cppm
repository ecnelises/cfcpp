export module semantic_memberid_reference;
export template<class T> constexpr int eval(T &x) {
  return x.template run<int &>();
}
