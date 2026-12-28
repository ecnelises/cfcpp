export module semantic_memberid_ordered;
export template<class T> constexpr int eval(T &x) {
  return x.template run<int>(12);
}
