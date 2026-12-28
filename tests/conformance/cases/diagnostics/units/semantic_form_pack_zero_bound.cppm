export module semantic_form_pack_zero_bound;
export template<int... Ns, class T>
  requires requires(T t) { t.template run<int[Ns]...>(); }
int eval(T &x) {
  return 42;
}
