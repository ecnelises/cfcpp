export module semantic_local_parameter;
export template<class T> concept Pointer = requires(T p) { requires sizeof(p) == sizeof(void *); };
