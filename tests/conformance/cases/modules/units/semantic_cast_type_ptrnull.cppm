export module semantic_cast_type_ptrnull;
export template<class T> struct Box {};
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<decltype(static_cast<Box<U> *>(nullptr))...>();
}
