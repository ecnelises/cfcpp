export module semantic_form_pack_cv_ref;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<const volatile U &...>();
}
