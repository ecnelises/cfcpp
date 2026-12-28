export module semantic_instantiated_same;
export template<class T> int twice(T n) { return n + n; }
template int twice<int>(int);
template int twice<long>(long);
