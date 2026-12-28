export module semantic_call_pack_folded_sizes;
export template<class T, class... U> int eval(T &x, U... u) {
  return (x.template run<sizeof(U)...>(u) + ... + 0);
}
