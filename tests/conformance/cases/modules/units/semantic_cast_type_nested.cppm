export module semantic_cast_type_nested;
export template<class... Ts> struct Seq {};
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<Seq<decltype(static_cast<U &&>(u))>...>();
}
