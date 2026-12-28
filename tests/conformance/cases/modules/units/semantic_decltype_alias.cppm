export module semantic_decltype_alias;
export template<class V> using Ptr = V *;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<Ptr<decltype(u)>...>();
}
