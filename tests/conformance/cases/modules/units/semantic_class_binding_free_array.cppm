export module semantic_class_binding_free_array;
export template<class T> int f(T x, int y = sizeof(x[0])) { return y + 38; }
