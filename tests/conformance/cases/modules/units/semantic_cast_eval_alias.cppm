export module semantic_cast_eval_alias;
export template<class T> using Ref = T &&;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.accept(static_cast<Ref<U>>(u)...);
}
