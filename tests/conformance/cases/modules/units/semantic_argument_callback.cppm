export module semantic_argument_callback;

export template<class C, class T> constexpr int invoke_list(C cb, T x) {
  return cb({x});
}
export template<class C, class T> constexpr int invoke_member(C cb, T x) {
  return cb.eval({x});
}
export template<class C, class T> constexpr int invoke_adl(C cb, T x) {
  return evaluate(cb, {x});
}
