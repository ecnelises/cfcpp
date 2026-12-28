export module semantic_forward_primary;
export template<class T> struct Box;
template<class T> struct Box<T *> { T value; };
export template<class T> concept HasField = requires(Box<T> &t) { t.value; };
