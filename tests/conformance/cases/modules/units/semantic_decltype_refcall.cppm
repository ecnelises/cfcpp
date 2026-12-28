export module semantic_decltype_refcall;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<decltype(x.template leaf<U>(u)) *...>();
}
