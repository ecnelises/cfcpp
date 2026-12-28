export module semantic_dtor_proxy;
export template<class U, class T> void end(U &p, T *) { p->~T(); }
