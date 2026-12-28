export module semantic_call_pack_less;
export template<int... Ns, class T> int eval(T &x) {
  return x.template run<(Ns < 10)...>();
}
