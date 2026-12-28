export module semantic_instantiated_pack;
export template<class... T> int total(T... n) { return (n + ... + 0); }
template int total<int, int>(int, int);
