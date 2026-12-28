export module semantic_form_pack_values;
export template<int... Ns, class T> int eval(T &x) {
  return x.template run<int[Ns]...>();
}
