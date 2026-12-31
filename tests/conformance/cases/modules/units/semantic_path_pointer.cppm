export module semantic_path_pointer;

export template <class T> int selected(T &t) { return t->Kind::value; }
