export module semantic_call_pack_folded_argument;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<U...>((u + ... + 0));
}
