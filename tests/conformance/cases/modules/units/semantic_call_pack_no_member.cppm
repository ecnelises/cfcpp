export module semantic_call_pack_no_member;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<typename U::type...>();
}
