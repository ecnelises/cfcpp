export module semantic_call_pack_fixed;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<char, U..., short, U...>();
}
