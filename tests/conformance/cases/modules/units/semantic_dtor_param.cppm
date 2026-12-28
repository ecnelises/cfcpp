export module semantic_dtor_param;
export template<class T> void end(T *p) { p->~T(); }
