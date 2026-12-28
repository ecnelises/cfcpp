export module semantic_call_pack_values;
export template<int... Ns, class T> int eval(T &x) {
  return x.template run<Ns...>();
}
