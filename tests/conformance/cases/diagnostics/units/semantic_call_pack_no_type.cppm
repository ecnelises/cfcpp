export module semantic_call_pack_no_type;
export template<class T, class... U>
  requires requires(T t) { t.template run<typename U::type...>(); }
int eval(T &x, U...) {
  return x.template run<typename U::type...>();
}
