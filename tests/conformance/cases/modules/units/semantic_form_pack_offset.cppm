export module semantic_form_pack_offset;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<int[1 + sizeof(U)]...>();
}
