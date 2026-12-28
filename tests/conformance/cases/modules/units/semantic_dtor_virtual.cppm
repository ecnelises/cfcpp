export module semantic_dtor_virtual;
export template<class T> void end(T *p) { p->~T(); }
