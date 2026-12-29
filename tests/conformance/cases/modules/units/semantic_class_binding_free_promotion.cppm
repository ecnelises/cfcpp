export module semantic_class_binding_free_promotion;
export template<class T> int f(T x, int y = sizeof(x + 2)) { return y + 38; }
