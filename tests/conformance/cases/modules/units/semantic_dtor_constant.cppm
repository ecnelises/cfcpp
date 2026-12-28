export module semantic_dtor_constant;
export template<class T> constexpr void end(T *p) { p->~T(); }
