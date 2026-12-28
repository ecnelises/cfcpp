export module semantic_memberid_args;
export template<class T> constexpr int eval(T &x) {
  return x.template read<int, 21>(2);
}
