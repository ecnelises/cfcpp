export module semantic_form_pack_type_size;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<sizeof(U[sizeof(U)])...>();
}
