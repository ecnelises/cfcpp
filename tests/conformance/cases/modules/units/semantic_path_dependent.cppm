export module semantic_path_dependent;

export template <class B, class T> int call(T &obj) { return obj.B::answer(); }
