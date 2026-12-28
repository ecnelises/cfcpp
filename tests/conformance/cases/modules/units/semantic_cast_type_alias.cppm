export module semantic_cast_type_alias;
export template<class V> using Ref = V &&;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<decltype(static_cast<Ref<U>>(u))...>();
}
