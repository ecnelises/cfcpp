export module semantic_call_pack_size_count;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<(sizeof(U) + sizeof(u) + sizeof...(U))...>();
}
