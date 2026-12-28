export module semantic_call_pack_empty;
export template<class T, class... U> int eval(T &x, U...) {
  return x.template run<U...>();
}
