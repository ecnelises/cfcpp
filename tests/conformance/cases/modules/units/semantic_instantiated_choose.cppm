export module semantic_instantiated_choose;
export template<class T> int rank(T x) { return 21; }
export template<class T> int rank(T *x) { return *x + 1; }
template int rank<int>(int);
