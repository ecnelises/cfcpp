export module semantic_dtor_scalar;
export template<class T> void end(T &v) { v.T::~T(); }
