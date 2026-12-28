export module semantic_call_pack_repeat;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<short, U..., int, U..., char>();
}
