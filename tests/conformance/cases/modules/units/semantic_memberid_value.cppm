export module semantic_memberid_value;
export template<int N, class T> constexpr int eval(T &x) {
  return x.template read<N + 2>();
}
