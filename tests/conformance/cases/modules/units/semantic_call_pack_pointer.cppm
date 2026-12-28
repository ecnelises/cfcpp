export module semantic_call_pack_pointer;
export template<class T, class... U> int eval(T &x, U...) {
  return x.template run<const U *...>();
}
