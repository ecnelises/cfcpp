export module semantic_cast_eval_decl;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.accept(static_cast<decltype(u) &&>(u)...);
}
