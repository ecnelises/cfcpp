export module semantic_instantiated_nontype;
export template<int N> int add(int x) { return x + N; }
template int add<2>(int);
