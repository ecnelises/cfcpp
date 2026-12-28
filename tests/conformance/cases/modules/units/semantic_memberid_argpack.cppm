export module semantic_memberid_argpack;
export template<class T, class... U> constexpr int eval(T &x, U... xs) {
  return x.template run<int>(xs...);
}
