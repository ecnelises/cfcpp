export module semantic_call_pack_constant;
export template<class T, class... U> constexpr int eval(T x, U...) {
  return x.template run<U...>();
}
