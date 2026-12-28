export module semantic_local_nested;
export template<class T> struct Box { T value; };
export template<class T> concept Deep = requires(const Box<Box<T>>& a, Box<T>* b) {
  a.value.value + b->value;
};
