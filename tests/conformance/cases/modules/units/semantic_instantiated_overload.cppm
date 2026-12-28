export module semantic_instantiated_overload;
export template<class T> int rank(T x) { return int(x) + 2; }
export int rank(int x) { return x + 1; }
template int rank<int>(int);
