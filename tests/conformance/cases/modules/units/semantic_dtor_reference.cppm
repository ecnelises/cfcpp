export module semantic_dtor_reference;
export template<class T> void end(T &v) { v.~T(); }
