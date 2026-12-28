export module semantic_call_pack_paired;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<U..., U *...>();
}
