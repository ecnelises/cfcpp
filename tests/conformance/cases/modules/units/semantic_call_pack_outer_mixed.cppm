export module semantic_call_pack_outer_mixed;
export template<class T, class... U> int eval(T &x, U... u) {
  return (x.template run<U, U...>(u) + ... + 0);
}
