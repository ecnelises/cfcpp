export module semantic_local_indirect;
export template<class T> concept Pointer = requires(T **p, T **q) { p == q; };
