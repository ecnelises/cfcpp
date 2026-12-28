export module semantic_call_pack_requirement;
export template<class T, class... U>
  requires requires(T t) { t.template run<U...>(); }
int eval(T &x, U...) {
  return x.template run<U...>();
}
