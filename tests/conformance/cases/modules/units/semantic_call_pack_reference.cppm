export module semantic_call_pack_reference;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<const U &...>();
}
