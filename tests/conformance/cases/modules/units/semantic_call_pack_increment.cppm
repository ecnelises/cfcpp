export module semantic_call_pack_increment;
export template<int... Ns, class T> int eval(T &x) {
  return x.template run<(Ns + 1)...>();
}
