export module semantic_call_pack_fold_value;
export template<int... V, class T> int eval(T &x) {
  return x.template run<(V + (V + ... + 0))...>();
}
