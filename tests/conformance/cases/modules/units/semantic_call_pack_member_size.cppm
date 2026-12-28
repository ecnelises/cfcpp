export module semantic_call_pack_member_size;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<sizeof(typename U::type)...>();
}
