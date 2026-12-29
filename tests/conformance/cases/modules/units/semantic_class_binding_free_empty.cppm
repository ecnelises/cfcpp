export module semantic_class_binding_free_empty;
export template<class... T> int f(T... x, int k = sizeof...(x)) {
  return k + 42;
}
