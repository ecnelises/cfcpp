export module semantic_class_binding_free_sequence;
export template<class T> int f(T x, int i = sizeof(x), int j = sizeof(i)) {
  return i + j + 34;
}
